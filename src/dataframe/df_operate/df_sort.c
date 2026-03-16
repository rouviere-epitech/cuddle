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

static int init_sort_context(dataframe_t *df, const char *col,
    sort_context_t *ctx)
{
    int col_index = get_column_idx(df, col);
    int i;

    if (col_index == -1)
        return SUCCESS;
    ctx->indices = malloc(sizeof(int) * df->nb_rows);
    if (!ctx->indices)
        return SUCCESS;
    for (i = 0; i < df->nb_rows; i++)
        ctx->indices[i] = i;
    ctx->dataframe = df;
    ctx->col_index = col_index;
    return 1;
}

dataframe_t *df_sort(dataframe_t *df, const char *col,
    bool (*sort_func)(void *val1, void *val2))
{
    sort_context_t ctx;

    if (!df || !col || !sort_func)
        return NULL;
    if (!init_sort_context(df, col, &ctx))
        return NULL;
    ctx.sort_func = sort_func;
    df_quicksort_internal(0, df->nb_rows - 1, &ctx);
    df = df_copy_sorted_internal(df, &ctx);
    free(ctx.indices);
    return df;
}
