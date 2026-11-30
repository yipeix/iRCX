// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
/**
 * @file Environment.hh
 * @brief iRCX module implementation detail.
 */
#pragma once

#include <map>
#include <vector>

#include "Types.hh"
#include "NetEnvironment.hh"
#include "Pixel.hh"
#include "Track.hh"
#include "CrossingFringe.hh"

namespace ircx {

class LayoutData;
class TopoPool;

class Environment final
{
 public:
  Environment() = default;
  ~Environment() = default;

  void set_layout_data(const LayoutData* v) { layout_data_ = v; }
  void set_topo_pool(const TopoPool* v) { topo_pool_ = v; }
  void set_crossing_layer_geometry(std::map<Size,detail::CrossingLayerGeometry> layers) {
    crossing_layer_geometry_ = std::move(layers);
  }

  void reset();
  bool buildNetEnvironments(std::vector<NetEnvironment>& net_environments);

  Environment(const Environment&) = delete;
  Environment(Environment&&) = delete;
  auto operator=(const Environment&) -> Environment& = delete;
  auto operator=(Environment&&) -> Environment& = delete;

 private:
  bool buildTracks();
  bool buildPixels();
  void buildSearchTrackNumMap();

  const LayoutData* layout_data_{nullptr};
  const TopoPool* topo_pool_{nullptr};
  std::map<Size,detail::CrossingLayerGeometry> crossing_layer_geometry_;

  F32 bucket_size_um_{kDefaultBucketUm};
  F32 window_size_um_{kDefaultWindowUm};

  Size cross_layer_{3};

  std::map<Size, Pixel> layer_to_pixel_prefer_dir_;
  std::map<Size, Pixel> layer_to_pixel_nonprefer_dir_;
  std::map<Size, Track> layer_to_track_prefer_dir_;
  std::map<Size, Track> layer_to_track_nonprefer_dir_;
  std::map<Size, Dbu> layer_to_search_track_num_;

};

} // namespace ircx
