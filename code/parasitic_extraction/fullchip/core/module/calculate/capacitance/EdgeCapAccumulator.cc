// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
/**
 * @file EdgeCapAccumulator.cc
 * @brief iRCX module implementation detail.
 */
#include "EdgeCapAccumulator.hh"
#include "PatternGrid.hh"
#include "MultiNeighborCache.hh"
#include "PatternAssembly.hpp"
#include "CrossingCoupling.hh"
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace ircx {

namespace {

auto classifyAdjacent(const TopoEdge* adjacent,
                      Size net_idx) -> AdjacentKind
{
  if (adjacent == nullptr) {
    return AdjacentKind::kNone;
  }
  if (adjacent->get_net_id() == kSpecialNetId) {
    return AdjacentKind::kSpecialNet;
  }
  if (adjacent->get_net_id() == net_idx) {
    return AdjacentKind::kSameNet;
  }
  return AdjacentKind::kOtherNet;
}

// Prebuilt cross-layer lateral coupling table produced by FDM2D:
//   <layerA> <layerB> <gap_um> <fF_per_um>
struct CrossLayerTable {
  std::map<std::string, std::vector<std::pair<double, double>>> rows;
  bool loaded = false;
  CrossLayerTable() {
    const char* path = std::getenv("IRCX_XLAYER_TABLE");
    if (path == nullptr || *path == '\0') return;
    std::ifstream in(path);
    if (!in) throw std::runtime_error("cannot open cross-layer coupling table");
    std::string line;
    while (std::getline(in, line)) {
      if (line.empty() || line[0] == '#') continue;
      std::istringstream row(line);
      std::string a, b;
      double g = 0., c = 0.;
      if (!(row >> a >> b >> g >> c)) continue;
      rows[a + "-" + b].emplace_back(g, c);
    }
    for (auto& kv : rows) std::sort(kv.second.begin(), kv.second.end());
    loaded = true;
  }
  auto query(const std::string& key, double gap) const -> double {
    const auto it = rows.find(key);
    if (it == rows.end() || it->second.empty()) return 0.;
    const auto& v = it->second;
    if (gap <= v.front().first) return v.front().second;
    if (gap >= v.back().first) return v.back().second;
    for (std::size_t i = 1; i < v.size(); ++i) {
      if (gap <= v[i].first) {
        const double w = (gap - v[i - 1].first) / (v[i].first - v[i - 1].first);
        return v[i - 1].second * (1. - w) + v[i].second * w;
      }
    }
    return v.back().second;
  }
};

auto envInt(const char* name, int fallback) -> int {
  const char* p = std::getenv(name);
  return (p != nullptr && *p != '\0') ? std::atoi(p) : fallback;
}

auto envReal(const char* name, double fallback) -> double {
  const char* p = std::getenv(name);
  return (p != nullptr && *p != '\0') ? std::atof(p) : fallback;
}

}  // namespace

auto makeSideContext(Micron spacing,
                     const TopoEdge* adjacent,
                     Size net_idx) -> SideContext
{
  return SideContext{spacing, adjacent, classifyAdjacent(adjacent, net_idx)};
}

EdgeCapAccumulator::EdgeCapAccumulator(const CapTableQuery& cap_query,
                                       const TopoPool& topo_pool,
                                       RCTable& rc_table,
                                       std::span<F64> edge_ground_caps,
                                       Size corner_idx,
                                       Size net_idx,
                                       Size edge_idx,
                                       Size edge_global_idx,
                                       const LayerTable* layer_table)
    : cap_query_(cap_query),
      topo_pool_(topo_pool),
      layer_table_(layer_table),
      rc_table_(rc_table),
      edge_ground_caps_(edge_ground_caps),
      corner_idx_(corner_idx),
      net_idx_(net_idx),
      edge_idx_(edge_idx),
      edge_global_idx_(edge_global_idx)
{
}

auto EdgeCapAccumulator::corridorTransmission(double coverage) -> F64
{
  static const double cov[] = {0.0, 0.11, 0.17, 0.25, 0.36, 0.42, 0.50, 0.70, 1.0};
  static const double tra[] = {1.0, 0.619, 0.507, 0.363, 0.320, 0.262, 0.225, 0.120, 0.0};
  constexpr int n = 9;
  if (coverage <= cov[0]) return tra[0];
  if (coverage >= cov[n-1]) return tra[n-1];
  for (int i = 1; i < n; ++i) {
    if (coverage <= cov[i]) {
      const double w = (coverage - cov[i-1]) / (cov[i] - cov[i-1]);
      return tra[i-1] * (1. - w) + tra[i] * w;
    }
  }
  return tra[n-1];
}

auto EdgeCapAccumulator::planeRetention(double coverage) -> F64
{
  // Retention of the crossing channel when the adjacent layer is patterned
  // instead of solid.
  //
  // The library solves the crossing channel against a SOLID plane on the
  // adjacent layer (see scripts/base_solver.cpp: the neighbour is emitted as a
  // 100 um wide conductor).  In a real design that layer is patterned, so the
  // channel has to be scaled by the fraction of flux a patterned layer actually
  // captures.
  //
  // Measured with an independent FDM2D solve of this process -- master on M3 at
  // 0.05 um, a periodic M4 array above it at a fixed pitch, M3-M4 coupling
  // summed across the array, divided by the solid-M4-plane value 0.094524 fF/um:
  //
  //     adjacent-layer coverage    retention
  //             0.071               0.694
  //             0.111               0.760
  //             0.167               0.818
  //             0.250               0.870
  //             0.350               0.912
  //             0.500               0.947
  //
  // Retention rises monotonically toward 1 as the adjacent layer fills in. That
  // is a physical requirement, not a choice: a denser layer is closer to a solid
  // plane and therefore captures MORE flux, and at coverage 1 the patterned layer
  // IS the plane the library solved, so retention must be exactly 1 there.
  //
  // The 0/1 endpoints are added on that argument: at coverage 0 nothing on the
  // adjacent layer can capture flux, so the curve is flat at its first measured
  // value below 0.071; at coverage 1 the solve is recovered exactly.
  static const double cov[] = {0.0, 0.071, 0.111, 0.167, 0.250, 0.350, 0.500, 1.0};
  static const double ret[] = {0.694, 0.694, 0.760, 0.818, 0.870, 0.912, 0.947, 1.0};
  constexpr int n = 8;
  if (coverage <= cov[0]) return ret[0];
  if (coverage >= cov[n-1]) return ret[n-1];
  for (int i = 1; i < n; ++i) {
    if (coverage <= cov[i]) {
      const double t = (coverage - cov[i-1]) / (cov[i] - cov[i-1]);
      return ret[i-1] * (1.0 - t) + ret[i] * t;
    }
  }
  return ret[n-1];
}

// Lateral coupling between wires on DIFFERENT layers that run parallel.  The
// .captab model represents the neighbouring layers as infinite planes, which
// shields this term to exactly zero, so it has to be added from a separate
// FDM2D table.  Each pair is visited from both ends, hence the halving.
void EdgeCapAccumulator::accumulateCrossLayer(Micron micron_per_dbu, Dbu lo, Dbu hi)
{
  static const CrossLayerTable table;
  if (!table.loaded || layer_table_ == nullptr || hi <= lo || micron_per_dbu <= 0.) return;
  static const int min_span = envInt("IRCX_XLAYER_MIN_SPAN", 2);
  static const int max_span = envInt("IRCX_XLAYER_MAX_SPAN", 4);
  static const double max_gap = envReal("IRCX_XLAYER_MAX_GAP", 0.675);
  if (max_span < min_span) return;
  static study::MultiNeighborCache cache(topo_pool_, layer_table_);
  if (!cache.active()) return;
  const auto& master = topo_pool_.get_edge_pool().at(edge_global_idx_);
  const auto partners = cache.crossLayerPartners(master, lo, hi, micron_per_dbu, min_span, max_span, max_gap);
  for (const auto& cp : partners) {
    const double length = double(cp.hi - cp.lo) * micron_per_dbu;
    if (length <= 0.) continue;
    // Shield by the intervening layers: each one blocks the share of the run it
    // bridges.  Both ends visit the pair, hence the 0.5.
    double trans = 1.0;
    if (cp.span > 1) {
      double bridged = 0.0;
      for (int s = 1; s < cp.span; ++s) {
        const double c1 = cache.corridorCoverage(master, *cp.edge, cp.lo, cp.hi, micron_per_dbu, s);
        const double c2 = cache.corridorCoverage(master, *cp.edge, cp.lo, cp.hi, micron_per_dbu, -s);
        bridged = std::max(bridged, std::max(c1, c2));
      }
      trans = corridorTransmission(bridged);
    }
    const double cap = 0.5 * length * table.query(cp.pair, cp.gap_um) * trans;
    if (cap > 0.) {
      foldCrossing(cp.edge, cap);
    }
  }
}

void EdgeCapAccumulator::accumulateSpan(Micron span_length,
                                        const std::string& below_layer,
                                        const std::string& above_layer,
                                        const SideContext& low_side,
                                        const SideContext& high_side,
                                        Dbu span_lo,
                                        Dbu span_hi,
                                        bool allow_multi,
                                        const TopoEdge* below_cross,
                                        const TopoEdge* above_cross,
                                        const std::vector<CrossPartner>* below_fragments,
                                        const std::vector<CrossPartner>* above_fragments)
{
  if (span_length <= 0.0) {
    return;
  }
  span_lo_=span_lo;span_hi_=span_hi;
  const bool explicit_cross = detail::explicitCrossingCoupling();
  const Size far_min = detail::farCrossLayers();
  const Size context_span = far_min > 0 ? crossingContextLayerSpan(below_layer, above_layer) : 0;
  // On by default in this version: the crossing channel is solved against a solid
  // plane, so it has to be scaled for the real patterned layer.  IRCX_CROSSING_TRANSMISSION=0
  // turns it off, which is only useful for ablation.
  static const bool crossing_transmission = [] {
    const char* mode = std::getenv("IRCX_CROSSING_TRANSMISSION");
    if (mode == nullptr) return true;
    return std::string_view(mode) != "0";
  }();
  static study::MultiNeighborCache multi(topo_pool_,layer_table_);
  if(allow_multi && multi.active()){
    const auto& master=topo_pool_.get_edge_pool().at(edge_global_idx_);
    const auto parts=multi.pieces(master,span_lo,span_hi,span_length/(span_hi-span_lo),cap_query_.layerName(),below_layer,above_layer);
    if(!multi.collecting()){
      static const bool physical_ground = [] {
        const char* mode=std::getenv("IRCX_PATTERN_ASSEMBLY");
        return mode && std::string_view(mode)=="reciprocal_physical_ground";
      }();
      if(!physical_ground)throw std::runtime_error("multi cache requires reciprocal physical ground assembly");
      if(explicit_cross && !multi.separatedCrossing())
        throw std::runtime_error("explicit crossing CC requires V2 component tables");
      const double unit=span_length/double(span_hi-span_lo);
      const auto& mr=master.get_shape();
      const auto mx0=master.is_horz()?geom::minY(mr):geom::minX(mr);
      const auto mx1=master.is_horz()?geom::maxY(mr):geom::maxX(mr);
      for(const auto& part:parts){
        if(part.key=="__ZERO")continue;
        const auto& c=multi.caps(part);
        const double length=unit*(part.hi-part.lo);
        if(c.empty()){
          multi.recordFieldFallback(part.hi-part.lo);
          // Fallback keeps the same canonical master and neighbor ownership.
          auto side=[&](bool low){
            const TopoEdge* n=low?(part.nleft?part.neighbors[0]:nullptr):
                (part.neighbors.size()>part.nleft?part.neighbors[part.nleft]:nullptr);
            if(!n)return makeSideContext(0.,nullptr,net_idx_);
            const auto& r=n->get_shape();
            const auto x0=n->is_horz()?geom::minY(r):geom::minX(r);
            const auto x1=n->is_horz()?geom::maxY(r):geom::maxX(r);
            return makeSideContext(unit*(low?mx0-x1:x0-mx1),n,net_idx_);
          };
          accumulateSpan(length,below_layer,above_layer,side(true),side(false),part.lo,part.hi,false,below_cross,above_cross,below_fragments,above_fragments);
          continue;
        }
        const auto crossing_offset=1+part.neighbors.size();
        if(c.size()!=crossing_offset+bool(part.finite)+(multi.separatedCrossing()?2:0))
          throw std::runtime_error("multi coefficient count mismatch");
        // Netlist policy: keep library channels separate until this assembly.
        // V2 channel order is [ground, lateral..., lower CROSSING, upper CROSSING].
        // A crossing channel is the capacitance through the gap to the adjacent
        // layer.  When that layer is patterned instead of solid, part of the
        // field escapes between its wires, so the lower channel is scaled by the
        // patterned-layer retention at that layer's measured local coverage.
        double ret_lo = 1.0;
        if (crossing_transmission) {
          const double cov_lo = multi.layerCoverage(master, part.lo, part.hi, unit, -1);
          ret_lo = planeRetention(cov_lo);
        }
        const double c_lower =
            multi.separatedCrossing() ? c[crossing_offset] * ret_lo : 0.;
        const double c_upper =
            multi.separatedCrossing() ? c[crossing_offset + 1] : 0.;
        const double crossing = c_lower + c_upper;
        span_lo_=part.lo;span_hi_=part.hi;
        if(explicit_cross && far_min > 0) {
          // Empirical gate on the span between the two environment layers.
          // This is not the distance from the master to either partner.
          if (context_span >= far_min) {
            edge_ground_caps_[edge_idx_]+=length*c[0];
            foldCrossingPartners(below_cross,below_fragments,length*c_lower,true);
            foldCrossingPartners(above_cross,above_fragments,length*c_upper,true);
          } else {
            edge_ground_caps_[edge_idx_]+=length*(c[0]+crossing);
          }
        } else if(explicit_cross) {
          edge_ground_caps_[edge_idx_]+=length*c[0];
          foldCrossingPartners(below_cross,below_fragments,length*c_lower,true);
          foldCrossingPartners(above_cross,above_fragments,length*c_upper,true);
        } else {
          // Preserve the experimental ground-mode override: transfer only
          // identified channels when this environment satisfies the gate.
          F64 folded = 0.0;
          if (far_min > 0 && context_span >= far_min) {
            if (below_cross != nullptr || below_fragments != nullptr) {
              folded += length * c_lower;
              foldCrossingPartners(below_cross, below_fragments,
                                   length * c_lower, true);
            }
            if (above_cross != nullptr || above_fragments != nullptr) {
              folded += length * c_upper;
              foldCrossingPartners(above_cross, above_fragments,
                                   length * c_upper, true);
            }
          }
          edge_ground_caps_[edge_idx_] += length * c[0] + (length * crossing - folded);
        }
        for(std::size_t i=0;i<part.neighbors.size();++i)foldCoupling(makeSideContext(0.,part.neighbors[i],net_idx_),length*c[i+1]);
        if(part.finite)foldCoupling(makeSideContext(0.,part.finite,net_idx_),length*c.back());
      }
      return;
    }
  }

  // Experimental geometry path: absent sides are solved explicitly; no table scaling.
  static const auto grid = []() -> std::unique_ptr<const study::PatternGrid> {
    const char* path = std::getenv("IRCX_PATTERN_GRID");
    return path && *path ? std::make_unique<const study::PatternGrid>(path) : nullptr;
  }();
  static const bool consistent = []() {
    const char* mode = std::getenv("IRCX_PATTERN_ASSEMBLY");
    if (!mode || std::string(mode)=="legacy" || std::string(mode)=="reciprocal") return false;
    if (std::string(mode)=="consistent" || std::string(mode)=="reciprocal_physical_ground") return true;
    throw std::runtime_error("unknown IRCX_PATTERN_ASSEMBLY mode");
  }();
  if (grid) {
    if (explicit_cross && (!consistent || !detail::reciprocalAssembly() || !grid->separatedCrossing()))
      throw std::runtime_error("explicit crossing CC requires V2 grid and reciprocal_physical_ground assembly");
    const auto caps = grid->query(cap_query_.layerName(), below_layer, above_layer,
                                 cap_query_.width(),
                                 low_side.occupied() ? std::max(0.0, low_side.spacing) : -1.0,
                                 high_side.occupied() ? std::max(0.0, high_side.spacing) : -1.0);
    const int count = int(low_side.occupied()) + int(high_side.occupied());
    const int same = int(low_side.sameNet()) + int(high_side.sameNet());
    if (!consistent && count==2) {
      accumulateGround(low_side, span_length * (caps.ground_low+.5*(caps.lower+caps.upper)));
      accumulateGround(high_side, span_length * (caps.ground_high+.5*(caps.lower+caps.upper)));
    } else {
      edge_ground_caps_[edge_idx_] += span_length * (caps.ground+(explicit_cross?0.:caps.lower+caps.upper)) * study::groundWeight(consistent, count, same);
    }
    if (explicit_cross) {
      foldCrossingPartners(below_cross,below_fragments,span_length*caps.lower);
      foldCrossingPartners(above_cross,above_fragments,span_length*caps.upper);
    }
    auto weight=[&](const SideContext& side) {
      return detail::reciprocalAssembly() && !side.specialNet() ? 1.0 : study::couplingWeight(consistent,count,side.specialNet());
    };
    foldCoupling(low_side, span_length * caps.left * weight(low_side));
    foldCoupling(high_side, span_length * caps.right * weight(high_side));
    return;
  }

  if (explicit_cross)
    throw std::runtime_error("explicit crossing CC requires a separated component table or grid");

  if (low_side.occupied() && high_side.occupied()) {
    const parser::CapacitanceResult low_side_cap =
        cap_query_.nearCap(below_layer, above_layer, low_side.spacing);
    const parser::CapacitanceResult high_side_cap =
        cap_query_.nearCap(below_layer, above_layer, high_side.spacing);

    accumulateGround(low_side, span_length * low_side_cap.ground_cap);
    accumulateGround(high_side, span_length * high_side_cap.ground_cap);
    foldCoupling(low_side, span_length * low_side_cap.coupling_cap / 2.0);
    foldCoupling(high_side, span_length * high_side_cap.coupling_cap / 2.0);
    return;
  }

  if (low_side.occupied() || high_side.occupied()) {
    const SideContext& occupied_side = low_side.occupied() ? low_side : high_side;
    const parser::CapacitanceResult occupied_side_cap =
        cap_query_.nearCap(below_layer, above_layer, occupied_side.spacing);

    accumulateGround(occupied_side, 2.0 * span_length * occupied_side_cap.ground_cap);
    foldCoupling(occupied_side, span_length * occupied_side_cap.coupling_cap);
    return;
  }

  const parser::CapacitanceResult far_cap =
      cap_query_.farthestCap(below_layer, above_layer);
  edge_ground_caps_[edge_idx_] +=
      2.0 * span_length * (far_cap.ground_cap + far_cap.coupling_cap);
}

void EdgeCapAccumulator::accumulateFarPair(Micron span_length,
                                           const std::string& below_layer,
                                           const std::string& above_layer,
                                           F64 weight,
                                           Dbu span_lo,
                                           Dbu span_hi,
                                           const TopoEdge* below_cross,
                                           const TopoEdge* above_cross,
                                           bool always_coupling)
{
  if (span_length <= 0.0 || !(weight > 0.0)) {
    return;
  }
  span_lo_ = span_lo;
  span_hi_ = span_hi;
  const bool explicit_cross = detail::explicitCrossingCoupling() || always_coupling;

  // Arguments are already integrated over length (fF), not fF/um.
  auto deposit = [&](F64 below_cap, F64 above_cap) {
    if (explicit_cross) {
      foldCrossing(below_cross, weight * below_cap);
      foldCrossing(above_cross, weight * above_cap);
    } else {
      edge_ground_caps_[edge_idx_] += weight * (below_cap + above_cap);
    }
  };

  static study::MultiNeighborCache multi(topo_pool_, layer_table_);
  if (multi.active()) {
    const auto& master = topo_pool_.get_edge_pool().at(edge_global_idx_);
    const auto parts = multi.pieces(master, span_lo, span_hi,
                                    span_length / double(span_hi - span_lo),
                                    cap_query_.layerName(), below_layer, above_layer);
    if (!multi.collecting()) {
      if (!detail::reciprocalAssembly() || !multi.separatedCrossing()) {
        return;
      }
      for (const auto& part : parts) {
        if (part.key == "__ZERO" || part.key == "__FALLBACK") {
          continue;
        }
        const auto& c = multi.caps(part);
        const auto crossing_offset = 1 + part.neighbors.size();
        if (c.size() != crossing_offset + bool(part.finite) + 2) {
          continue;
        }
        const double length = span_length / double(span_hi - span_lo) * (part.hi - part.lo);
        deposit(length * c[crossing_offset], length * c[crossing_offset + 1]);
      }
      return;
    }
  }

  static const auto grid = []() -> std::unique_ptr<const study::PatternGrid> {
    const char* path = std::getenv("IRCX_PATTERN_GRID");
    return path && *path ? std::make_unique<const study::PatternGrid>(path) : nullptr;
  }();
  if (grid != nullptr) {
    const auto caps = grid->query(cap_query_.layerName(), below_layer, above_layer,
                                  cap_query_.width(), -1.0, -1.0);
    deposit(span_length * caps.lower, span_length * caps.upper);
    return;
  }

  const parser::CapacitanceResult far_cap =
      cap_query_.farthestCap(below_layer, above_layer);
  deposit(0.5 * span_length * far_cap.coupling_cap,
          0.5 * span_length * far_cap.coupling_cap);
}

void EdgeCapAccumulator::accumulateGround(const SideContext& side,
                                          F64 ground_cap_ff)
{
  if (ground_cap_ff <= 0.0 || !side.occupied()) {
    return;
  }

  edge_ground_caps_[edge_idx_] += side.sameNet() ? ground_cap_ff / 2.0
                                                 : ground_cap_ff;
}


void EdgeCapAccumulator::foldCoupling(const SideContext& side,
                                      F64 coupling_cap_ff)
{
  if (!side.occupied() || coupling_cap_ff < 0.0 || (coupling_cap_ff==0.0 && !detail::reciprocalAssembly())) {
    return;
  }
  if (side.specialNet()) {
    edge_ground_caps_[edge_idx_] += coupling_cap_ff;
    return;
  }
  if (side.sameNet()) {
    return;
  }

  const Size adjacent_edge_global_idx = topo_pool_.get_edge_index(*side.adjacent);
  rc_table_.appendNetCcapEntry(
      net_idx_,
      edge_global_idx_,
      adjacent_edge_global_idx,
      corner_idx_,
      static_cast<F32>(coupling_cap_ff), span_lo_, span_hi_);
}

auto EdgeCapAccumulator::crossingContextLayerSpan(const std::string& below_layer,
                                            const std::string& above_layer) const -> Size
{
  // Compatibility selector for the M1..M8 process naming convention. Process
  // IDs are tech-file indices, not physical stack positions. An absent side,
  // SUBSTRATE, or an unnumbered name leaves this experimental gate disabled.
  auto ordinal = [](const std::string& name) -> Size {
    if (name.empty() || name == "SUBSTRATE" || name == "-") {
      return 0;
    }
    std::size_t pos = name.find_first_of("0123456789");
    if (pos == std::string::npos) {
      return 0;
    }
    return static_cast<Size>(std::strtol(name.c_str() + pos, nullptr, 10));
  };
  if (above_layer.empty() || above_layer == "-") {
    return 0;
  }
  const Size lower = ordinal(below_layer);
  const Size upper = ordinal(above_layer);
  if (lower == 0 || upper == 0) {
    return 0;
  }
  return upper > lower ? upper - lower : lower - upper;
}

void EdgeCapAccumulator::foldCrossing(const TopoEdge* partner, F64 cap,
                                      bool same_net_as_coupling)
{
  if (!partner) {
    if (cap != 0.) throw std::runtime_error("crossing capacitance has no conductor identity");
    return;
  }
  if (!std::isfinite(cap) || cap < 0.) throw std::runtime_error("invalid crossing capacitance");
  if (partner->get_net_id() == kSpecialNetId) {
    edge_ground_caps_[edge_idx_] += cap;
  } else if (partner->get_net_id() != net_idx_) {
    rc_table_.appendCrossCcapEntry(net_idx_, edge_global_idx_,
        topo_pool_.get_edge_index(*partner), corner_idx_, cap);
  } else if (same_net_as_coupling) {
    // Preserve the multi-table experiment's intra-net two-terminal channel.
    // This is a modeling policy, separate from inter-net coupling accuracy.
    rc_table_.appendCrossCcapEntry(net_idx_, edge_global_idx_,
        topo_pool_.get_edge_index(*partner), corner_idx_, cap);
  }
}

void EdgeCapAccumulator::foldCrossingPartners(const TopoEdge* partner,
    const std::vector<CrossPartner>* fragments, F64 cap, bool same_net_as_coupling)
{
  if (!fragments) {
    foldCrossing(partner,cap,same_net_as_coupling);
    return;
  }
  for (const auto& fragment : *fragments) {
    F64 weight=fragment.fraction;
    if(fragment.a0!=fragment.a1) {
      const Dbu lo=std::max(span_lo_,fragment.a0), hi=std::min(span_hi_,fragment.a1);
      if(lo>=hi)continue;
      weight*=static_cast<F64>(hi-lo)/static_cast<F64>(span_hi_-span_lo_);
    }
    foldCrossing(fragment.edge,cap*weight,same_net_as_coupling);
  }
}

}  // namespace ircx
