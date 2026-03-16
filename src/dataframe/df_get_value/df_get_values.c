/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_get_values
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

static void **fill_values_array(dataframe_t *dataframe, int index)
{
    void **values = NULL;

    if (!dataframe || index < 0)
        return NULL;
    values = malloc(sizeof(void *) * (dataframe->nb_rows + 1));
    if (!values)
        return NULL;
    for (int i = 0; i < dataframe->nb_rows; i++) {
        values[i] = copy_data(dataframe->data[i][index],
            dataframe->column_types[index]);
        if (!values[i])
            return NULL;
    }
    values[dataframe->nb_rows] = NULL;
    return values;
}

void **df_get_values(dataframe_t *dataframe, const char *column)
{
    void **values = NULL;
    int index = 0;

    if (!dataframe || !column)
        return NULL;
    index = get_index(dataframe, column);
    if (index < 0)
        return NULL;
    values = fill_values_array(dataframe, index);
    if (!values)
        return NULL;
    return values;
}
