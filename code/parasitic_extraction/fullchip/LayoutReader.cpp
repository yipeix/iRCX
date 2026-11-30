// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
#include "LayoutReader.hpp"

#include <fstream>
#include <set>
#include <stdexcept>

#include "LayerTable.hh"
#include "LayoutData.hh"
#include "RCXData.hh"
#include "SpefContext.hh"
#include "StringUtils.hh"
#include "json/json.hpp"

namespace ircx {
namespace {
using Json = nlohmann::json;
GtlRectI rectangle(const Json& row, std::size_t offset = 0) {
  const Dbu x0 = row.at(offset), y0 = row.at(offset + 1), x1 = row.at(offset + 2),
            y1 = row.at(offset + 3);
  if (x1 < x0 || y1 < y0) throw std::runtime_error("inverted layout rectangle");
  return {x0, y0, x1, y1};
}
Net readNet(const Json& record, const std::set<Size>& layers) {
  Net net;
  net.name = string::escapeSpefName(record.value("name", ""));
  const auto layer_id = [&](const Json& value) {
    const Size id = value.get<Size>();
    if (!layers.contains(id)) throw std::runtime_error("unknown layout layer ID");
    return id;
  };
  for (const auto& row : record.value("segments", Json::array())) {
    if (row.size() != 9) throw std::runtime_error("layout segment requires nine fields");
    Segment item;
    item.layer_id = layer_id(row.at(0));
    item.p0 = {row.at(1).get<Dbu>(), row.at(2).get<Dbu>()};
    item.p1 = {row.at(3).get<Dbu>(), row.at(4).get<Dbu>()};
    if (item.p0.x() != item.p1.x() && item.p0.y() != item.p1.y())
      throw std::runtime_error("non-Manhattan wire is not supported");
    item.rect = rectangle(row, 5);
    net.segments.push_back(item);
  }
  for (const auto& row : record.value("patches", Json::array())) {
    if (row.size() != 5) throw std::runtime_error("layout patch requires five fields");
    net.patches.push_back({layer_id(row.at(0)), rectangle(row, 1)});
  }
  for (const auto& row : record.value("vias", Json::array())) {
    Via via;
    via.name = string::escapeSpefName(row.at("name").get<std::string>());
    via.point = {row.at("point").at(0).get<Dbu>(), row.at("point").at(1).get<Dbu>()};
    const auto get = [&](const char* key) {
      const auto& rect = row.at(key);
      if (rect.size() != 5) throw std::runtime_error("via layer rectangle requires five fields");
      return std::make_pair(layer_id(rect.at(0)), rectangle(rect, 1));
    };
    via.layer_rect_top = get("top");
    via.layer_rect_cut = get("cut");
    via.layer_rect_btm = get("bottom");
    net.vias.push_back(std::move(via));
  }
  for (const auto& row : record.value("pins", Json::array())) {
    Pin pin;
    pin.name = string::escapeSpefName(row.at("name").get<std::string>());
    pin.is_driver = row.at("driver");
    pin.is_input = row.at("input");
    pin.is_output = row.at("output");
    for (const auto& rect : row.at("rectangles")) {
      if (rect.size() != 5) throw std::runtime_error("pin rectangle requires five fields");
      pin.layer_id_rects.emplace_back(layer_id(rect.at(0)), rectangle(rect, 1));
    }
    net.pins.push_back(std::move(pin));
  }
  return net;
}
}  // namespace

void readLayout(const std::filesystem::path& path) {
  std::ifstream input(path);
  if (!input) throw std::runtime_error("cannot open layout: " + path.string());
  std::string line;
  if (!std::getline(input, line)) throw std::runtime_error("empty layout input");
  const Json header = Json::parse(line);
  if (header.at("type") != "header" || header.at("schema") != 1)
    throw std::runtime_error("unsupported layout schema");
  LayoutData layout;
  LayerTable table;
  SpefContext context;
  std::set<Size> layers;
  std::set<std::string> net_names;
  layout.design_name = header.at("design");
  layout.dbu_per_micron = header.at("dbu_per_micron");
  if (layout.design_name.empty() || layout.dbu_per_micron <= 0)
    throw std::runtime_error("invalid layout metadata");
  layout.die_shape = rectangle(header.at("die"));
  table.registerDesignLayer(0, "SUBSTRATE");
  for (const auto& row : header.at("layers")) {
    const Size id = row.at("id");
    if (id == 0 || !layers.insert(id).second)
      throw std::runtime_error("duplicate or zero layout layer ID");
    const std::string name = row.at("name");
    table.registerDesignLayer(id, name);
    if (row.at("kind") != "routing") continue;
    RoutingLayer layer;
    layer.set_layer_id(id);
    layer.set_layer_name(name);
    layer.set_layer_width(row.at("width"));
    layer.set_prefer_horz(row.at("horizontal"));
    const auto& tracks = row.at("tracks");
    if (tracks.size() != 6) throw std::runtime_error("routing tracks require six fields");
    RoutingLayer::TrackInfo info;
    info.x0 = tracks.at(0);
    info.dx = tracks.at(1);
    info.nx = tracks.at(2);
    info.y0 = tracks.at(3);
    info.dy = tracks.at(4);
    info.ny = tracks.at(5);
    layer.set_track_info(info);
    layout.routing_layers.emplace(id, std::move(layer));
  }
  for (const auto& port : header.at("ports")) {
    const std::string direction = port.at(1);
    if (direction.size() != 1 || std::string("IOB").find(direction[0]) == std::string::npos)
      throw std::runtime_error("invalid port direction");
    context.port_names.push_back(string::escapeSpefName(port.at(0)));
    context.port_io.push_back(direction[0]);
  }
  for (const auto& instance : header.at("instances")) {
    const auto name = string::escapeSpefName(instance.at(0));
    context.instance_names.push_back(name);
    context.instance_to_cell.emplace(name, string::escapeSpefName(instance.at(1)));
  }
  bool ended = false;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    if (ended) throw std::runtime_error("layout data after end record");
    const Json record = Json::parse(line);
    const std::string type = record.at("type");
    if (type == "end") {
      if (record.at("nets").get<Size>() != layout.net_vec.size())
        throw std::runtime_error("layout net count differs");
      ended = true;
    } else if (type == "net") {
      auto net = readNet(record, layers);
      if (net.name.empty() || !net_names.insert(net.name).second)
        throw std::runtime_error("empty or duplicate net name");
      net.net_id = layout.net_vec.size();
      context.net_names.push_back(net.name);
      layout.net_vec.push_back(std::move(net));
    } else if (type == "special") {
      auto net = readNet(record, layers);
      layout.special_net.segments.insert(layout.special_net.segments.end(), net.segments.begin(),
                                         net.segments.end());
    } else
      throw std::runtime_error("unknown layout record type");
  }
  if (!ended || layout.net_vec.empty()) throw std::runtime_error("truncated or empty layout input");
  RCX_DATA_INST.set_db_data(std::move(layout), table, std::move(context));
}
}  // namespace ircx
