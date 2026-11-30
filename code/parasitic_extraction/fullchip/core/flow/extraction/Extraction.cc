// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
/**
 * @file Extraction.cc
 * @brief iRCX extraction flow implementation.
 */
#include "Extraction.hh"

#include "CapacitanceCalc.hh"
#include "PadCompletion.hh"
#include "PatchCoverage.hh"
#include <memory>
#include <cstdlib>
#include "Environment.hh"
#include "ProcessCorner.hpp"
#include "ProcessVariation.hh"
#include "RCXData.hh"
#include "ResistanceCalc.hh"
#include "StageLog.hh"
#include "TopologyBuilder.hh"
#include "log/Log.hh"

namespace ircx {

namespace {
void configureCrossingProcess(Environment& environment,const RCXData& data) {
  if(!detail::processCrossExtensionRequested())return;
  const auto& corners=data.get_corner_data();
  if(corners.empty())throw std::invalid_argument("process_edge requires a loaded process corner");
  std::map<Size,detail::CrossingLayerGeometry> common;
  bool first=true;
  for(const auto& corner:corners) {
    if(!corner.process_corner)throw std::invalid_argument("process_edge requires a loaded process corner");
    std::map<Size,detail::CrossingLayerGeometry> current;
    const auto& mapping=data.get_layer_table();
    for(const auto& [id,routing]:data.get_layout().routing_layers) {
      const auto& name=mapping.processName(mapping.designToProcessId(id));
      const auto* layer=corner.process_corner->get_layers().findConductorLayer(std::string_view(name));
      if(!layer)throw std::invalid_argument("process_edge missing mapped conductor "+name);
      const detail::CrossingLayerGeometry geometry{
          layer->get_wmin(),layer->get_height(),layer->get_height()+layer->get_layer_thickness()};
      detail::validateCrossingLayer(geometry);
      current.emplace(id,geometry);
    }
    if(first){common=std::move(current);first=false;}
    else if(common!=current)
      throw std::invalid_argument("process_edge shared environment requires identical layer geometry across corners");
  }
  environment.set_crossing_layer_geometry(std::move(common));
}
} // namespace

auto Extraction::run() -> bool
{
  return buildTopology() && runFromTopology();
}

auto Extraction::runFromTopology() -> bool
{
  return buildEnvironment()
      && buildProcessVariation()
      && calculateParasitics();
}

auto Extraction::buildTopology() -> bool
{
  return runStage("build topology", []() -> bool {
    RCXData& data = RCX_DATA_INST;
    TopoPool& topo_pool = data.get_topo_pool();
    const LayoutData& layout = data.get_layout();
    if (layout.get_regular_net_count() == 0) {
      LOG_ERROR << "build topology failed: layout data is empty, call adaptDB first.";
      return false;
    }

    topo_pool.clear();
    TopologyBuilder tb(topo_pool);
    tb.buildAll(layout);
    tb.buildSpecial(layout);

    return true;
  }, {.profile = true});
}

auto Extraction::buildEnvironment() -> bool
{
  return runStage("build environment", []() -> bool {
    RCXData& data = RCX_DATA_INST;
    if (data.get_topo_pool().get_edge_pool().empty()) {
      LOG_ERROR << "build environment failed: topology is empty, call buildTopology first.";
      return false;
    }

    Environment env;
    env.set_layout_data(&data.get_layout());
    env.set_topo_pool(&data.get_topo_pool());
    configureCrossingProcess(env,data);

    if (!env.buildNetEnvironments(data.get_net_env_pools())) {
      return false;
    }

    return true;
  }, {.profile = true});
}

auto Extraction::buildProcessVariation() -> bool
{
  return runStage("build process variation", []() -> bool {
    RCXData& data = RCX_DATA_INST;
    const auto& corner_data = data.get_corner_data();
    if (corner_data.empty()) {
      LOG_ERROR << "build process variation failed: process corners not loaded.";
      return false;
    }
    if (data.get_net_env_pools().empty()) {
      LOG_ERROR << "build process variation failed: environment is empty, "
                   "call buildEnvironment first.";
      return false;
    }

    ProcessVariation pv;
    pv.set_layout_data(&data.get_layout());
    pv.set_net_environments(&data.get_net_env_pools());
    pv.set_corner_net_etch_pools(&data.get_corner_net_etch_pools());
    pv.set_topo_pool(&data.get_topo_pool());
    pv.set_layer_table(&data.get_layer_table());
    pv.set_corner_data(&corner_data);

    if (!pv.buildEtchProfiles()) {
      return false;
    }

    return true;
  }, {.profile = true});
}

auto Extraction::calculateParasitics() -> bool
{
  return runStage("calculate parasitics", []() -> bool {
    RCXData& data = RCX_DATA_INST;
    const auto& corner_data = data.get_corner_data();
    if (corner_data.empty()) {
      LOG_ERROR << "calculate parasitics failed: process corners not loaded.";
      return false;
    }
    if (data.get_corner_net_etch_pools().empty()) {
      LOG_ERROR << "calculate parasitics failed: process variation data is empty.";
      return false;
    }
    for (const auto& corner : corner_data) {
      if (!corner.process_corner) {
        LOG_ERROR << "calculate parasitics failed: null process corner "
                  << corner.name << ".";
        return false;
      }
    }

    RCTable& rc_table = data.get_rc_table();
    rc_table.init(
        corner_data.size(),
        data.get_layout().get_regular_net_count(),
        data.get_topo_pool());

    ResistanceCalc res_calc;
    res_calc.set_layout_data(&data.get_layout());
    res_calc.set_topo_pool(&data.get_topo_pool());
    res_calc.set_layer_table(&data.get_layer_table());
    res_calc.set_corner_net_etch_pools(&data.get_corner_net_etch_pools());
    res_calc.set_rc_table(&rc_table);
    res_calc.set_corner_data(&corner_data);
    if (!res_calc.calc()) {
      return false;
    }

    std::unique_ptr<TopoPool> cap_topology;
    std::unique_ptr<RCTable> cap_results;
    std::vector<Size> cap_owners;
    std::vector<NetEnvironment> cap_environments;
    CornerNetPool<NetEtchProfile> cap_etch;
    const char* pad_mode=std::getenv("IRCX_PAD_COMPLETION");
    if(pad_mode && std::string(pad_mode)=="1"){
      const char* multi_mode=std::getenv("IRCX_MULTI_MODE");
      if(!multi_mode || (std::string(multi_mode)!="prebuilt"))throw std::runtime_error("pad completion requires prebuilt pattern extraction");
      cap_topology=std::make_unique<TopoPool>(data.get_topo_pool());
      const char* guard=std::getenv("IRCX_PAD_AVOID_CROSS");
      const auto stats=study::completePads(data.get_layout(),*cap_topology,guard && std::string(guard)=="1");
      std::ofstream out("pad_stats.txt");out<<"extended_edges "<<stats.edges<<"\nadded_dbu "<<stats.added_dbu<<"\nadded_area_dbu2 "<<stats.added_area_dbu2<<"\nsame_net_cross_area_dbu2 "<<stats.same_net_cross_area_dbu2<<'\n';
    }
    const char* patch_mode=std::getenv("IRCX_PATCH_COVERAGE");
    if(patch_mode && std::string(patch_mode)=="1") {
      auto patches=study::patchTopology(data.get_layout(),cap_topology?*cap_topology:data.get_topo_pool());
      std::ofstream out("patch_stats.txt");
      out<<"patches "<<patches.patches<<"\nchanged_net_layers "<<patches.changed_layers
         <<"\nadded_area_dbu2 "<<patches.added_area_dbu2
         <<"\ncap_edges "<<patches.topology.get_edge_pool().size()<<'\n';
      cap_topology=std::make_unique<TopoPool>(std::move(patches.topology));
      cap_owners=std::move(patches.owners);
      cap_results=std::make_unique<RCTable>();
      cap_results->init(corner_data.size(),data.get_layout().get_regular_net_count(),*cap_topology);
    }
    if(cap_topology) {
      Environment env;env.set_layout_data(&data.get_layout());env.set_topo_pool(cap_topology.get());
      configureCrossingProcess(env,data);
      if(!env.buildNetEnvironments(cap_environments))return false;
      ProcessVariation pv;pv.set_layout_data(&data.get_layout());pv.set_net_environments(&cap_environments);
      pv.set_corner_net_etch_pools(&cap_etch);pv.set_topo_pool(cap_topology.get());pv.set_layer_table(&data.get_layer_table());pv.set_corner_data(&corner_data);
      if(!pv.buildEtchProfiles())return false;
    }
    CapacitanceCalc cap_calc;
    cap_calc.set_layout_data(&data.get_layout());
    cap_calc.set_net_environments(cap_topology?&cap_environments:&data.get_net_env_pools());
    cap_calc.set_corner_net_etch_pools(cap_topology?&cap_etch:&data.get_corner_net_etch_pools());
    cap_calc.set_topo_pool(cap_topology?cap_topology.get():&data.get_topo_pool());
    cap_calc.set_layer_table(&data.get_layer_table());
    cap_calc.set_rc_table(cap_results?cap_results.get():&rc_table);
    cap_calc.set_corner_data(&corner_data);
    if (!cap_calc.calc()) {
      return false;
    }
    if(cap_results)
      study::transferPatchCapacitance(*cap_results,*cap_topology,cap_owners,data.get_topo_pool(),rc_table);

    return true;
  }, {.profile = true});
}

}  // namespace ircx
