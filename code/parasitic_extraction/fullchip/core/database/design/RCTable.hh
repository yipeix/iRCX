// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu
/**
 * @file RCTable.hh
 * @brief Resistance and capacitance result storage.
 */
#pragma once

#include <span>
#include <unordered_map>
#include <vector>

#include "CornerNetPool.hh"
#include "HashUtils.hh"
#include "TopoPool.hh"
#include "Types.hh"
#include "ReciprocalCap.hh"

namespace ircx {

using CouplingKey = hash::UndirectedPairKey<Size>;
using CouplingKeyHash = hash::PairKeyHasher<CouplingKey>;

struct CcapEntry
{
  Size edge_a_global_idx;
  Size edge_b_global_idx;
  Size corner_idx;
  F32 value;
  F64 lo;
  F64 hi;
};

struct CrossCcapEntry {
  Size edge_a, edge_b, corner;
  F64 value;
};

class RCTable
{
 public:
  RCTable() = default;
  ~RCTable() = default;

  void clear()
  {
    corner_num_ = 0;
    net_num_ = 0;
    corner_net_res_pools_.clear();
    corner_net_gcap_pools_.clear();
    net_ccap_entries_.clear();
    net_cross_ccap_entries_.clear();
    merged_ccap_.clear();
  }

  /// Pre-allocate all storage. Must be called before any parallel calc.
  void init(Size corner_num,
            Size net_num,
            const TopoPool& topo)
  {
    clear();
    corner_num_ = corner_num;
    net_num_ = net_num;

    corner_net_res_pools_.init(corner_num_, net_num_);
    corner_net_gcap_pools_.init(corner_num_, net_num_);

    for (Size corner_idx = 0; corner_idx < corner_num; ++corner_idx) {
      for (Size net_idx = 0; net_idx < net_num; ++net_idx) {
        const Size edge_count = topo.get_net_edges(net_idx).size();
        const CornerNetId id{corner_idx, net_idx};
        corner_net_res_pools_.at(id).assign(edge_count, 0.0);
        corner_net_gcap_pools_.at(id).assign(edge_count, 0.0);
      }
    }

    net_ccap_entries_.resize(net_num);
    net_cross_ccap_entries_.resize(net_num);
  }

  // Resistance: writable span per (corner, net)
  std::span<F64> get_corner_net_res_pool(CornerNetId id) { return corner_net_res_pools_.at(id); }
  std::span<const F64> get_corner_net_res_pool(CornerNetId id) const
  {
    return corner_net_res_pools_.at(id);
  }

  // Ground cap: writable span per (corner, net)
  std::span<F64> get_corner_net_gcap_pool(CornerNetId id) { return corner_net_gcap_pools_.at(id); }
  std::span<const F64> get_corner_net_gcap_pool(CornerNetId id) const
  {
    return corner_net_gcap_pools_.at(id);
  }

  // Coupling cap: per-net accumulation (parallel-safe across nets)
  void appendNetCcapEntry(Size net_idx,
                             Size edge_a_global_idx,
                             Size edge_b_global_idx,
                             Size corner_idx,
                             F32 value,
                             F64 lo = 0,
                             F64 hi = 0)
  {
    net_ccap_entries_[net_idx].push_back({edge_a_global_idx, edge_b_global_idx, corner_idx, value, lo, hi});
  }

  /// Merge per-net ccap entries into the final map.
  /// Call AFTER the parallel loop completes.
  void mergeNetCcapEntries()
  {
    mergeCrossCcapEntries();
    if (detail::reciprocalAssembly()) {
      std::unordered_map<CouplingKey,std::vector<detail::ReciprocalCap>,CouplingKeyHash> directed;
      for (auto& entries:net_ccap_entries_) {
        for (const auto& entry:entries) {
          auto& corners=directed[CouplingKey(entry.edge_a_global_idx,entry.edge_b_global_idx)];
          corners.resize(corner_num_);
          corners.at(entry.corner_idx).add(entry.edge_a_global_idx<entry.edge_b_global_idx,entry.lo,entry.hi,entry.value);
        }
        entries.clear();
      }
      for (const auto& [key,corners]:directed) {
        auto& values=merged_ccap_[key];values.resize(corner_num_,0.0f);
        for (Size i=0;i<corner_num_;++i) values[i]+=static_cast<F32>(corners[i].value());
      }
      return;
    }
    for (auto& net_entries : net_ccap_entries_) {
      for (auto& [edge_a_global_idx, edge_b_global_idx, corner_idx, cap_value, lo, hi] : net_entries) {
        CouplingKey key(edge_a_global_idx, edge_b_global_idx);
        auto it = merged_ccap_.find(key);
        if (it == merged_ccap_.end()) {
          auto& vec = merged_ccap_[key];
          vec.resize(corner_num_, 0.0f);
          vec[corner_idx] += cap_value;
        } else {
          it->second[corner_idx] += cap_value;
        }
      }
      net_entries.clear();
    }
  }

  // Accessors
  // Perpendicular directions have different coordinate axes. Sum each
  // direction's fragments before averaging the observed pair totals.
  void appendCrossCcapEntry(Size net_idx, Size edge_a, Size edge_b, Size corner, F64 value)
  {
    auto& entries = net_cross_ccap_entries_[net_idx];
    if (!entries.empty()) {
      auto& last = entries.back();
      if (last.edge_a == edge_a && last.edge_b == edge_b && last.corner == corner) {
        last.value += value;
        return;
      }
    }
    entries.push_back({edge_a, edge_b, corner, value});
  }

  // Import an already reconciled geometry-pair contribution without averaging again.
  void addMergedCcap(Size edge_a, Size edge_b, Size corner, F32 value)
  {
    auto& values=merged_ccap_[CouplingKey(edge_a,edge_b)];
    values.resize(corner_num_,0.0f);
    values.at(corner)+=value;
  }

  Size get_corner_num() const { return corner_num_; }
  Size get_net_num() const { return net_num_; }
  const auto& get_merged_ccap() const { return merged_ccap_; }

 private:
  void mergeCrossCcapEntries()
  {
    struct Directed { F64 sum[2]{}; unsigned mask{0}; };
    std::unordered_map<CouplingKey, std::vector<Directed>, CouplingKeyHash> pairs;
    for (auto& entries : net_cross_ccap_entries_) {
      for (const auto& e : entries) {
        auto& corners = pairs[CouplingKey(e.edge_a,e.edge_b)];
        corners.resize(corner_num_);
        auto& value = corners.at(e.corner);
        const unsigned direction = e.edge_a < e.edge_b ? 0 : 1;
        value.sum[direction] += e.value;
        value.mask |= 1u << direction;
      }
      entries.clear();
    }
    for (const auto& [key,corners] : pairs) {
      auto& values = merged_ccap_[key]; values.resize(corner_num_,0.f);
      for (Size i=0; i<corner_num_; ++i) {
        const auto& c = corners[i];
        values[i] += static_cast<F32>((c.sum[0]+c.sum[1]) / (c.mask==3 ? 2. : 1.));
      }
    }
  }

  Size corner_num_{0};
  Size net_num_{0};

  CornerNetPool<std::vector<F64>> corner_net_res_pools_;
  CornerNetPool<std::vector<F64>> corner_net_gcap_pools_;

  // parallel accumulation: indexed by net_idx
  std::vector<std::vector<CcapEntry>> net_ccap_entries_;
  std::vector<std::vector<CrossCcapEntry>> net_cross_ccap_entries_;

  // merged result
  std::unordered_map<CouplingKey, std::vector<F32>, CouplingKeyHash> merged_ccap_;
};

}  // namespace ircx
