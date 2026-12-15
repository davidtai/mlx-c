/* Copyright © 2026 Apple Inc. */

#ifndef MLX_PRECOMPILED_GRAPH_PRIVATE_H
#define MLX_PRECOMPILED_GRAPH_PRIVATE_H

#include <memory>
#include <stdexcept>
#include <utility>

#include "mlx/c/precompiled_graph.h"
#include "mlx/precompiled_graph.h"

inline mlx_precompiled_graph mlx_precompiled_graph_new_() {
  return mlx_precompiled_graph({nullptr});
}

inline mlx_precompiled_graph& mlx_precompiled_graph_set_(
    mlx_precompiled_graph& d,
    std::shared_ptr<mlx::core::PrecompiledGraph> s) {
  if (d.ctx) {
    *static_cast<std::shared_ptr<mlx::core::PrecompiledGraph>*>(d.ctx) =
        std::move(s);
  } else {
    d.ctx = new std::shared_ptr<mlx::core::PrecompiledGraph>(std::move(s));
  }
  return d;
}

inline std::shared_ptr<mlx::core::PrecompiledGraph>& mlx_precompiled_graph_get_(
    mlx_precompiled_graph d) {
  if (!d.ctx) {
    throw std::runtime_error("expected a non-empty mlx_precompiled_graph");
  }
  auto& ptr =
      *static_cast<std::shared_ptr<mlx::core::PrecompiledGraph>*>(d.ctx);
  if (!ptr) {
    throw std::runtime_error("expected a non-null mlx_precompiled_graph");
  }
  return ptr;
}

inline void mlx_precompiled_graph_free_(mlx_precompiled_graph d) {
  if (d.ctx) {
    delete static_cast<std::shared_ptr<mlx::core::PrecompiledGraph>*>(d.ctx);
  }
}

#endif
