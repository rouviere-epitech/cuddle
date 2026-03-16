/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_sort_copy
*/

#include <stdlib.h>
#include "dataframe.h"
#include "utils/utils.h"

static int df_copy_sorted_alloc(dataframe_t *new_df, dataframe_t *df)
{
    new_df->nb_rows = df->nb_rows;
    new_df->nb_columns = df->nb_columns;
    new_df->column_names = malloc(sizeof(char *) * df->nb_columns);
    new_df->column_types = malloc(sizeof(column_type_t)
        * df->nb_columns);
    new_df->data = malloc(sizeof(void **) * (df->nb_rows + 1));
    if (!new_df->column_names || !new_df->column_types || !new_df->data) {
        free(new_df->column_names);
        free(new_df->column_types);
        free(new_df->data);
        return ERROR;
    }
    new_df->data[df->nb_rows] = NULL;
    return SUCCESS;
}

dataframe_t *df_copy_sorted_internal(dataframe_t *df, sort_context_t *ctx)
{
    dataframe_t *new_df = NULL;

    if (!df || !ctx)
        return NULL;
    new_df = df_init_structure(df->separator);
    if (!new_df)
        return NULL;
    if (df_copy_sorted_alloc(new_df, df) == ERROR) {
        df_free(new_df);
        return NULL;
    }
    if (copy_columns_internal(new_df, df, ctx) == ERROR) {
        df_free(new_df);
        return NULL;
    }
    return new_df;
}
