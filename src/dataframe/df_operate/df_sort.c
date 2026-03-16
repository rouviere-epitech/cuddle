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
                context->dataframe->data[context->col_index][indices[j]],
                context->dataframe->data[context->col_index][indices[high]])) {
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

static dataframe_t *df_copy_sorted(dataframe_t *dataframe,
    sort_context_t *context)
{
    dataframe_t *new_data = NULL;

    if (!dataframe || !context)
        return NULL;
    new_data = df_init_structure(dataframe->separator);
    new_data->nb_rows = dataframe->nb_rows;
    new_data->nb_columns = dataframe->nb_columns;
    for (int col = 0; dataframe->data[col]; col++) {
        new_data->column_names = strdup(dataframe->column_names);
        new_data->column_types = malloc(sizeof(column_type_t) *
            dataframe->nb_columns);
        for (int i = 0; i < dataframe->nb_columns; i++)
            new_data->column_types[i] = dataframe->column_types[i];
        for (int i = 0; dataframe->data[col][i]; i++) {
            new_data->data[col][i] = malloc(sizeof(char) *
                (strlen(dataframe->data[col][context->indices[i]]) + 1));
            strcpy(new_data->data[col][i], dataframe->data[col]
                [context->indices[i]]);
        }
    }
    df_free(dataframe);
    return new_data;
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
