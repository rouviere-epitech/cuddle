/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_describe
*/

#include <stdlib.h>
#include "dataframe.h"

static int max_int_cond(int value, int max)
{
    if (value > max)
        max = value;
    return max;
}

int max_int(dataframe_t *dataframe, int column_index)
{
    int value = 0;
    int found = 0;
    int max = get_first_value_int(dataframe, column_index, &found);

    for (int row = 0; row < dataframe->nb_rows; row++) {
        if (dataframe->data[row][column_index] != NULL) {
            value = *(int *)dataframe->data[row][column_index];
            max = max_int_cond(value, max);
        }
    }
    return max;
}
