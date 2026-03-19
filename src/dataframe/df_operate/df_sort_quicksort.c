/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_sort_quicksort
*/

#include <stdbool.h>
#include "dataframe.h"
#include "utils/utils.h"
#include <stdlib.h>

static bool should_move_left(sort_context_t *ctx, int pivot_idx, int curr_idx)
{
    void *pivot = NULL;
    void *current = NULL;

    if (!ctx || !ctx->dataframe || !ctx->sort_func)
        return false;
    pivot = ctx->dataframe->data[ctx->indices[pivot_idx]][ctx->col_index];
    current = ctx->dataframe->data[ctx->indices[curr_idx]][ctx->col_index];
    if (!pivot && !current)
        return false;
    if (!pivot)
        return true;
    if (!current)
        return false;
    return ctx->sort_func(pivot, current);
}

static int partition(int *indices, int low, int high, sort_context_t *ctx)
{
    int pivot = low + (high - low) / 2;
    int i = low - 1;
    int tmp = indices[pivot];
    int j;

    if (!ctx || !ctx->dataframe || !ctx->sort_func)
        return low;
    indices[pivot] = indices[high];
    indices[high] = tmp;
    for (j = low; j < high; j++) {
        if (should_move_left(ctx, high, j)) {
            i++;
            tmp = indices[i];
            indices[i] = indices[j];
            indices[j] = tmp;
        }
    }
    tmp = indices[i + 1];
    indices[i + 1] = indices[high];
    indices[high] = tmp;
    return i + 1;
}

void df_quicksort_internal(int low, int high, sort_context_t *context)
{
    int pi = 0;

    if (!context || !context->dataframe || !context->sort_func)
        return;
    if (low < high) {
        pi = partition(context->indices, low, high, context);
        df_quicksort_internal(low, pi - 1, context);
        df_quicksort_internal(pi + 1, high, context);
    }
}
