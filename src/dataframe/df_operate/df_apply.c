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

static int fill_column_names(dataframe_t *dataframe, dataframe_t *new_data)
{
    if (!dataframe || !new_data)
        return ERROR;
    for (int i = 0; i < dataframe->nb_columns; i++) {
        new_data->column_names[i] = strdup(dataframe->column_names[i]);
        if (!new_data->column_names[i]) {
            free(new_data->column_types);
            free(new_data->column_names);
            return ERROR;
        }
        new_data->column_types[i] = dataframe->column_types[i];
    }
    return SUCCESS;
}

static int fill_data_parameters(dataframe_t *dataframe, dataframe_t *new_data)
{
    if (!dataframe || !new_data)
        return ERROR;
    new_data->nb_rows = dataframe->nb_rows;
    new_data->nb_columns = dataframe->nb_columns;
    new_data->column_names = malloc(sizeof(char *) * dataframe->nb_columns);
    if (!new_data->column_names)
        return ERROR;
    new_data->column_types = malloc(sizeof(column_type_t) *
        dataframe->nb_columns);
    if (!new_data->column_types) {
        free(new_data->column_names);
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
    params->new_data->data = malloc(sizeof(void **) *
        params->dataframe->nb_rows);
    if (!params->new_data->data)
        return NULL;
    for (int i = 0; i < params->dataframe->nb_rows; i++) {
        params->new_data->data[i] = malloc(sizeof(void *) *
            params->dataframe->nb_columns);
        if (!params->new_data->data[i]) {
            free(params->new_data->data);
            return NULL;
        }
        if (fill_column(params, i) == ERROR) {
            free(params->new_data->data);
            return NULL;
        }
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
        return ERROR;
    }
    return SUCCESS;
}

dataframe_t *df_apply(dataframe_t *dataframe, const char *column,
    void *(*apply_func)(void *value))
{
    apply_t *parameters = NULL;
    dataframe_t *new_dataframe = NULL;

    if (!dataframe || !column || !apply_func)
        return NULL;
    parameters = malloc(sizeof(apply_t));
    if (!parameters)
        return NULL;
    if (init_params(parameters, dataframe, column, apply_func) == ERROR) {
        free(parameters);
        return NULL;
    }
    if (fill_data_parameters(dataframe, parameters->new_data) == ERROR) {
        df_free(parameters->new_data);
        free(parameters);
        return NULL;
    }
    new_dataframe = fill_data_loop(parameters);
    free(parameters);
    return new_dataframe;
}
