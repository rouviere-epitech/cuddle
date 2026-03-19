/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_sort
*/

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "dataframe.h"
#include "utils/utils.h"

static int get_column_idx(dataframe_t *df, const char *column)
{
    int index = 0;

    while (index < df->nb_columns && df->column_names[index] &&
        strcmp(df->column_names[index], column) != 0)
        index++;
    if (index >= df->nb_columns)
        return -1;
    return index;
}

static bool init_sort_context(dataframe_t *df, const char *col,
    sort_context_t *ctx)
{
    int col_index;
    int i;

    if (!df || !col || !ctx)
        return false;
    col_index = get_column_idx(df, col);
    if (col_index == -1)
        return false;
    ctx->indices = NULL;
    if (df->nb_rows > 0) {
        ctx->indices = malloc(sizeof(int) * df->nb_rows);
        if (!ctx->indices)
            return false;
        for (i = 0; i < df->nb_rows; i++)
            ctx->indices[i] = i;
    }
    ctx->dataframe = df;
    ctx->col_index = col_index;
    return true;
}

dataframe_t *df_sort(dataframe_t *df, const char *col,
    bool (*sort_func)(void *val1, void *val2))
{
    dataframe_t *sorted = NULL;
    sort_context_t ctx = {0};

    if (!df || !col || !sort_func)
        return NULL;
    if (!init_sort_context(df, col, &ctx))
        return NULL;
    ctx.sort_func = sort_func;
    if (df->nb_rows > 1)
        df_quicksort_internal(0, df->nb_rows - 1, &ctx);
    sorted = df_copy_sorted_internal(df, &ctx);
    free(ctx.indices);
    return sorted;
}
