// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
/**
 * @file EdgeCapAccumulator.hh
 * @brief iRCX module implementation detail.
 */
#pragma once

#include <span>

#include "CapTableQuery.hh"
#include "RCTable.hh"
#include "TopoPool.hh"
#include "LayerTable.hh"
#include "NetEnvironment.hh"

namespace ircx {

enum class AdjacentKind {
  kNone,
  kSpecialNet,
  kSameNet,
  kOtherNet
};

struct SideContext {
  Micron spacing{0};
  const TopoEdge* adjacent{nullptr};
  AdjacentKind kind{AdjacentKind::kNone};

  bool occupied() const { return adjacent != nullptr; }
  bool sameNet() const { return kind == AdjacentKind::kSameNet; }
  bool specialNet() const { return kind == AdjacentKind::kSpecialNet; }
};

auto makeSideContext(Micron spacing,
                     const TopoEdge* adjacent,
                     Size net_idx) -> SideContext;

class EdgeCapAccumulator
{
 public:
  EdgeCapAccumulator(const CapTableQuery& cap_query,
                     const TopoPool& topo_pool,
                     RCTable& rc_table,
                     std::span<F64> edge_ground_caps,
                     Size corner_idx,
                     Size net_idx,
                     Size edge_idx,
                     Size edge_global_idx,
                     const LayerTable* layer_table = nullptr);

  void accumulateSpan(Micron span_length,
                      const std::string& below_layer,
                      const std::string& above_layer,
                      const SideContext& low_side,
                      const SideContext& high_side,
                      Dbu span_lo,
                      Dbu span_hi,
                      bool allow_multi = true,
                      const TopoEdge* below_cross = nullptr,
                      const TopoEdge* above_cross = nullptr,
                      const std::vector<CrossPartner>* below_fragments = nullptr,
                      const std::vector<CrossPartner>* above_fragments = nullptr);

  // Farther crossing-layer pair: contributes only the crossing channels of a
  // context whose nearer conductor is absent, scaled by the unshielded width
  // share.  The reference ground and the same-layer lateral couplings of the
  // span stay owned by the primary pair, so nothing is counted twice.
  void accumulateFarPair(Micron span_length,
                         const std::string& below_layer,
                         const std::string& above_layer,
                         F64 weight,
                         Dbu span_lo,
                         Dbu span_hi,
                         const TopoEdge* below_cross,
                         const TopoEdge* above_cross,
                         bool always_coupling = false);

  // Cross-layer lateral coupling (layers 2..4 apart, same orientation, gap
  // below the ITF dense-spacing limit).  Coefficients come from a prebuilt
  // FDM2D table named by IRCX_XLAYER_TABLE; inert when that is unset.
  void accumulateCrossLayer(Micron micron_per_dbu, Dbu span_lo, Dbu span_hi);

  // FDM2D plane-retention curve: a patterned adjacent layer reduces the
  // capacitance to the infinite-plane model that .captab encodes.
  static auto planeRetention(double coverage) -> F64;

  // FDM2D transmission of cross-layer coupling through a patterned
  // intervening layer: empty corridor 1, solid plane 0.
  static auto corridorTransmission(double coverage) -> F64;

 private:
  void accumulateGround(const SideContext& side,
                        F64 ground_cap_ff);
  void foldCoupling(const SideContext& side,
                    F64 coupling_cap_ff);
  // Empirical numbered-layer span between the lower and upper environment
  // conductors, not master-to-partner distance. Missing/substrate sides give 0.
  auto crossingContextLayerSpan(const std::string& below_layer,
                                const std::string& above_layer) const -> Size;

  void foldCrossing(const TopoEdge* partner, F64 coupling_cap_ff,
                    bool same_net_as_coupling = false);
  void foldCrossingPartners(const TopoEdge* partner, const std::vector<CrossPartner>* fragments,
                            F64 cap, bool same_net_as_coupling = false);

  const CapTableQuery& cap_query_;
  const TopoPool& topo_pool_;
  const LayerTable* layer_table_;
  RCTable& rc_table_;
  std::span<F64> edge_ground_caps_;
  Size corner_idx_;
  Size net_idx_;
  Size edge_idx_;
  Size edge_global_idx_;
  Dbu span_lo_{};
  Dbu span_hi_{};
};

}  // namespace ircx
