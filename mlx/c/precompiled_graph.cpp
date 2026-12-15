/* Copyright © 2026 Apple Inc. */

#include "mlx/c/precompiled_graph.h"
#include "mlx/c/error.h"
#include "mlx/c/private/mlx.h"
#include "mlx/precompiled_graph.h"

extern "C" mlx_precompiled_graph mlx_precompiled_graph_new(void) {
  try {
    return mlx_precompiled_graph_new_();
  } catch (std::exception& e) {
    mlx_error("%s", e.what());
  }
  return {nullptr};
}

extern "C" int mlx_precompiled_graph_free(mlx_precompiled_graph g) {
  try {
    mlx_precompiled_graph_free_(g);
    return 0;
  } catch (std::exception& e) {
    mlx_error("%s", e.what());
    return 1;
  }
}

extern "C" int mlx_precompile_graph(
    mlx_precompiled_graph* res,
    const mlx_closure fun,
    const mlx_vector_array sample_inputs,
    const mlx_stream s,
    bool allow_fusion,
    bool reuse_outputs) {
  try {
    if (!res) {
      throw std::invalid_argument(
          "mlx_precompile_graph: res pointer cannot be null");
    }
    mlx::core::PrecompiledGraphOptions opts;
    opts.allow_fusion = allow_fusion;
    opts.reuse_outputs = reuse_outputs;
    mlx::core::StreamOrDevice stream_or_dev = s.ctx
        ? mlx::core::StreamOrDevice(mlx_stream_get_(s))
        : mlx::core::StreamOrDevice{};
    mlx_precompiled_graph_set_(
        *res,
        mlx::core::precompile_graph(
            mlx_closure_get_(fun),
            mlx_vector_array_get_(sample_inputs),
            stream_or_dev,
            opts));
  } catch (std::exception& e) {
    mlx_error("%s", e.what());
    return 1;
  }
  return 0;
}

extern "C" int mlx_precompiled_graph_run(
    mlx_vector_array* res,
    const mlx_precompiled_graph g,
    const mlx_vector_array inputs,
    bool async) {
  try {
    if (!res) {
      throw std::invalid_argument(
          "mlx_precompiled_graph_run: res pointer cannot be null");
    }
    auto& graph = mlx_precompiled_graph_get_(g);
    mlx_vector_array_set_(
        *res, graph->run(mlx_vector_array_get_(inputs), async));
  } catch (std::exception& e) {
    mlx_error("%s", e.what());
    return 1;
  }
  return 0;
}

extern "C" int mlx_precompiled_graph_run_lazy(
    mlx_vector_array* res,
    const mlx_precompiled_graph g,
    const mlx_vector_array inputs) {
  try {
    if (!res) {
      throw std::invalid_argument(
          "mlx_precompiled_graph_run_lazy: res pointer cannot be null");
    }
    auto& graph = mlx_precompiled_graph_get_(g);
    mlx_vector_array_set_(*res, graph->run_lazy(mlx_vector_array_get_(inputs)));
  } catch (std::exception& e) {
    mlx_error("%s", e.what());
    return 1;
  }
  return 0;
}

extern "C" int mlx_precompiled_graph_stats(
    const mlx_precompiled_graph g,
    size_t* num_ops,
    size_t* arena_bytes,
    size_t* num_inputs,
    size_t* num_outputs) {
  try {
    auto& graph = mlx_precompiled_graph_get_(g);
    if (num_ops) {
      *num_ops = graph->num_ops();
    }
    if (arena_bytes) {
      *arena_bytes = graph->arena_bytes();
    }
    if (num_inputs) {
      *num_inputs = graph->num_inputs();
    }
    if (num_outputs) {
      *num_outputs = graph->num_outputs();
    }
  } catch (std::exception& e) {
    mlx_error("%s", e.what());
    return 1;
  }
  return 0;
}
