// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
#pragma once

#include <algorithm>
#include <cstdint>
#include <limits>
#include <queue>
#include <tuple>
#include <vector>
#include "TopoPool.hh"

namespace ircx::detail {

// Geometry remains integer DBU. Half an odd width rounds down on each side;
// additions saturate before converting back to Dbu.
inline GtlRectI crossContextRect(const TopoEdge& edge,bool half_width,Dbu target_half_width=0) {
  const auto& r=edge.get_shape();
  if(!half_width && target_half_width==0)return r;
  using Wide=std::int64_t;
  Wide x0=geom::minX(r),x1=geom::maxX(r),y0=geom::minY(r),y1=geom::maxY(r);
  if(edge.is_horz()){const Wide d=half_width?(y1-y0)/2:target_half_width;y0-=d;y1+=d;}
  else {const Wide d=half_width?(x1-x0)/2:target_half_width;x0-=d;x1+=d;}
  auto narrow=[](Wide a){return static_cast<Dbu>(std::clamp(a,Wide(std::numeric_limits<Dbu>::min()),Wide(std::numeric_limits<Dbu>::max())));};
  return GtlRectI(narrow(x0),narrow(y0),narrow(x1),narrow(y1));
}

struct ExpandedCrossCandidate {
  Dbu lo,hi,physical_lo,physical_hi;
  std::size_t owner;
};
struct CrossOwnedInterval {Dbu lo,hi;std::size_t owner;};

// Lower envelope of distance to actual metal over the expanded supports.
// At any coordinate only the nearest left/right metal can win. Three lazy
// heaps keep this O(n log n), avoiding pairwise intersection of expansions.
inline std::vector<CrossOwnedInterval> closestCrossOwners(const std::vector<ExpandedCrossCandidate>& hits) {
  enum Phase : unsigned char {absent,right,physical,left};
  struct Event {Dbu at;std::size_t hit;Phase phase;};
  std::vector<Event> events;events.reserve(4*hits.size());
  for(std::size_t i=0;i<hits.size();++i) {
    const auto& h=hits[i];if(h.lo>=h.hi)continue;
    const Phase initial=h.lo<h.physical_lo?right:(h.lo<h.physical_hi?physical:left);
    events.push_back({h.lo,i,initial});events.push_back({h.hi,i,absent});
    if(h.lo<h.physical_lo && h.physical_lo<h.hi)events.push_back({h.physical_lo,i,physical});
    if(h.lo<h.physical_hi && h.physical_hi<h.hi)events.push_back({h.physical_hi,i,left});
  }
  std::sort(events.begin(),events.end(),[](const Event& a,const Event& b){return a.at<b.at;});
  using Key=std::tuple<std::int64_t,std::size_t,std::size_t>;
  using Heap=std::priority_queue<Key,std::vector<Key>,std::greater<Key>>;
  Heap lhs,rhs,metal;
  std::vector<Phase> phase(hits.size(),absent);
  std::vector<CrossOwnedInterval> out;out.reserve(hits.size()*2);
  auto emit=[&](Dbu lo,Dbu hi,std::size_t id) {
    if(lo>=hi)return;
    if(!out.empty() && out.back().hi==lo && out.back().owner==id)out.back().hi=hi;
    else out.push_back({lo,hi,id});
  };
  auto clean=[&](Heap& heap,Phase expected) {
    while(!heap.empty() && phase[std::get<2>(heap.top())]!=expected)heap.pop();
  };
  std::size_t at=0;
  while(at<events.size()) {
    const Dbu lo=events[at].at;
    do {
      const auto& event=events[at++];const auto& h=hits[event.hit];phase[event.hit]=event.phase;
      if(event.phase==left)lhs.push({-std::int64_t(h.physical_hi),h.owner,event.hit});
      if(event.phase==right)rhs.push({h.physical_lo,h.owner,event.hit});
      if(event.phase==physical)metal.push({0,h.owner,event.hit});
    }while(at<events.size() && events[at].at==lo);
    if(at==events.size())break;
    const Dbu hi=events[at].at;
    clean(lhs,left);clean(rhs,right);clean(metal,physical);
    if(!metal.empty()){emit(lo,hi,std::get<1>(metal.top()));continue;}
    if(lhs.empty() && rhs.empty())continue;
    if(lhs.empty()){emit(lo,hi,std::get<1>(rhs.top()));continue;}
    if(rhs.empty()){emit(lo,hi,std::get<1>(lhs.top()));continue;}
    const std::int64_t end=-std::get<0>(lhs.top()),start=std::get<0>(rhs.top());
    const Dbu cut=static_cast<Dbu>(std::clamp(end+(start-end)/2,std::int64_t(lo),std::int64_t(hi)));
    emit(lo,cut,std::get<1>(lhs.top()));emit(cut,hi,std::get<1>(rhs.top()));
  }
  return out;
}
}  // namespace ircx::detail
