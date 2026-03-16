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

static int partition(int *indices, int low, int high, sort_context_t *context)
{
    int pivot_index = low + (high - low) / 2;
    int i = low - 1;
    int temp = indices[pivot_index];

    indices[pivot_index] = indices[high];
    indices[high] = temp;
    for (int j = low; j < high; j++) {
        if (context->sort_func(
                context->dataframe->data[indices[j]][context->col_index],
                context->dataframe->data[indices[high]][context->col_index])) {
            i++;
            temp = indices[i];
            indices[i] = indices[j];
            indices[j] = temp;
        }
    }
    temp = indices[i + 1];
    indices[i + 1] = indices[high];
    indices[high] = temp;
    return i + 1;
}

static void df_quicksort(int low, int high, sort_context_t *context)
{
    int pi = 0;

    if (low < high) {
        pi = partition(context->indices, low, high, context);
        df_quicksort(low, pi - 1, context);
        df_quicksort(pi + 1, high, context);
    }
}

static void *copy_value(void *src, column_type_t type)
{
    void *dest = NULL;

    if (type == STRING) {
        dest = strdup((char *)src);
        return dest;
    }
    if (type == INT)
        dest = malloc(sizeof(int));
    if (type == UINT)
        dest = malloc(sizeof(unsigned int));
    if (type == FLOAT)
        dest = malloc(sizeof(float));
    if (type == BOOL)
        dest = malloc(sizeof(bool));
    if (dest)
        memcpy(dest, src, type == INT ? sizeof(int) :
            type == UINT ? sizeof(unsigned int) :
            type == FLOAT ? sizeof(float) : sizeof(bool));
    return dest;
}

static int copy_columns(dataframe_t *new_df, dataframe_t *dataframe,
    sort_context_t *context)
{
    for (int i = 0; i < dataframe->nb_rows; i++) {
        new_df->data[i] = malloc(sizeof(void *) * dataframe->nb_columns);
        if (!new_df->data[i])
            return 0;
        for (int col = 0; col < dataframe->nb_columns; col++) {
            new_df->data[i][col] = copy_value(
                dataframe->data[context->indices[i]][col],
                dataframe->column_types[col]);
            if (!new_df->data[i][col])
                return 0;
        }
    }
    for (int col = 0; col < dataframe->nb_columns; col++)
        new_df->column_names[col] = strdup(dataframe->column_names[col]);
    for (int col = 0; col < dataframe->nb_columns; col++)
        new_df->column_types[col] = dataframe->column_types[col];
    return 1;
}

static dataframe_t *df_copy_sorted(dataframe_t *dataframe,
    sort_context_t *context)
{
    dataframe_t *new_df = NULL;

    if (!dataframe || !context)
        return NULL;
    new_df = df_init_structure(dataframe->separator);
    if (!new_df)
        return NULL;
    new_df->nb_rows = dataframe->nb_rows;
    new_df->nb_columns = dataframe->nb_columns;
    new_df->column_names = malloc(sizeof(char *) * dataframe->nb_columns);
    new_df->column_types = malloc(sizeof(column_type_t) *
        dataframe->nb_columns);
    new_df->data = malloc(sizeof(void **) * (dataframe->nb_rows + 1));
    if (!new_df->column_names || !new_df->column_types || !new_df->data) {
        df_free(new_df);
        return NULL;
    }
    new_df->data[dataframe->nb_rows] = NULL;
    if (!copy_columns(new_df, dataframe, context)) {
        df_free(new_df);
        return NULL;
    }
    return new_df;
}

dataframe_t *df_sort(dataframe_t *dataframe,
    const char *column,
    bool (*sort_func)(void *value1, void *value2))
{
    int *indices = NULL;
    int index = 0;
    sort_context_t context;

    if (!dataframe || !column || !sort_func)
        return NULL;
    indices = malloc(sizeof(int) * dataframe->nb_rows);
    if (!indices)
        return NULL;
    for (int i = 0; i < dataframe->nb_rows; i++)
        indices[i] = i;
    while (index < dataframe->nb_columns && dataframe->column_names[index] &&
        strcmp(dataframe->column_names[index], column) != 0)
        index++;
    if (index >= dataframe->nb_columns) {
        free(indices);
        return NULL;
    }
    context.indices = indices;
    context.dataframe = dataframe;
    context.col_index = index;
    context.sort_func = sort_func;
    df_quicksort(0, dataframe->nb_rows - 1, &context);
    dataframe = df_copy_sorted(dataframe, &context);
    free(indices);
    return dataframe;
}
