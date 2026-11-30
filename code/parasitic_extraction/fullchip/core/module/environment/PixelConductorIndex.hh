// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
#pragma once

#include <boost/geometry.hpp>
#include <boost/geometry/index/rtree.hpp>
#include <algorithm>
#include <stdexcept>
#include <vector>
#include "NetEnvironment.hh"
#include "Pixel.hh"

namespace ircx::detail {

// Sparse ownership beside the existing boolean mask. Index the very same
// inclusive raster cells, but leave Pixel::overlap responsible for coverage.
class PixelConductorIndex {
  using Point=boost::geometry::model::point<Dbu,2,boost::geometry::cs::cartesian>;
  using Box=boost::geometry::model::box<Point>;
  using Value=std::pair<Box,std::size_t>;
  using Tree=boost::geometry::index::rtree<Value,boost::geometry::index::rstar<16>>;
  const Pixel* grid_{nullptr};
  std::vector<const TopoEdge*> edges_;
  std::vector<Value> pending_;
  Tree tree_;
  bool built_{false};

 public:
  struct Ownership {const TopoEdge* edge{nullptr}; CrossFragments fragments;};

  void setGrid(const Pixel& grid) {
    if(built_ || !edges_.empty())throw std::logic_error("pixel owner grid is immutable");
    grid_=&grid;
  }

  void add(const TopoEdge& edge) {
    if(built_ || !grid_)throw std::logic_error("pixel owner index is not writable");
    if(edge.is_via())return;
    const auto& r=edge.get_shape();
    const Dbu x0=geom::minX(r),x1=geom::maxX(r),y0=geom::minY(r),y1=geom::maxY(r);
    const auto& g=*grid_;
    if(x0>=x1 || y0>=y1 || x1<g.idxToXCoord(0) || x0>g.idxToXCoord(g.get_nx()-1)
       || y1<g.idxToYCoord(0) || y0>g.idxToYCoord(g.get_ny()-1))return;
    const Dbu ix0=std::clamp(g.coordToXIdx(x0),Dbu(0),g.get_nx()-1);
    const Dbu ix1=std::clamp(g.coordToXIdx(x1),Dbu(0),g.get_nx()-1);
    const Dbu iy0=std::clamp(g.coordToYIdx(y0),Dbu(0),g.get_ny()-1);
    const Dbu iy1=std::clamp(g.coordToYIdx(y1),Dbu(0),g.get_ny()-1);
    pending_.push_back({Box(Point(ix0,iy0),Point(ix1,iy1)),edges_.size()});
    edges_.push_back(&edge);
  }

  void build() {
    if(!grid_)throw std::logic_error("pixel owner grid missing");
    tree_=Tree(pending_.begin(),pending_.end());
    std::vector<Value>().swap(pending_);built_=true;
  }

  Ownership owners(const LineSegmentI& line,Dbu fixed_lo,Dbu fixed_hi) const {
    if(!built_)throw std::logic_error("pixel owner index not built");
    if(line.lo>=line.hi || fixed_lo>=fixed_hi)return {};
    const auto& g=*grid_;
    auto along_idx=[&](Dbu a){return line.is_horz?g.coordToXIdx(a):g.coordToYIdx(a);};
    auto fixed_idx=[&](Dbu a){return line.is_horz?g.coordToYIdx(a):g.coordToXIdx(a);};
    auto along_coord=[&](Dbu i){return line.is_horz?g.idxToXCoord(i):g.idxToYCoord(i);};
    auto fixed_coord=[&](Dbu i){return line.is_horz?g.idxToYCoord(i):g.idxToXCoord(i);};
    const Dbu row=fixed_idx(line.coord);
    const Dbu f0=std::min(row,fixed_idx(fixed_lo)),f1=std::max(row,fixed_idx(fixed_hi));
    const Dbu a0=along_idx(line.lo),a1=along_idx(line.hi);
    const Box box=line.is_horz?Box(Point(a0,f0),Point(a1,f1)):Box(Point(f0,a0),Point(f1,a1));
    struct Hit {Dbu lo,hi,plo,phi,flo,fhi,rlo,rhi;std::size_t id;bool center;};
    std::vector<Hit> hits;
    std::vector<Dbu> cuts{line.lo,line.hi};
    for(auto it=tree_.qbegin(boost::geometry::index::intersects(box));it!=tree_.qend();++it) {
      const auto& e=*edges_[it->second];
      if(e.is_horz()==line.is_horz)continue;
      const auto& b=it->first;
      const Dbu x0=boost::geometry::get<boost::geometry::min_corner,0>(b);
      const Dbu x1=boost::geometry::get<boost::geometry::max_corner,0>(b);
      const Dbu y0=boost::geometry::get<boost::geometry::min_corner,1>(b);
      const Dbu y1=boost::geometry::get<boost::geometry::max_corner,1>(b);
      const Dbu lo=std::max(line.lo,along_coord(line.is_horz?x0:y0));
      const Dbu hi=std::min(line.hi,along_coord((line.is_horz?x1:y1)+1));
      if(lo>=hi)continue;
      const Dbu low=line.is_horz?y0:x0,high=line.is_horz?y1:x1;
      const auto& r=e.get_shape();
      hits.push_back({lo,hi,line.is_horz?geom::minX(r):geom::minY(r),line.is_horz?geom::maxX(r):geom::maxY(r),
                     std::max(fixed_lo,e.get_lo()),std::min(fixed_hi,e.get_hi()),
                     std::max(fixed_lo,fixed_coord(low)),std::min(fixed_hi,fixed_coord(high+1)),
                     it->second,low<=row && row<=high});
      cuts.push_back(lo);cuts.push_back(hi);
      // Only boundary cells can have partial physical occupancy. Interior
      // cells share fractions and can be processed as a single interval.
      for(Dbu cut:{along_coord((line.is_horz?x0:y0)+1),along_coord(line.is_horz?x1:y1)})
        if(line.lo<cut && cut<line.hi)cuts.push_back(cut);
    }
    if(hits.size()==1 && hits.front().lo==line.lo && hits.front().hi==line.hi)
      return {edges_[hits.front().id],{}};
    std::sort(hits.begin(),hits.end(),[](const Hit& a,const Hit& b){return a.id<b.id;});
    std::sort(cuts.begin(),cuts.end());cuts.erase(std::unique(cuts.begin(),cuts.end()),cuts.end());
    std::vector<CrossPartner> partners;
    std::vector<Dbu> fixed_cuts;fixed_cuts.reserve(2*hits.size());
    std::vector<Dbu> along_cuts;along_cuts.reserve(2*hits.size());
    std::vector<F64> widths(hits.size());
    for(std::size_t i=0;i+1<cuts.size();++i) {
      const Dbu lo=cuts[i],hi=cuts[i+1];
      const Dbu cell_lo=along_coord(along_idx(lo)),cell_hi=along_coord(along_idx(hi-1)+1);
      auto measure=[&](bool physical_width,bool physical_length) {
        fixed_cuts.clear();along_cuts.clear();std::fill(widths.begin(),widths.end(),0.);
        for(const auto& h:hits)if(h.lo<=lo && hi<=h.hi) {
          const Dbu a=physical_width?h.flo:h.rlo,b=physical_width?h.fhi:h.rhi;
          const Dbu x=physical_length?std::max(cell_lo,h.plo):cell_lo;
          const Dbu y=physical_length?std::min(cell_hi,h.phi):cell_hi;
          if(a<b && x<y){fixed_cuts.push_back(a);fixed_cuts.push_back(b);along_cuts.push_back(x);along_cuts.push_back(y);}
        }
        std::sort(fixed_cuts.begin(),fixed_cuts.end());
        fixed_cuts.erase(std::unique(fixed_cuts.begin(),fixed_cuts.end()),fixed_cuts.end());
        std::sort(along_cuts.begin(),along_cuts.end());
        along_cuts.erase(std::unique(along_cuts.begin(),along_cuts.end()),along_cuts.end());
        F64 covered=0.;
        for(std::size_t j=0;j+1<fixed_cuts.size();++j)
          for(std::size_t x=0;x+1<along_cuts.size();++x)for(std::size_t k=0;k<hits.size();++k) {
          const auto& h=hits[k];const Dbu a=physical_width?h.flo:h.rlo,b=physical_width?h.fhi:h.rhi;
          if(h.lo<=lo && hi<=h.hi && a<=fixed_cuts[j] && fixed_cuts[j+1]<=b
             && (!physical_length || (h.plo<=along_cuts[x] && along_cuts[x+1]<=h.phi))) {
            const F64 area=(static_cast<F64>(fixed_cuts[j+1])-fixed_cuts[j])
                          *(static_cast<F64>(along_cuts[x+1])-along_cuts[x]);
            widths[k]+=area;covered+=area;break;
          }
        }
        return covered;
      };
      // Share a pixel between distinct physical strips by occupied area.
      // Deduplicate overlapping metal by stable insertion order. At an
      // endpoint-only occupied cell, extend transverse physical fractions;
      // for entirely pixel-only context fall back to raster support.
      F64 covered=measure(true,true);
      if(covered==0.)covered=measure(true,false);
      if(covered==0.)covered=measure(false,false);
      if(covered==0.)for(std::size_t k=0;k<hits.size();++k) {
        if(hits[k].lo<=lo && hi<=hits[k].hi && hits[k].center){widths[k]=covered=1.;break;}
      }
      if(covered==0.)throw std::runtime_error("occupied pixel interval has no conductor owner");
      for(std::size_t k=0;k<hits.size();++k)if(widths[k]>0.)
        partners.push_back({edges_[hits[k].id],widths[k]/covered,lo,hi});
    }
    if(partners.empty())throw std::runtime_error("occupied pixel interval has no ownership");
    const auto* first=partners.front().edge;
    if(std::all_of(partners.begin(),partners.end(),[&](const CrossPartner& p){return p.edge==first;}))
      return {first,{}};
    return {first,std::make_shared<const std::vector<CrossPartner>>(std::move(partners))};
  }
};
}  // namespace ircx::detail
