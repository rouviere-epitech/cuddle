/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_describe
*/

#include <stdlib.h>
#include "dataframe.h"

static unsigned int min_uint_cond(unsigned int value, unsigned int min)
{
    if (value < min)
        min = value;
    return min;
}

unsigned int
get_first_value_uint(dataframe_t *dataframe, int column_index, int *found)
{
    for (int row = 0; row < dataframe->nb_rows; row++) {
        if (dataframe->data[row][column_index] != NULL) {
            *found = 1;
            return *(unsigned int *)dataframe->data[row][column_index];
        }
    }
    return 0;
}

unsigned int min_uint(dataframe_t *dataframe, int column_index)
{
    unsigned int value = 0;
    int found = 0;
    unsigned int min = get_first_value_uint(dataframe, column_index, &found);

    for (int row = 0; row < dataframe->nb_rows; row++) {
        if (dataframe->data[row][column_index] != NULL) {
            value = *(unsigned int *)dataframe->data[row][column_index];
            min = min_uint_cond(value, min);
        }
    }
    return min;
}
