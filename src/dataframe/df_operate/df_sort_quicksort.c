/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_sort_quicksort
*/

#include <stdbool.h>
#include "dataframe.h"
#include "utils/utils.h"

static int partition(int *indices, int low, int high, sort_context_t *ctx)
{
    int pivot = low + (high - low) / 2;
    int i = low - 1;
    int tmp = indices[pivot];
    int j;

    indices[pivot] = indices[high];
    indices[high] = tmp;
    for (j = low; j < high; j++) {
        if (ctx->sort_func(ctx->dataframe->data[indices[j]][ctx->col_index],
                ctx->dataframe->data[indices[high]][ctx->col_index])) {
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

    if (low < high) {
        pi = partition(context->indices, low, high, context);
        df_quicksort_internal(low, pi - 1, context);
        df_quicksort_internal(pi + 1, high, context);
    }
}
