/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_groupby
*/

#include "dataframe.h"
#include <stdlib.h>
#include <string.h>

static int is_match(void *first, void *second, column_type_t type)
{
    if (!first || !second)
        return first == second;
    if (type == STRING)
        return strcmp(first, second) == 0;
    if (type == INT)
        return *(int *)first == *(int *)second;
    if (type == UINT)
        return *(unsigned int *)first == *(unsigned int *)second;
    if (type == FLOAT)
        return *(float *)first == *(float *)second;
    return 0;
}

static void *get_type(dataframe_t *dataframe, int index, void **arr)
{
    void *data;
    int indice = 0;
    int pos = 0;
    void **temp = malloc(sizeof(void *) * dataframe->nb_rows);

    for (; strcmp(dataframe->column_names[pos], (const char *)arr[2]); pos++);
    for (int i = 0; i < dataframe->nb_rows; i++) {
        if (is_match(dataframe->data[i][index], arr[0],
                dataframe->column_types[index])) {
            temp[indice] = dataframe->data[i][pos];
            indice++;
        }
    }
    data = ((void *(*)(void **, int))arr[1])(temp, indice);
    free(temp);
    return data;
}

static int init_grouped(dataframe_t *grouped, dataframe_t *dataframe,
    const char *aggregate_by, const char **to_aggregate)
{
    int indice = 0;
    int pos = 0;

    for (; to_aggregate[indice]; indice++);
    grouped->nb_columns = indice + 1;
    grouped->column_names = calloc(indice + 2, sizeof(char *));
    grouped->column_types = calloc(indice + 2, sizeof(column_type_t));
    if (!grouped->column_names || !grouped->column_types)
        return 0;
    for (; strcmp(dataframe->column_names[pos], aggregate_by); pos++);
    grouped->column_names[0] = strdup(aggregate_by);
    grouped->column_types[0] = dataframe->column_types[pos];
    for (int j = 0; to_aggregate[j]; j++) {
        grouped->column_names[j + 1] = strdup(to_aggregate[j]);
        for (pos = 0; strcmp(dataframe->column_names[pos], to_aggregate[j]);
            pos++);
        grouped->column_types[j + 1] = dataframe->column_types[pos];
    }
    return 1;
}

static int adding_data(dataframe_t *grouped, dataframe_t *dataframe, void **arr,
    const char **to_aggregate)
{
    int indice = 0;
    void **data = arr[0];

    for (; strcmp(dataframe->column_names[indice], grouped->column_names[0]);
        indice++);
    grouped->data = calloc(grouped->nb_rows + 1, sizeof(void *));
    if (!grouped->data)
        return 0;
    for (int i = 0; i < grouped->nb_rows; i++) {
        grouped->data[i] = calloc(grouped->nb_columns, sizeof(void *));
        if (!grouped->data[i])
            return 0;
        grouped->data[i][0] = data[i];
        for (int j = 0; j < grouped->nb_columns - 1; j++) {
            arr[0] = data[i];
            arr[2] = (void *)to_aggregate[j];
            grouped->data[i][j + 1] = get_type(dataframe, indice, arr);
        }
    }
    return 1;
}

dataframe_t *df_groupby(dataframe_t *dataframe, const char *aggregate_by,
    const char **to_aggregate, void *(*agg_func)(void **values, int nb_values))
{
    dataframe_t *grouped = dataframe && aggregate_by && to_aggregate && agg_func
        ? df_init_structure(dataframe->separator) : NULL;
    void **new_data = grouped ? df_get_unique_values(dataframe, aggregate_by)
        : NULL;
    void *arr[3] = {new_data, agg_func, NULL};

    if (!new_data || !grouped) {
        if (grouped)
            df_free(grouped);
        return NULL;
    }
    for (; new_data[grouped->nb_rows]; grouped->nb_rows++);
    if (init_grouped(grouped, dataframe, aggregate_by, to_aggregate) &&
        adding_data(grouped, dataframe, arr, to_aggregate)) {
        free(new_data);
        return grouped;
    }
    df_free(grouped);
    free(new_data);
    return NULL;
}
