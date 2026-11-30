// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
#pragma once
#include <boost/geometry.hpp>
#include <boost/geometry/index/rtree.hpp>
#include <algorithm>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>
#include "Pixel.hh"
#include "NetEnvironment.hh"
#include "ExpandedCrossIntervals.hh"

namespace ircx::detail {

// Packed, immutable spatial index. Unlike the pixel mask, an occupied span
// retains its conductor identity. Build after the topology stops reallocating.
class CrossConductorIndex {
  // Every 32-bit DBU coordinate is exactly representable in double. Widen the
  // index arithmetic so Boost's (min + max) / 2 centroid cannot overflow near
  // a saturated expansion boundary; returned geometry still uses integer DBU.
  using Point = boost::geometry::model::point<double, 2, boost::geometry::cs::cartesian>;
  using Box = boost::geometry::model::box<Point>;
  using Value = std::pair<Box, std::size_t>;
  using Tree = boost::geometry::index::rtree<Value, boost::geometry::index::rstar<16>>;
  std::vector<const TopoEdge*> edges_;
  std::vector<Value> pending_;
  Tree tree_;
  bool built_{false};
  bool half_width_{false};

 public:
  struct OwnerSpan {
    Dbu a0, a1;
    const TopoEdge* edge;
    CrossFragments fragments;
  };

  void setHalfWidthExpansion(bool enabled) {
    if(built_ || !edges_.empty())throw std::logic_error("cross expansion is immutable");
    half_width_=enabled;
  }

  // Partition the physical footprint, not just its centerline. A wire split
  // across the master's width must share its crossing channel among the pieces.
  // Fractions are constant within each returned longitudinal interval.
  std::vector<OwnerSpan> owners(const LineSegmentI& line, Dbu fixed_lo, Dbu fixed_hi,Dbu target_half_width=0) const {
    if (!built_) throw std::logic_error("cross index not built");
    if (line.lo>=line.hi || fixed_lo>=fixed_hi) return {};
    if(half_width_ || target_half_width>0)return expandedOwners(line,fixed_lo,fixed_hi,target_half_width);
    const Box box = line.is_horz ? Box(Point(line.lo,fixed_lo),Point(line.hi,fixed_hi))
                                : Box(Point(fixed_lo,line.lo),Point(fixed_hi,line.hi));
    struct Hit {Dbu lo,hi,flo,fhi;std::size_t id;};
    std::vector<Hit> hits;
    std::vector<Dbu> cuts{line.lo,line.hi};
    for (auto it=tree_.qbegin(boost::geometry::index::intersects(box));it!=tree_.qend();++it) {
      const auto& edge=*edges_[it->second];
      if(edge.is_horz()==line.is_horz)continue;
      const auto& r=edge.get_shape();
      const Dbu lo=std::max(line.lo,line.is_horz?geom::minX(r):geom::minY(r));
      const Dbu hi=std::min(line.hi,line.is_horz?geom::maxX(r):geom::maxY(r));
      const Dbu flo=std::max(fixed_lo,edge.get_lo()), fhi=std::min(fixed_hi,edge.get_hi());
      if(lo<hi && flo<fhi){hits.push_back({lo,hi,flo,fhi,it->second});cuts.push_back(lo);cuts.push_back(hi);}
    }
    std::sort(hits.begin(),hits.end(),[](const Hit&a,const Hit&b){return a.id<b.id;});
    std::sort(cuts.begin(),cuts.end());cuts.erase(std::unique(cuts.begin(),cuts.end()),cuts.end());
    std::vector<OwnerSpan> out;out.reserve(cuts.size());
    for(std::size_t i=0;i+1<cuts.size();++i){
      const Dbu lo=cuts[i],hi=cuts[i+1];
      std::vector<Dbu> fixed_cuts;
      for(const auto& h:hits)if(h.lo<=lo && h.hi>=hi){fixed_cuts.push_back(h.flo);fixed_cuts.push_back(h.fhi);}
      std::sort(fixed_cuts.begin(),fixed_cuts.end());
      fixed_cuts.erase(std::unique(fixed_cuts.begin(),fixed_cuts.end()),fixed_cuts.end());
      std::vector<F64> widths(hits.size(),0.); F64 covered=0.;
      for(std::size_t j=0;j+1<fixed_cuts.size();++j){
        for(std::size_t k=0;k<hits.size();++k){const auto& h=hits[k];
          if(h.lo<=lo && h.hi>=hi && h.flo<=fixed_cuts[j] && h.fhi>=fixed_cuts[j+1]){
            const F64 width=static_cast<F64>(fixed_cuts[j+1])-fixed_cuts[j];
            widths[k]+=width;covered+=width;break;
          }
        }
      }
      std::vector<CrossPartner> partners;
      for(std::size_t k=0;k<hits.size();++k)if(widths[k]>0.)partners.push_back({edges_[hits[k].id],widths[k]/covered});
      if(partners.empty())out.push_back({lo,hi,nullptr,{}});
      else if(partners.size()==1)out.push_back({lo,hi,partners.front().edge,{}});
      else {
        const auto* first=partners.front().edge;
        out.push_back({lo,hi,first,std::make_shared<const std::vector<CrossPartner>>(std::move(partners))});
      }
    }
    return out;
  }

  void add(const TopoEdge& edge) {
    if (built_) throw std::logic_error("cross index is immutable after build");
    if (edge.is_via()) return;
    const auto r = crossContextRect(edge,half_width_);
    if (geom::minX(r) >= geom::maxX(r) || geom::minY(r) >= geom::maxY(r)) return;
    pending_.push_back({Box(Point(geom::minX(r), geom::minY(r)),
                            Point(geom::maxX(r), geom::maxY(r))), edges_.size()});
    edges_.push_back(&edge);
  }

  void build() {
    tree_ = Tree(pending_.begin(), pending_.end());
    std::vector<Value>().swap(pending_);
    built_ = true;
  }

  std::vector<PixelOverlap> overlap(const LineSegmentI& line,Dbu target_half_width=0) const {
    if (!built_) throw std::logic_error("cross index not built");
    const Dbu lo = std::min(line.lo, line.hi), hi = std::max(line.lo, line.hi);
    if (lo == hi) return {};
    // In target-width mode the tree holds physical boxes. Widen only the
    // query's longitudinal support to find conductors whose expansion enters
    // the target. The shared immutable tree is reused for every target width.
    const double qlo=static_cast<double>(lo)-target_half_width;
    const double qhi=static_cast<double>(hi)+target_half_width;
    const Box box = line.is_horz ? Box(Point(qlo,line.coord), Point(qhi,line.coord))
                                : Box(Point(line.coord,qlo), Point(line.coord,qhi));
    const bool extending=half_width_ || target_half_width>0;
    struct Hit { Dbu lo, hi; std::size_t id; };
    std::vector<Hit> hits;
    std::vector<ExpandedCrossCandidate> expanded;
    for (auto it = tree_.qbegin(boost::geometry::index::intersects(box)); it != tree_.qend(); ++it) {
      const auto* edge = edges_[it->second];
      if (edge->is_horz() == line.is_horz) continue;
      const auto r = crossContextRect(*edge,half_width_,target_half_width);
      const Dbu a = std::max(lo, line.is_horz ? geom::minX(r) : geom::minY(r));
      const Dbu b = std::min(hi, line.is_horz ? geom::maxX(r) : geom::maxY(r));
      if(a<b && extending) {
        const auto& physical=edge->get_shape();
        expanded.push_back({a,b,line.is_horz?geom::minX(physical):geom::minY(physical),
                           line.is_horz?geom::maxX(physical):geom::maxY(physical),it->second});
      } else if (a < b) hits.push_back({a,b,it->second});
    }
    if(extending) {
      std::vector<PixelOverlap> out;
      for(const auto& span:closestCrossOwners(expanded))out.push_back({span.lo,span.hi,edges_[span.owner]});
      return out;
    }
    if (hits.empty()) return {};
    std::sort(hits.begin(), hits.end(), [](const Hit& a, const Hit& b) {
      return a.lo != b.lo ? a.lo < b.lo : a.id < b.id;
    });
    // Sweep only candidate endpoints. Stable insertion order resolves duplicate
    // geometry without double charging it; adjacent different owners stay split.
    std::vector<Dbu> cuts; cuts.reserve(hits.size()*2);
    for (const auto& h : hits) { cuts.push_back(h.lo); cuts.push_back(h.hi); }
    std::sort(cuts.begin(), cuts.end());
    cuts.erase(std::unique(cuts.begin(), cuts.end()), cuts.end());
    using Active = std::pair<std::size_t,Dbu>;
    std::priority_queue<Active, std::vector<Active>, std::greater<Active>> active;
    std::vector<PixelOverlap> out; out.reserve(hits.size());
    std::size_t next = 0;
    for (std::size_t i=0; i+1<cuts.size(); ++i) {
      const Dbu a=cuts[i], b=cuts[i+1];
      while (next<hits.size() && hits[next].lo<=a) {
        active.push({hits[next].id,hits[next].hi}); ++next;
      }
      while (!active.empty() && active.top().second<=a) active.pop();
      if (active.empty()) continue;
      const auto* owner=edges_[active.top().first];
      if (!out.empty() && out.back().a1==a && out.back().edge==owner) out.back().a1=b;
      else out.push_back({a,b,owner});
    }
    return out;
  }

 private:
  std::vector<OwnerSpan> expandedOwners(const LineSegmentI& line,Dbu fixed_lo,Dbu fixed_hi,Dbu target_half_width) const {
    const double qlo=static_cast<double>(line.lo)-target_half_width;
    const double qhi=static_cast<double>(line.hi)+target_half_width;
    const Box box=line.is_horz?Box(Point(qlo,fixed_lo),Point(qhi,fixed_hi))
                              :Box(Point(fixed_lo,qlo),Point(fixed_hi,qhi));
    struct Hit {ExpandedCrossCandidate candidate;Dbu flo,fhi;};
    std::vector<Hit> hits;std::vector<Dbu> fixed_cuts;
    for(auto it=tree_.qbegin(boost::geometry::index::intersects(box));it!=tree_.qend();++it) {
      const auto& edge=*edges_[it->second];if(edge.is_horz()==line.is_horz)continue;
      const auto r=crossContextRect(edge,half_width_,target_half_width);const auto& p=edge.get_shape();
      const Dbu lo=std::max(line.lo,line.is_horz?geom::minX(r):geom::minY(r));
      const Dbu hi=std::min(line.hi,line.is_horz?geom::maxX(r):geom::maxY(r));
      const Dbu flo=std::max(fixed_lo,edge.get_lo()),fhi=std::min(fixed_hi,edge.get_hi());
      if(lo>=hi || flo>=fhi)continue;
      hits.push_back({{lo,hi,line.is_horz?geom::minX(p):geom::minY(p),
                          line.is_horz?geom::maxX(p):geom::maxY(p),it->second},flo,fhi});
      fixed_cuts.push_back(flo);fixed_cuts.push_back(fhi);
    }
    if(hits.size()==1 && hits.front().candidate.lo==line.lo && hits.front().candidate.hi==line.hi)
      return {{line.lo,line.hi,edges_[hits.front().candidate.owner],{}}};
    std::sort(fixed_cuts.begin(),fixed_cuts.end());
    fixed_cuts.erase(std::unique(fixed_cuts.begin(),fixed_cuts.end()),fixed_cuts.end());
    struct Cell {CrossOwnedInterval span;F64 width;};
    std::vector<Cell> cells;std::vector<Dbu> cuts{line.lo,line.hi};
    std::vector<ExpandedCrossCandidate> active;active.reserve(hits.size());
    for(std::size_t i=0;i+1<fixed_cuts.size();++i) {
      active.clear();
      for(const auto& h:hits)if(h.flo<=fixed_cuts[i] && fixed_cuts[i+1]<=h.fhi)active.push_back(h.candidate);
      for(const auto& span:closestCrossOwners(active)) {
        cells.push_back({span,static_cast<F64>(fixed_cuts[i+1])-fixed_cuts[i]});
        cuts.push_back(span.lo);cuts.push_back(span.hi);
      }
    }
    std::sort(cuts.begin(),cuts.end());cuts.erase(std::unique(cuts.begin(),cuts.end()),cuts.end());
    std::vector<OwnerSpan> out;
    for(std::size_t i=0;i+1<cuts.size();++i) {
      const Dbu lo=cuts[i],hi=cuts[i+1];
      std::vector<std::pair<std::size_t,F64>> weights;
      for(const auto& c:cells)if(c.span.lo<=lo && hi<=c.span.hi)weights.push_back({c.span.owner,c.width});
      std::sort(weights.begin(),weights.end());
      std::vector<CrossPartner> partners;F64 total=0.;
      for(const auto& [id,width]:weights) {
        total+=width;
        if(!partners.empty() && partners.back().edge==edges_[id])partners.back().fraction+=width;
        else partners.push_back({edges_[id],width});
      }
      if(partners.empty()){out.push_back({lo,hi,nullptr,{}});continue;}
      for(auto& p:partners)p.fraction/=total;
      const auto* primary=partners.front().edge;
      if(partners.size()==1)out.push_back({lo,hi,primary,{}});
      else out.push_back({lo,hi,primary,std::make_shared<const std::vector<CrossPartner>>(std::move(partners))});
    }
    return out;
  }
};
}  // namespace ircx::detail
