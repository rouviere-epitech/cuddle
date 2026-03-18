/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_describe
*/

#include <stdlib.h>
#include "dataframe.h"

static int min_int_cond(int value, int min)
{
    if (value < min)
        min = value;
    return min;
}

int get_first_value_int(dataframe_t *dataframe, int column_index, int *found)
{
    for (int row = 0; row < dataframe->nb_rows; row++) {
        if (dataframe->data[row][column_index] != NULL) {
            *found = 1;
            return *(int *)dataframe->data[row][column_index];
        }
    }
    return 0;
}

int min_int(dataframe_t *dataframe, int column_index)
{
    int value = 0;
    int found = 0;
    int min = get_first_value_int(dataframe, column_index, &found);

    for (int row = 0; row < dataframe->nb_rows; row++) {
        if (dataframe->data[row][column_index] != NULL) {
            value = *(int *)dataframe->data[row][column_index];
            min = min_int_cond(value, min);
        }
    }
    return min;
}
