/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_describe
*/

#include <stdlib.h>
#include "dataframe.h"

static double min_float_cond(double value, double min)
{
    if (value < min)
        min = value;
    return min;
}

double
get_first_value_float(dataframe_t *dataframe, int column_index, int *found)
{
    for (int row = 0; row < dataframe->nb_rows; row++) {
        if (dataframe->data[row][column_index] != NULL) {
            *found = 1;
            return *(double *)dataframe->data[row][column_index];
        }
    }
    return 0.0;
}

double min_float(dataframe_t *dataframe, int column_index)
{
    double value = 0;
    int found = 0;
    double min = get_first_value_float(dataframe, column_index, &found);

    for (int row = 0; row < dataframe->nb_rows; row++) {
        if (dataframe->data[row][column_index] != NULL) {
            value = *(double *)dataframe->data[row][column_index];
            min = min_float_cond(value, min);
        }
    }
    return min;
}
