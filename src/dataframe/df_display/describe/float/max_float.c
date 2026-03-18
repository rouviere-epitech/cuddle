/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_describe
*/

#include <stdlib.h>
#include "dataframe.h"

static double max_float_cond(double value, double max)
{
    if (value > max)
        max = value;
    return max;
}

double max_float(dataframe_t *dataframe, int column_index)
{
    double value = 0;
    int found = 0;
    double max = get_first_value_float(dataframe, column_index, &found);

    for (int row = 0; row < dataframe->nb_rows; row++) {
        if (dataframe->data[row][column_index] != NULL) {
            value = *(double *)dataframe->data[row][column_index];
            max = max_float_cond(value, max);
        }
    }
    return max;
}
