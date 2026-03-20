/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_to_type
*/

#include "dataframe.h"
#include "utils/utils.h"
#include <stdlib.h>
#include <string.h>

static int check_values(dataframe_t *dataframe, int index,
    column_type_t downcast)
{
    if (!dataframe || downcast == UNDEFINED)
        return ERROR;
    for (int i = 0; i < dataframe->nb_rows; i++)
        if (df_can_convert_value(dataframe->data[i][index],
                dataframe->column_types[index], downcast) == ERROR)
            return ERROR;
    return SUCCESS;
}

static int alloc_metadata_buffers(to_type_t *params, int cols)
{
    if (!params || !params->new_data)
        return ERROR;
    params->new_data->column_names = calloc(cols + 1, sizeof(char *));
    if (!params->new_data->column_names)
        return ERROR;
    params->new_data->column_types = malloc(sizeof(column_type_t) * cols);
    if (!params->new_data->column_types)
        return ERROR;
    return SUCCESS;
}

static int init_metadata(to_type_t *params)
{
    int cols = 0;

    if (!params || !params->dataframe || !params->new_data)
        return ERROR;
    params->new_data->nb_rows = params->dataframe->nb_rows;
    params->new_data->nb_columns = params->dataframe->nb_columns;
    cols = params->dataframe->nb_columns;
    if (alloc_metadata_buffers(params, cols) == ERROR)
        return ERROR;
    for (int i = 0; i < cols; i++) {
        params->new_data->column_names[i] =
            strdup(params->dataframe->column_names[i]);
        if (!params->new_data->column_names[i])
            return ERROR;
        params->new_data->column_types[i] = (i == params->index) ?
            params->downcast : params->dataframe->column_types[i];
    }
    params->new_data->column_names[cols] = NULL;
    return SUCCESS;
}

static int fill_row(to_type_t *params, int row)
{
    void *cell = NULL;

    if (!params || !params->dataframe || !params->new_data)
        return ERROR;
    for (int col = 0; col < params->dataframe->nb_columns; col++) {
        if (col == params->index)
            cell = df_convert_value(params->dataframe->data[row][col],
                params->dataframe->column_types[col], params->downcast);
        else
            cell = copy_data(params->dataframe->data[row][col],
                params->dataframe->column_types[col]);
        if (!cell)
            return ERROR;
        params->new_data->data[row][col] = cell;
    }
    return SUCCESS;
}

static dataframe_t *fill_data_loop(to_type_t *params)
{
    int rows = 0;

    if (!params || !params->dataframe || !params->new_data)
        return NULL;
    rows = params->dataframe->nb_rows;
    params->new_data->data = calloc(rows + 1, sizeof(void **));
    if (!params->new_data->data)
        return NULL;
    for (int row = 0; row < rows; row++) {
        params->new_data->data[row] = calloc(params->dataframe->nb_columns,
            sizeof(void *));
        if (!params->new_data->data[row])
            return NULL;
        if (fill_row(params, row) == ERROR)
            return NULL;
    }
    return params->new_data;
}

static int prepare_params(to_type_t *params, dataframe_t *dataframe,
    const char *column, column_type_t downcast)
{
    if (!params || !dataframe || !column || downcast == UNDEFINED)
        return ERROR;
    params->index = get_index(dataframe, column);
    if (params->index == -1)
        return ERROR;
    if (check_values(dataframe, params->index, downcast) == ERROR)
        return ERROR;
    params->dataframe = dataframe;
    params->downcast = downcast;
    params->new_data = df_init_structure(dataframe->separator);
    if (!params->new_data)
        return ERROR;
    return SUCCESS;
}

dataframe_t *df_to_type(dataframe_t *dataframe, const char *column,
    column_type_t downcast)
{
    to_type_t params;

    if (dataframe == NULL || column == NULL)
        return NULL;
    if (prepare_params(&params, dataframe, column, downcast) == ERROR)
        return NULL;
    if (init_metadata(&params) == ERROR) {
        df_free(params.new_data);
        return NULL;
    }
    if (!fill_data_loop(&params)) {
        df_free(params.new_data);
        return NULL;
    }
    return params.new_data;
}
