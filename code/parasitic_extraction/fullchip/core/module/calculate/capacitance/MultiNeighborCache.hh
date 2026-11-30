// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
#pragma once
#include "TopoPool.hh"
#include "PatternCapacitanceTable.hpp"
#include "FinitePatternTable.hpp"
#include "FiniteNeighbors.hh"
#include "LayerTable.hh"
#include <memory>
#include <array>
#include "RankedNeighbors.hh"
#include <cstdlib>
#include <atomic>
#include <fstream>
#include <iomanip>
#include <map>
#include <mutex>
#include <set>
#include <tuple>
#include <sstream>
#include <unordered_map>
namespace study {
class MultiNeighborCache {
 struct Entry {const ircx::TopoEdge* edge;std::int64_t x0,x1;};
 struct LayerIndex {std::vector<std::size_t> ids;double max_half_width=0;};
 std::vector<Entry> entries_;
 std::unordered_map<const ircx::TopoEdge*,std::size_t> entry_ids_;
 std::atomic<std::int64_t> spans_{0},total_dbu_{0},duplicate_dbu_{0},overlap_spans_{0},overlap_dbu_{0},field_fallback_spans_{0},field_fallback_dbu_{0};
 std::map<std::pair<ircx::Size,bool>,LayerIndex> index_;
 bool active_=false;
 int rank_=2;
 std::unique_ptr<const captable::Library> library_;
 std::unique_ptr<const finitecap::Library> finite_library_;
 const ircx::LayerTable* layers_=nullptr;
 std::atomic<std::int64_t> finite_dbu_{0},multiple_finite_dbu_{0};
 mutable std::array<std::atomic<std::int64_t>,3> finite_queries_{},finite_query_dbu_{};
 mutable std::array<std::atomic<std::int64_t>,3> library_queries_{};
 mutable std::array<std::atomic<std::int64_t>,3> library_dbu_{};
 public:
 struct Piece {std::int64_t lo,hi;std::vector<const ircx::TopoEdge*> neighbors;std::string key;std::size_t nleft=0;const ircx::TopoEdge* finite=nullptr;std::string finite_key{};};
 explicit MultiNeighborCache(const ircx::TopoPool& pool,const ircx::LayerTable* layers=nullptr):layers_(layers){
  const char* mode=std::getenv("IRCX_MULTI_MODE");if(!mode || std::string(mode)=="off")return;
  active_=true;if(std::string(mode)!="prebuilt")throw std::runtime_error("IRCX_MULTI_MODE must be prebuilt or off");
  const char* rank=std::getenv("IRCX_MULTI_RANK");if(rank)rank_=std::stoi(rank);if(rank_<1 || rank_>3)throw std::runtime_error("invalid neighbor rank");
  auto add=[&](const auto& edge){if(edge.is_via())return;const auto&r=edge.get_shape();auto a=edge.is_horz()?ircx::geom::minY(r):ircx::geom::minX(r);auto b=edge.is_horz()?ircx::geom::maxY(r):ircx::geom::maxX(r);
   auto& index=index_[{edge.get_layer_id(),edge.is_horz()}];index.max_half_width=std::max(index.max_half_width,double(b-a)/2);index.ids.push_back(entries_.size());entry_ids_[&edge]=entries_.size();entries_.push_back({&edge,a,b});};
  for(const auto& e:pool.get_edge_pool())add(e);for(const auto&e:pool.get_special_edge_pool())add(e);
  for(auto&[key,index]:index_)std::sort(index.ids.begin(),index.ids.end(),[&](auto a,auto b){return entries_[a].edge->get_coord()<entries_[b].edge->get_coord();});
  if(!std::getenv("IRCX_PATTERN_GRID"))throw std::runtime_error("multi apply requires grid fallback");
  if(std::string(mode)=="prebuilt"){
   const char* path=std::getenv("IRCX_PATTERN_TABLE");
   if(!path || !*path)throw std::runtime_error("missing prebuilt capacitance table");
   library_=std::make_unique<const captable::Library>(path);
   if(const char* finite=std::getenv("IRCX_FINITE_TABLE");finite&&*finite){
    if(!layers_)throw std::runtime_error("finite parallel library requires layer mapping");
    finite_library_=std::make_unique<const finitecap::Library>(finite);
    if(library_->separatedCrossing()!=finite_library_->separatedCrossing())
      throw std::runtime_error("base and finite tables use different crossing-component formats");
   }
  }

 }
 ~MultiNeighborCache(){if(!active_)return;
  if(library_){
   std::ofstream report("prebuilt_stats.txt");
   const char* names[]={"supported","geometry_fallback","domain_fallback"};
   for(int i=0;i<3;++i)report<<names[i]<<"_queries "<<library_queries_[i]<<'\n'<<names[i]<<"_dbu "<<library_dbu_[i]<<'\n';
   if(!report)std::abort();
  }
  if(finite_library_){std::ofstream report("finite_stats.txt");
   report<<"selected_dbu "<<finite_dbu_<<"\nmultiple_candidates_dbu "<<multiple_finite_dbu_<<'\n';
   const char* names[]={"supported","geometry_fallback","domain_fallback"};
   for(int i=0;i<3;++i)report<<names[i]<<"_queries "<<finite_queries_[i]<<'\n'<<names[i]<<"_dbu "<<finite_query_dbu_[i]<<'\n';
   if(!report)std::abort();
  }
  std::ofstream out("multi_stats.txt");out<<"spans "<<spans_<<"\ntotal_dbu "<<total_dbu_<<"\nduplicate_dbu "<<duplicate_dbu_<<"\noverlap_spans "<<overlap_spans_<<"\noverlap_dbu "<<overlap_dbu_<<"\nfield_fallback_spans "<<field_fallback_spans_<<"\nfield_fallback_dbu "<<field_fallback_dbu_<<'\n';
 }
 void recordFieldFallback(std::int64_t length){++field_fallback_spans_;field_fallback_dbu_+=length;}
 bool active()const{return active_;}bool collecting()const{return false;}
 bool separatedCrossing()const{return library_&&library_->separatedCrossing();}
 // Cross-layer lateral coupling partners: same orientation, layer ordinal
 // distance in [min_span,max_span], perpendicular gap within max_gap.  The
 // coefficient is supplied by the caller (prebuilt FDM2D table); this only does
 // geometry, so it is inert unless the caller asks.
 struct CrossPartner {const ircx::TopoEdge* edge;std::int64_t lo,hi;double gap_um;std::string pair;int span;};
 std::vector<CrossPartner> crossLayerPartners(const ircx::TopoEdge& master,std::int64_t lo,std::int64_t hi,
                                              double micron_per_dbu,int min_span,int max_span,double max_gap)const{
  std::vector<CrossPartner> out;
  if(!layers_ || micron_per_dbu<=0.)return out;
  auto ordinal=[](const std::string& n){auto p=n.find_first_of("0123456789");return p==std::string::npos?0:std::atoi(n.c_str()+p);};
  const std::string mname=layers_->designName(master.get_layer_id());
  const int mo=ordinal(mname);if(mo==0)return out;
  const auto found=index_.find({master.get_layer_id(),master.is_horz()});if(found==index_.end())return out;
  const auto& r=master.get_shape();
  const auto mx0=master.is_horz()?ircx::geom::minY(r):ircx::geom::minX(r);
  const auto mx1=master.is_horz()?ircx::geom::maxY(r):ircx::geom::maxX(r);
  const double center=master.get_coord();
  for(auto& [key,index]:index_){
   if(key.second!=master.is_horz())continue;
   const std::string oname=layers_->designName(key.first);
   const int oo=ordinal(oname);if(oo==0)continue;
   const int d=oo>mo?oo-mo:mo-oo;
   if(d<min_span || d>max_span)continue;
   const double radius=max_gap/micron_per_dbu+index.max_half_width+(mx1-mx0)/2.;
   auto start=std::lower_bound(index.ids.begin(),index.ids.end(),center-radius,
      [&](auto id,double x){return entries_[id].edge->get_coord()<x;});
   for(auto it=start;it!=index.ids.end() && entries_[*it].edge->get_coord()<=center+radius;++it){
    const auto& e=entries_[*it];
    if(e.edge==&master)continue;
    if(e.edge->get_net_id()==master.get_net_id())continue;
    if(e.edge->get_lo()>=hi || e.edge->get_hi()<=lo)continue;
    const double gap=std::max({0.,(double(mx0)-double(e.x1))*micron_per_dbu,(double(e.x0)-double(mx1))*micron_per_dbu});
    if(gap>max_gap)continue;
    const std::int64_t a=std::max<std::int64_t>(lo,e.edge->get_lo()),b=std::min<std::int64_t>(hi,e.edge->get_hi());
    if(b<=a)continue;
    const std::string pair=oo>mo?mname+"-"+oname:oname+"-"+mname;
    out.push_back({e.edge,a,b,gap,pair,d});
   }
  }
  return out;
 }
 // Fraction of the shared run that the intervening layer BRIDGES: a wire there
 // shields this pair only if its own span covers the perpendicular corridor
 // between the two partners.  span is the distance from the master to that
 // intervening layer (1..d-1).
 double corridorCoverage(const ircx::TopoEdge& master,const ircx::TopoEdge& partner,
                         std::int64_t lo,std::int64_t hi,double micron_per_dbu,int span)const{
  if(!layers_ || micron_per_dbu<=0. || hi<=lo)return 0.;
  auto ordinal=[](const std::string& n){auto p=n.find_first_of("0123456789");return p==std::string::npos?0:std::atoi(n.c_str()+p);};
  const int mo=ordinal(layers_->designName(master.get_layer_id()));if(mo==0)return 0.;
  const int target=mo+span;if(target<1)return 0.;
  ircx::Size tid=ircx::kMaxSize;
  for(auto&kv:index_){
   const std::string nm=layers_->designName(kv.first.first);
   if(nm.empty())continue;
   if(ordinal(nm)==target){tid=kv.first.first;break;}
  }
  if(tid==ircx::kMaxSize)return 0.;
  const auto found=index_.find({tid,!(master.is_horz())});
  if(found==index_.end())return 0.;
  const auto lo_c=std::min(master.get_coord(),partner.get_coord());
  const auto hi_c=std::max(master.get_coord(),partner.get_coord());
  const auto& idx=found->second;
  auto start=std::lower_bound(idx.ids.begin(),idx.ids.end(),double(lo),
     [&](auto id,double x){return entries_[id].edge->get_coord()<x;});
  // A wire that only PARTIALLY spans the corridor still blocks part of the
  // field, so score it by the share of the corridor it covers rather than
  // demanding full containment.
  const double corridor=double(hi_c)-double(lo_c);
  if(corridor<=0.)return 0.;
  std::vector<std::tuple<std::int64_t,std::int64_t,double>> bands;
  for(auto it=start;it!=idx.ids.end() && entries_[*it].edge->get_coord()<=double(hi);++it){
   const auto& e=entries_[*it];
   const double ov=double(std::min(hi_c,e.edge->get_hi()))-double(std::max(lo_c,e.edge->get_lo()));
   if(ov<=0.)continue;
   const auto half=std::max<std::int64_t>(1,(e.x1-e.x0)/2);
   const auto c=e.edge->get_coord();
   bands.emplace_back(c-half,c+half,std::min(1.,ov/corridor));
  }
  if(bands.empty())return 0.;
  std::sort(bands.begin(),bands.end());
  double cov=0.;std::int64_t cs=std::get<0>(bands[0]),ce=std::get<1>(bands[0]);
  double cw=std::get<2>(bands[0]);
  for(std::size_t i=1;i<bands.size();++i){
   const auto s0=std::get<0>(bands[i]);
   if(s0>ce){cov+=double(ce-cs)*cw;cs=s0;ce=std::get<1>(bands[i]);cw=std::get<2>(bands[i]);}
   else{ce=std::max(ce,std::get<1>(bands[i]));cw=std::max(cw,std::get<2>(bands[i]));}
  }
  cov+=double(ce-cs)*cw;
  return std::min(1.,cov/double(hi-lo));
 }
 // Fraction of the master run covered by perpendicular wires on the layer
 // `span` ordinals away.  Perpendicular neighbours cover the run position equal
 // to their own coord, with a band as wide as the neighbour itself.
 double layerCoverage(const ircx::TopoEdge& master,std::int64_t lo,std::int64_t hi,
                      double micron_per_dbu,int span)const{
  if(!layers_ || micron_per_dbu<=0. || hi<=lo)return 0.;
  auto ordinal=[](const std::string& n){auto p=n.find_first_of("0123456789");return p==std::string::npos?0:std::atoi(n.c_str()+p);};
  const int mo=ordinal(layers_->designName(master.get_layer_id()));if(mo==0)return 0.;
  const int target=mo+span;if(target<1)return 0.;
  ircx::Size tid=ircx::kMaxSize;
  for(auto&kv:index_){
   const std::string nm=layers_->designName(kv.first.first);
   if(nm.empty())continue;
   if(ordinal(nm)==target){tid=kv.first.first;break;}
  }
  if(tid==ircx::kMaxSize)return 0.;
  const auto found=index_.find({tid,!(master.is_horz())});
  if(found==index_.end())return 0.;
  const auto my=master.get_coord();
  const auto& idx=found->second;
  auto start=std::lower_bound(idx.ids.begin(),idx.ids.end(),double(lo),
     [&](auto id,double x){return entries_[id].edge->get_coord()<x;});
  std::vector<std::pair<std::int64_t,std::int64_t>> bands;
  for(auto it=start;it!=idx.ids.end() && entries_[*it].edge->get_coord()<=double(hi);++it){
   const auto& e=entries_[*it];
   if(!(e.edge->get_lo()<=my && my<=e.edge->get_hi()))continue;
   const auto half=std::max<std::int64_t>(1,(e.x1-e.x0)/2);
   const auto c=e.edge->get_coord();
   bands.emplace_back(c-half,c+half);
  }
  if(bands.empty())return 0.;
  std::sort(bands.begin(),bands.end());
  std::int64_t cov=0,cs=bands[0].first,ce=bands[0].second;
  for(std::size_t i=1;i<bands.size();++i){
   if(bands[i].first>ce){cov+=ce-cs;cs=bands[i].first;ce=bands[i].second;}
   else ce=std::max(ce,bands[i].second);
  }
  cov+=ce-cs;
  return std::min(1.,double(cov)/double(hi-lo));
 }
 std::vector<double> caps(const std::string& key,std::int64_t length=0)const{static const std::vector<double> zero{0.},fallback{};if(key=="__ZERO")return zero;if(key=="__FALLBACK")return fallback;
  if(library_){
   auto result=library_->query(key);const auto status=static_cast<std::size_t>(result.status);
   library_queries_[status].fetch_add(1,std::memory_order_relaxed);
   library_dbu_[status].fetch_add(length,std::memory_order_relaxed);
   return std::move(result.caps);
  }
  throw std::runtime_error("capacitance table not initialized");}
 std::vector<double> caps(const Piece& part)const{
  auto result=caps(part.key,part.hi-part.lo);
  if(result.empty()||!part.finite)return result;
  auto correction=finite_library_->query(part.finite_key);
  const auto status=static_cast<std::size_t>(correction.status);
  finite_queries_[status].fetch_add(1,std::memory_order_relaxed);
  finite_query_dbu_[status].fetch_add(part.hi-part.lo,std::memory_order_relaxed);
  if(correction.status!=finitecap::Status::ok){result.push_back(0.);return result;}
  if(correction.caps.size()!=result.size()+1)throw std::runtime_error("finite correction count mismatch");
  for(std::size_t i=0;i<result.size();++i)result[i]*=correction.caps[i];
  result.push_back(correction.caps.back());return result;
 }
 std::vector<Piece> pieces(const ircx::TopoEdge& master,std::int64_t lo,std::int64_t hi,double micron_per_dbu,const std::string& layer,const std::string& below,const std::string& above){
  ++spans_;total_dbu_+=hi-lo;
  const auto&r=master.get_shape();const auto mx0=master.is_horz()?ircx::geom::minY(r):ircx::geom::minX(r),mx1=master.is_horz()?ircx::geom::maxY(r):ircx::geom::maxX(r);
  const auto& index=index_.at({master.get_layer_id(),master.is_horz()});const double range=8./micron_per_dbu;
  const double center=master.get_coord(),radius=range+index.max_half_width+(mx1-mx0)/2.;
  auto start=std::lower_bound(index.ids.begin(),index.ids.end(),center-radius,[&](auto id,double x){return entries_[id].edge->get_coord()<x;});
  std::vector<RankedItem> sides[2];
  std::vector<std::pair<std::int64_t,std::int64_t>> masks;
  const auto master_id=entry_ids_.at(&master);bool overlap=false;
  for(auto it=start;it!=index.ids.end() && entries_[*it].edge->get_coord()<=center+radius;++it){const auto&e=entries_[*it];if(e.edge==&master || e.edge->get_lo()>=hi || e.edge->get_hi()<=lo)continue;
   int side=e.x1<=mx0?0:(e.x0>=mx1?1:-1);if(side<0){
    if(e.edge->get_net_id()==master.get_net_id() && e.x0==mx0 && e.x1==mx1){if(*it<master_id)masks.emplace_back(std::max<std::int64_t>(lo,e.edge->get_lo()),std::min<std::int64_t>(hi,e.edge->get_hi()));}
    else overlap=true;
    continue;
   }
   double gap=side==0?mx0-e.x1:e.x0-mx1;if(gap>range)continue;
   sides[side].push_back({e.edge->get_lo(),e.edge->get_hi(),*it,e.edge->get_net_id(),e.x0,e.x1});
  }
  if(overlap){++overlap_spans_;overlap_dbu_+=hi-lo;}
  std::sort(sides[0].begin(),sides[0].end(),[](auto a,auto b){return a.x1!=b.x1?a.x1>b.x1:a.id<b.id;});
  std::sort(sides[1].begin(),sides[1].end(),[](auto a,auto b){return a.x0!=b.x0?a.x0<b.x0:a.id<b.id;});
  auto left=rankedRuns(lo,hi,sides[0],rank_),right=rankedRuns(lo,hi,sides[1],rank_);std::vector<Piece> out;std::size_t i=0,j=0;
  while(i<left.size() && j<right.size()){
   auto a=std::max(left[i].lo,right[j].lo),b=std::min(left[i].hi,right[j].hi);
   if(a<b){Piece piece{a,b,{},{}};std::ostringstream key;key<<layer<<' '<<below<<' '<<(above.empty()?"-":above)<<' '<<2*std::llround(1./micron_per_dbu)<<' '<<2*(mx1-mx0)<<' '<<left[i].ids.size()<<' '<<right[j].ids.size();
    for(const auto& ids:{left[i].ids,right[j].ids})for(auto id:ids){const auto&e=entries_[id];key<<' '<<2*e.x0-(std::int64_t(mx0)+mx1)<<' '<<2*e.x1-(std::int64_t(mx0)+mx1);piece.neighbors.push_back(e.edge);}
    piece.nleft=left[i].ids.size();piece.key=overlap?"__FALLBACK":key.str();out.push_back(std::move(piece));
   }
   auto end=std::min(left[i].hi,right[j].hi);if(left[i].hi==end)++i;if(right[j].hi==end)++j;
  }
  if(!masks.empty()){
   std::sort(masks.begin(),masks.end());std::vector<std::pair<std::int64_t,std::int64_t>> merged;
   for(auto m:masks){if(!merged.empty() && m.first<=merged.back().second)merged.back().second=std::max(merged.back().second,m.second);else merged.push_back(m);}
   for(auto m:merged)duplicate_dbu_+=m.second-m.first;
   std::vector<Piece> owned;
   for(const auto& part:out){auto cursor=part.lo;for(auto m:merged){auto a=std::max(cursor,m.first),b=std::min(part.hi,m.second);if(a>=b)continue;if(cursor<a){auto copy=part;copy.lo=cursor;copy.hi=a;owned.push_back(copy);}owned.push_back({a,b,{},"__ZERO"});cursor=b;}if(cursor<part.hi){auto copy=part;copy.lo=cursor;owned.push_back(copy);}}
   out=std::move(owned);
  }

  if(finite_library_){
   std::vector<FiniteItem> candidates;
   for(const auto& [name,height]:finite_library_->adjacent(layer,below,above)){
    ircx::Size layer_id;
    try{layer_id=layers_->processToDesignId(layers_->processId(name));}catch(const std::out_of_range&){continue;}
    auto found=index_.find({layer_id,master.is_horz()});if(found==index_.end())continue;
    const auto& index=found->second;const double radius=range+index.max_half_width+(mx1-mx0)/2.;
    auto start=std::lower_bound(index.ids.begin(),index.ids.end(),center-radius,[&](auto id,double x){return entries_[id].edge->get_coord()<x;});
    for(auto it=start;it!=index.ids.end()&&entries_[*it].edge->get_coord()<=center+radius;++it){
     const auto& e=entries_[*it];if(e.edge->get_lo()>=hi||e.edge->get_hi()<=lo)continue;
     const double gap=std::max({std::int64_t(0),std::int64_t(mx0)-e.x1,e.x0-std::int64_t(mx1)});if(gap>range)continue;
     candidates.push_back({e.edge->get_lo(),e.edge->get_hi(),*it,e.edge->get_net_id(),layer_id,e.x0,e.x1,gap,height});
    }
   }
   const auto runs=finiteRuns(lo,hi,candidates);std::vector<Piece> split;
   std::size_t i=0,j=0;
   while(i<out.size()&&j<runs.size()){
    const auto& r=runs[j];const auto a=std::max(out[i].lo,r.lo),b=std::min(out[i].hi,r.hi);
    if(a<b){auto part=out[i];part.lo=a;part.hi=b;
     if(r.id!=noFiniteNeighbor&&part.key!="__ZERO"&&part.key!="__FALLBACK"){
      const auto& e=entries_[r.id];part.finite=e.edge;
      const auto& name=layers_->processName(layers_->designToProcessId(e.edge->get_layer_id()));
      std::ostringstream key;key<<part.key<<" | "<<name<<' '<<2*std::llround(1./micron_per_dbu)<<' '<<2*e.x0-(std::int64_t(mx0)+mx1)<<' '<<2*e.x1-(std::int64_t(mx0)+mx1);
      part.finite_key=key.str();finite_dbu_+=b-a;if(r.count>1)multiple_finite_dbu_+=b-a;
     }
     split.push_back(std::move(part));
    }
    const auto end=std::min(out[i].hi,r.hi);if(out[i].hi==end)++i;if(r.hi==end)++j;
   }
   out=std::move(split);
  }
  return out;
 }
};
}
