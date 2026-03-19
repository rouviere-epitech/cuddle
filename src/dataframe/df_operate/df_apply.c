/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_apply
*/

#include "dataframe.h"
#include "utils/utils.h"
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

static void free_column_metadata(dataframe_t *new_data, int filled)
{
    if (!new_data)
        return;
    for (int i = 0; i < filled; i++) {
        if (new_data->column_names && new_data->column_names[i])
            free(new_data->column_names[i]);
    }
    if (new_data->column_names) {
        free(new_data->column_names);
        new_data->column_names = NULL;
    }
    if (new_data->column_types) {
        free(new_data->column_types);
        new_data->column_types = NULL;
    }
}

static int fill_column_names(dataframe_t *dataframe, dataframe_t *new_data)
{
    if (!dataframe || !new_data)
        return ERROR;
    for (int i = 0; i < dataframe->nb_columns; i++) {
        new_data->column_names[i] = strdup(dataframe->column_names[i]);
        if (!new_data->column_names[i]) {
            free_column_metadata(new_data, i);
            return ERROR;
        }
        new_data->column_types[i] = dataframe->column_types[i];
    }
    new_data->column_names[dataframe->nb_columns] = NULL;
    return SUCCESS;
}

static int fill_data_parameters(dataframe_t *dataframe, dataframe_t *new_data)
{
    if (!dataframe || !new_data)
        return ERROR;
    new_data->nb_rows = dataframe->nb_rows;
    new_data->nb_columns = dataframe->nb_columns;
    new_data->column_names = calloc(dataframe->nb_columns + 1, sizeof(char *));
    if (!new_data->column_names)
        return ERROR;
    new_data->column_types = malloc(sizeof(column_type_t) *
        dataframe->nb_columns);
    if (!new_data->column_types) {
        free(new_data->column_names);
        new_data->column_names = NULL;
        return ERROR;
    }
    if (fill_column_names(dataframe, new_data) == ERROR)
        return ERROR;
    return SUCCESS;
}

static int fill_column(apply_t *params, int i)
{
    if (!params)
        return ERROR;
    for (int j = 0; j < params->dataframe->nb_columns; j++) {
        if (j == params->index)
            params->new_data->data[i][j] =
                params->apply_func(params->dataframe->data[i][j]);
        else
            params->new_data->data[i][j] = copy_data(
                params->dataframe->data[i][j],
                params->dataframe->column_types[j]);
        if (!params->new_data->data[i][j])
            return ERROR;
    }
    return SUCCESS;
}

static dataframe_t *fill_data_loop(apply_t *params)
{
    if (!params->dataframe || !params->new_data)
        return NULL;
    params->new_data->data = calloc(params->dataframe->nb_rows + 1,
        sizeof(void **));
    if (!params->new_data->data)
        return NULL;
    for (int i = 0; i < params->dataframe->nb_rows; i++) {
        params->new_data->data[i] = calloc(params->dataframe->nb_columns,
            sizeof(void *));
        if (!params->new_data->data[i])
            return NULL;
        if (fill_column(params, i) == ERROR)
            return NULL;
    }
    return params->new_data;
}

static int init_params(apply_t *params, dataframe_t *dataframe,
    const char *column, void *(*apply_func)(void *value))
{
    if (!dataframe || !column || !apply_func || !params) {
        return ERROR;
    }
    params->dataframe = dataframe;
    params->apply_func = apply_func;
    params->new_data = df_init_structure(dataframe->separator);
    if (!params->new_data)
        return ERROR;
    params->index = get_index(dataframe, column);
    if (params->index == -1) {
        df_free(params->new_data);
        params->new_data = NULL;
        return ERROR;
    }
    return SUCCESS;
}

static void destroy_params(apply_t *params, bool keep_data)
{
    if (!params)
        return;
    if (!keep_data && params->new_data)
        df_free(params->new_data);
    free(params);
}

static apply_t *create_parameters(dataframe_t *dataframe, const char *column,
    void *(*apply_func)(void *value))
{
    apply_t *params = NULL;

    if (!dataframe || !column || !apply_func)
        return NULL;
    params = calloc(1, sizeof(apply_t));
    if (!params)
        return NULL;
    if (init_params(params, dataframe, column, apply_func) == ERROR) {
        destroy_params(params, true);
        return NULL;
    }
    if (fill_data_parameters(dataframe, params->new_data) == ERROR) {
        destroy_params(params, false);
        return NULL;
    }
    return params;
}

dataframe_t *df_apply(dataframe_t *dataframe, const char *column,
    void *(*apply_func)(void *value))
{
    apply_t *params = NULL;
    dataframe_t *result = NULL;

    if (!dataframe || !column || !apply_func)
        return NULL;
    params = create_parameters(dataframe, column, apply_func);
    if (!params)
        return NULL;
    result = fill_data_loop(params);
    if (!result) {
        destroy_params(params, false);
        return NULL;
    }
    destroy_params(params, true);
    return result;
}
