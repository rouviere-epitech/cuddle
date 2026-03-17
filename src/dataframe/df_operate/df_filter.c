/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_filter
*/

#include "dataframe.h"
#include <stddef.h>
#include <utils/utils.h>
#include <string.h>
#include <stdlib.h>

static int get_col_index(dataframe_t *df, const char *column)
{
    if (df == NULL || column == NULL)
        return -1;
    for (int i = 0; i < df->nb_columns; i++) {
        if (strcmp(df->column_names[i], column) == 0)
            return i;
    }
    return -1;
}

static bool init_filter_columns(dataframe_t *new_df, dataframe_t *old_df)
{
    new_df->nb_columns = old_df->nb_columns;
    new_df->column_names = calloc(old_df->nb_columns, sizeof(char *));
    new_df->column_types = calloc(old_df->nb_columns, sizeof(column_type_t));
    new_df->data = calloc(old_df->nb_rows, sizeof(void **));
    if (!new_df->column_names || !new_df->column_types || !new_df->data)
        return false;
    for (int i = 0; i < old_df->nb_columns; i++) {
        new_df->column_names[i] = strdup(old_df->column_names[i]);
        if (!new_df->column_names[i])
            return false;
        new_df->column_types[i] = old_df->column_types[i];
    }
    return true;
}

static bool copy_filtered_row(dataframe_t *new_df, dataframe_t *old_df, int r)
{
    int new_row = new_df->nb_rows;
    int cols = old_df->nb_columns;

    new_df->data[new_row] = calloc(cols, sizeof(void *));
    if (!new_df->data[new_row])
        return false;
    for (int j = 0; j < cols; j++) {
        new_df->data[new_row][j] = copy_value(old_df->data[r][j],
            old_df->column_types[j]);
        if (!new_df->data[new_row][j])
            return false;
    }
    new_df->nb_rows++;
    return true;
}

dataframe_t *df_filter(dataframe_t *dataframe, const char *column,
    bool (*filter_func)(void *value))
{
    int col_idx = get_col_index(dataframe, column);
    dataframe_t *filtered = NULL;

    if (col_idx == -1 || !filter_func)
        return NULL;
    filtered = df_init_structure(dataframe->separator);
    if (!filtered || !init_filter_columns(filtered, dataframe)) {
        df_free(filtered);
        return NULL;
    }
    for (int i = 0; i < dataframe->nb_rows; i++) {
        if (!filter_func(dataframe->data[i][col_idx]))
            continue;
        if (!copy_filtered_row(filtered, dataframe, i)) {
            df_free(filtered);
            return NULL;
        }
    }
    return filtered;
}
