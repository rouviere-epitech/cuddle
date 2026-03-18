/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_describe
*/

#include <stdlib.h>
#include "dataframe.h"

double sum_float(dataframe_t *dataframe, int column_index)
{
    double sum = 0.0;

    for (int row = 0; row < dataframe->nb_rows; row++) {
        if (dataframe->data[row][column_index] != NULL)
            sum += *(double *)dataframe->data[row][column_index];
    }
    return sum;
}
