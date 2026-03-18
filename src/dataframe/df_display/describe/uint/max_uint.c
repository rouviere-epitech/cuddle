/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_describe
*/

#include <stdlib.h>
#include "dataframe.h"

static unsigned int max_uint_cond(unsigned int value, unsigned int max)
{
    if (value > max)
        max = value;
    return max;
}

unsigned int max_uint(dataframe_t *dataframe, int column_index)
{
    unsigned int value = 0;
    int found = 0;
    unsigned int max = get_first_value_uint(dataframe, column_index, &found);

    for (int row = 0; row < dataframe->nb_rows; row++) {
        if (dataframe->data[row][column_index] != NULL) {
            value = *(unsigned int *)dataframe->data[row][column_index];
            max = max_uint_cond(value, max);
        }
    }
    return max;
}
