/* Copyright © 2026 Apple Inc. */

#ifndef MLX_PRECOMPILED_GRAPH_H
#define MLX_PRECOMPILED_GRAPH_H

#include <stdbool.h>
#include <stddef.h>

#include "mlx/c/closure.h"
#include "mlx/c/stream.h"
#include "mlx/c/vector.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \defgroup precompiled_graph Precompiled execution graph operations
 */
/**@{*/

typedef struct mlx_precompiled_graph_ {
  void* ctx;
} mlx_precompiled_graph;

mlx_precompiled_graph mlx_precompiled_graph_new(void);
int mlx_precompiled_graph_free(mlx_precompiled_graph g);

int mlx_precompile_graph(
    mlx_precompiled_graph* res,
    const mlx_closure fun,
    const mlx_vector_array sample_inputs,
    const mlx_stream s,
    bool allow_fusion,
    bool reuse_outputs);

int mlx_precompiled_graph_run(
    mlx_vector_array* res,
    const mlx_precompiled_graph g,
    const mlx_vector_array inputs,
    bool async);

int mlx_precompiled_graph_run_lazy(
    mlx_vector_array* res,
    const mlx_precompiled_graph g,
    const mlx_vector_array inputs);

int mlx_precompiled_graph_stats(
    const mlx_precompiled_graph g,
    size_t* num_ops,
    size_t* arena_bytes,
    size_t* num_inputs,
    size_t* num_outputs);

/**@}*/

#ifdef __cplusplus
}
#endif

#endif
