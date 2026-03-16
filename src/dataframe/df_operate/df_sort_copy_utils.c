/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_sort_copy_utils
*/

#include <stdlib.h>
#include <string.h>
#include "dataframe.h"
#include "utils/utils.h"

static size_t get_type_size(column_type_t type)
{
    switch (type) {
        case INT:
            return sizeof(int);
        case UINT:
            return sizeof(unsigned int);
        case FLOAT:
            return sizeof(double);
        case BOOL:
            return sizeof(int);
        default:
            return 0;
    }
}

static void *copy_value(void *src, column_type_t type)
{
    void *dest = NULL;
    size_t size;

    if (!src && type == STRING)
        return NULL;
    if (type == STRING)
        return strdup((char *)src);
    size = get_type_size(type);
    if (size == 0 || !src)
        return NULL;
    dest = malloc(size);
    if (dest)
        memcpy(dest, src, size);
    return dest;
}

static void free_rw_elems(dataframe_t *new_df, int row, int col_count)
{
    int k;

    for (k = 0; k < col_count; k++)
        if (new_df->data[row][k])
            free(new_df->data[row][k]);
}

static int copy_rw_cols(dataframe_t *new_df, dataframe_t *df,
    sort_context_t *ctx, int row)
{
    int col;
    void *src_val = NULL;

    for (col = 0; col < df->nb_columns; col++) {
        src_val = df->data[ctx->indices[row]][col];
        new_df->data[row][col] = copy_value(src_val, df->column_types[col]);
        if (!new_df->data[row][col] && src_val != NULL) {
            free_rw_elems(new_df, row, col);
            return ERROR;
        }
    }
    return SUCCESS;
}

int copy_columns_internal(dataframe_t *new_df, dataframe_t *df,
    sort_context_t *ctx)
{
    int i;

    for (i = 0; i < df->nb_rows; i++) {
        new_df->data[i] = malloc(sizeof(void *) * df->nb_columns);
        if (!new_df->data[i])
            return ERROR;
        if (copy_rw_cols(new_df, df, ctx, i) == ERROR)
            return ERROR;
    }
    for (i = 0; i < df->nb_columns; i++)
        new_df->column_names[i] = strdup(df->column_names[i]);
    for (i = 0; i < df->nb_columns; i++)
        new_df->column_types[i] = df->column_types[i];
    return SUCCESS;
}
