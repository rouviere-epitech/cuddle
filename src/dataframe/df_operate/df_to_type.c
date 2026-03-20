/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_to_type
*/

#include "dataframe.h"
#include "utils/utils.h"
#include <stddef.h>
#include <stdlib.h>


static int can_convert(void *val, column_type_t type, column_type_t downcast)
{
    if (!val || type == UNDEFINED || downcast == UNDEFINED)
        return ERROR;
    if (type == STRING && downcast == INT)
        return is_int_str((char *) val) ? SUCCESS : ERROR;
    if (type == STRING && downcast == UINT)
        return is_uint_str((char *) val) ? SUCCESS : ERROR;
    if (type == STRING && downcast == FLOAT)
        return is_float_str((char *) val) ? SUCCESS : ERROR;
    if (type == INT && downcast == UINT) {
        if (*(int *) val >= 0)
            return SUCCESS;
        else
            return ERROR;
    }
    if (type == FLOAT && downcast == UINT) {
        if (*(double *) val >= 0)
            return SUCCESS;
        else
            return ERROR;
    }
    if (downcast == STRING)
        return SUCCESS;
    if (downcast == FLOAT)
        return SUCCESS;
    if (downcast == INT && type != STRING)
        return SUCCESS;
    return SUCCESS;
}

static int check_values(dataframe_t *dataframe, int index, column_type_t downcast)
{
    if (!dataframe || downcast == UNDEFINED)
        return ERROR;
    for (int i = 0; i < dataframe->nb_rows; i++)
        if (!can_convert(dataframe->data[i][index], dataframe->column_types[index], downcast))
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

dataframe_t *df_to_type(dataframe_t *dataframe, const char *column,
    column_type_t downcast)
{
    int index = 0;
    dataframe_t *new_data = NULL;

    if (!dataframe || !column || downcast == UNDEFINED)
        return NULL;
    index = get_index(dataframe, column);
    if (index == -1)
        return NULL;
    if (check_values(dataframe, index, downcast) == ERROR)
        return NULL;
    return NULL;
}
