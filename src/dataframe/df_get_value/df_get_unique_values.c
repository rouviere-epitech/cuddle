/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_get_uniques_values
*/

#include "dataframe.h"
#include "utils/utils.h"
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static int get_index(dataframe_t *dataframe, const char *column)
{
    int index = -1;

    for (int i = 0; i < dataframe->nb_columns; i++) {
        if (strcmp(dataframe->column_names[i], column) == 0) {
            index = i;
            break;
        }
    }
    return index;
}

static int exist_in_array(void **unique_values, void *value, int count,
    column_type_t type)
{
    for (int i = 0; i < count; i++) {
        if (unique_values[i] == value)
            return ERROR;
        if (!unique_values[i] || !value)
            continue;
        if (type == INT && *(int *)unique_values[i] == *(int *)value)
            return ERROR;
        if (type == UINT && *(unsigned int *)unique_values[i] ==
            *(unsigned int *)value)
            return ERROR;
        if (type == FLOAT && *(double *)unique_values[i] == *(double *)value)
            return ERROR;
        if (type == BOOL && *(int *)unique_values[i] == *(int *)value)
            return ERROR;
        if (type == STRING && strcmp((char *)unique_values[i],
                (char *)value) == 0)
            return ERROR;
    }
    return SUCCESS;
}

static void **fill_unique_values(dataframe_t *dataframe, int index,
    void **unique_values)
{
    int count = 0;
    column_type_t type = UNDEFINED;

    type = dataframe->column_types[index];
    unique_values = malloc(sizeof(void *) * (dataframe->nb_rows + 1));
    if (!unique_values)
        return NULL;
    for (int i = 0; i < dataframe->nb_rows; i++) {
        if (!exist_in_array(unique_values, dataframe->data[i][index], count,
                type)) {
            unique_values[count] = copy_data(dataframe->data[i][index],
                dataframe->column_types[index]);
            count++;
        }
    }
    unique_values[count] = NULL;
    return unique_values;
}

void **df_get_unique_values(dataframe_t *dataframe, const char *column)
{
    void **unique_values = NULL;
    int index = 0;

    if (!dataframe || !column)
        return NULL;
    index = get_index(dataframe, column);
    if (index < 0)
        return NULL;
    unique_values = fill_unique_values(dataframe, index, unique_values);
    return unique_values;
}
