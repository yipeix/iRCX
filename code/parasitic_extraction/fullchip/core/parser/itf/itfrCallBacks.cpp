// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Yipei Xu

/**
 * @file itfrCallBacks.cpp
 * @brief Legacy ITF parser data structure implementation detail.
 */
#include "itfrCallBacks.hpp"

#include <memory>

namespace itf {
namespace {

std::unique_ptr<itfrCallBacks> itfCallbacksOwner;

}  // namespace

itfrCallBacks* itfCallbacks = nullptr;

void itfrCallBacks::reset() {
  itfCallbacksOwner = std::make_unique<itfrCallBacks>();
  itfCallbacks = itfCallbacksOwner.get();
}

void itfrCallBacks::clear() {
  itfCallbacksOwner.reset();
  itfCallbacks = nullptr;
}

}  // namespace itf
