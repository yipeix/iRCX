// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file ProcessVariation.hh
 * @brief iRCX module implementation detail.
 */
#pragma once

#include <vector>

#include "MetalDensity.hh"
#include "RCXData.hh"
#include "Types.hh"

namespace ircx {
template <typename T>
class CornerNetPool;
class LayoutData;
class LayerTable;
class NetEnvironment;
class NetEtchProfile;
class TopoPool;

class ProcessVariation final {
 public:
  ProcessVariation() = default;
  ~ProcessVariation() = default;

  void set_layout_data(const LayoutData* v) { layout_data_ = v; }
  void set_net_environments(const std::vector<NetEnvironment>* v) { net_environments_ = v; }
  void set_corner_net_etch_pools(CornerNetPool<NetEtchProfile>* v) { corner_net_etch_pools_ = v; }
  void set_layer_table(const LayerTable* v) { layer_table_ = v; }
  void set_topo_pool(const TopoPool* v) { topo_pool_ = v; }
  void set_corner_data(const std::vector<RCXData::CornerData>* v) { corner_data_ = v; }

  Size get_corner_num() const { return corner_num_; }

  // other built data
  const MetalDensity* get_metal_density() const { return &metal_density_; }

  // entry points
  void reset();
  bool buildEtchProfiles();

  ProcessVariation(const ProcessVariation&) = delete;
  ProcessVariation(ProcessVariation&&) = delete;
  auto operator=(const ProcessVariation&) -> ProcessVariation& = delete;
  auto operator=(ProcessVariation&&) -> ProcessVariation& = delete;

 private:
  void initMetalDensity();
  void initEtchIntervals();

  // set from outside
  const LayoutData* layout_data_{nullptr};
  const std::vector<NetEnvironment>* net_environments_{nullptr};
  CornerNetPool<NetEtchProfile>* corner_net_etch_pools_{nullptr};
  const LayerTable* layer_table_{nullptr};
  const TopoPool* topo_pool_{nullptr};
  const std::vector<RCXData::CornerData>* corner_data_{nullptr};

  // built here
  MetalDensity metal_density_;

  Size corner_num_{0};

  Size net_num_{0};
};

}  // namespace ircx
