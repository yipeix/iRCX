// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
#pragma once
#include <algorithm>
#include <cstdint>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ircx::detail {
// Rectangles are expressed in query-axis coordinates, without a raster origin.
class ExactCrossCoverage {
 public:
  using Coordinate=std::int64_t;
  using Span=std::pair<Coordinate,Coordinate>;
 private:
  struct Rect {Coordinate lo,hi,flo,fhi;};
  std::vector<Rect> rectangles_;
  Coordinate max_width_=0;
  bool built_=false;
 public:
  void add(Coordinate lo,Coordinate hi,Coordinate flo,Coordinate fhi) {
    if(hi<=lo || fhi<=flo)return;
    rectangles_.push_back({lo,hi,flo,fhi});
    max_width_=std::max(max_width_,hi-lo);built_=false;
  }
  void build() {
    std::sort(rectangles_.begin(),rectangles_.end(),[](const Rect& a,const Rect& b){return a.lo<b.lo;});
    built_=true;
  }
  std::vector<Span> query(Coordinate lo,Coordinate hi,Coordinate fixed,Coordinate extension=0) const {
    if(!built_)throw std::logic_error("exact crossing index not built");
    if(extension<0)throw std::invalid_argument("negative crossing extension");
    if(hi<=lo)return {};
    // Geometry and half-widths originate from 32-bit DBU coordinates;
    // widen arithmetic before expanding the query and conductor intervals.
    auto first=std::lower_bound(rectangles_.begin(),rectangles_.end(),lo-max_width_-extension,
      [](const Rect& r,Coordinate x){return r.lo<x;});
    std::vector<Span> spans;
    for(auto it=first;it!=rectangles_.end() && it->lo<hi+extension;++it) {
      if(it->hi+extension<=lo || fixed<it->flo || fixed>it->fhi)continue;
      spans.emplace_back(std::max(lo,it->lo-extension),std::min(hi,it->hi+extension));
    }
    std::vector<Span> merged;
    for(const auto& span:spans) {
      if(merged.empty() || merged.back().second<span.first)merged.push_back(span);
      else merged.back().second=std::max(merged.back().second,span.second);
    }
    return merged;
  }

  // Integrate a linearly tapered influence on each nearest-edge half-gap.
  // An isolated edge has support 2*d and integrated length d. Close fringes
  // compete at the gap midpoint instead of turning the entire gap into metal.
  std::vector<Span> queryFringe(Coordinate lo,Coordinate hi,Coordinate fixed,Coordinate extension) const {
    if(!built_)throw std::logic_error("exact crossing index not built");
    if(extension<0 || extension>std::numeric_limits<std::int32_t>::max())
      throw std::invalid_argument("fringe extension outside DBU range");
    if(extension==0)return query(lo,hi,fixed);
    if(hi<=lo)return {};
    const Coordinate reach=4*extension;
    auto first=std::lower_bound(rectangles_.begin(),rectangles_.end(),lo-max_width_-reach,
      [](const Rect& r,Coordinate x){return r.lo<x;});
    std::vector<Span> physical;
    for(auto it=first;it!=rectangles_.end() && it->lo<hi+reach;++it) {
      if(it->hi<=lo-reach || fixed<it->flo || fixed>it->fhi)continue;
      if(physical.empty() || physical.back().second<it->lo)physical.emplace_back(it->lo,it->hi);
      else physical.back().second=std::max(physical.back().second,it->hi);
    }
    auto margin=[&](Coordinate gap) -> Coordinate {
      if(gap>=reach)return extension;
      const long double g=gap;
      return std::llround(g*.5L-g*g/(16.L*extension));
    };
    std::vector<Span> out;out.reserve(physical.size());
    for(std::size_t i=0;i<physical.size();++i) {
      const auto& interval=physical[i];
      const Coordinate left=i?margin(interval.first-physical[i-1].second):extension;
      const Coordinate right=i+1<physical.size()?margin(physical[i+1].first-interval.second):extension;
      const Coordinate a=std::max(lo,interval.first-left),b=std::min(hi,interval.second+right);
      if(a<b)out.emplace_back(a,b);
    }
    return out;
  }
};
}
