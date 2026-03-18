/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-bscuddle-5
** File description:
** df_tail
*/

#include <stdlib.h>
#include <string.h>
#include "dataframe.h"

static void *int_value(void *cpy)
{
    int *intt = malloc(sizeof(int));

    *intt = *(int *)cpy;
    return intt;
}

static void *uint_value(void *cpy)
{
    unsigned int *uintt = malloc(sizeof(unsigned int));

    *uintt = *(unsigned int *)cpy;
    return uintt;
}

static void *float_value(void *cpy)
{
    double *douuble = malloc(sizeof(double));

    *douuble = *(double *)cpy;
    return douuble;
}

static void *type_copy(void *cpy, column_type_t type)
{
    int *intt = 0;

    if (type == STRING)
        return strdup((char *)cpy);
    if (type == INT)
        return int_value(cpy);
    if (type == UINT)
        return uint_value(cpy);
    if (type == FLOAT)
        return float_value(cpy);
    if (type == BOOL) {
        intt = malloc(sizeof(int));
        *intt = *(int *)cpy;
        return intt;
    }
    return NULL;
}

static void
store_data(int rows_to_copy, dataframe_t *new_df, dataframe_t *dataframe)
{
    new_df->nb_rows = rows_to_copy;
    new_df->nb_columns = dataframe->nb_columns;
    if (dataframe->separator)
        new_df->separator = strdup(dataframe->separator);
    else
        new_df->separator = NULL;
    new_df->column_names = malloc(sizeof(char *) * dataframe->nb_columns);
    new_df->column_types =
        malloc(sizeof(column_type_t) * dataframe->nb_columns);
}

static void second_store_data(int rows_to_copy,
    dataframe_t *new_df,
    dataframe_t *dataframe,
    int start)
{
    for (int i = 0; i < rows_to_copy; i++) {
        new_df->data[i] = malloc(sizeof(void *) * dataframe->nb_columns);
        for (int j = 0; j < dataframe->nb_columns; j++)
            new_df->data[i][j] = type_copy(dataframe->data[start + i][j],
                dataframe->column_types[j]);
    }
}

dataframe_t *df_tail(dataframe_t *dataframe, int nb_rows)
{
    dataframe_t *new_df = malloc(sizeof(dataframe_t));
    int rows_to_copy = 0;
    int start = 0;

    if (!dataframe || nb_rows < 0 || !new_df)
        return NULL;
    if (nb_rows < dataframe->nb_rows)
        rows_to_copy = nb_rows;
    else
        rows_to_copy = dataframe->nb_rows;
    store_data(rows_to_copy, new_df, dataframe);
    for (int i = 0; i < dataframe->nb_columns; i++) {
        new_df->column_names[i] = strdup(dataframe->column_names[i]);
        new_df->column_types[i] = dataframe->column_types[i];
    }
    start = dataframe->nb_rows - rows_to_copy;
    new_df->data = malloc(sizeof(void **) * rows_to_copy);
    second_store_data(rows_to_copy, new_df, dataframe, start);
    return new_df;
}
