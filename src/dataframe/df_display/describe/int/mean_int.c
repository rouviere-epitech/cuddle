/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_describe
*/

#include "dataframe.h"

double mean_int(dataframe_t *dataframe, int column_index)
{
    int countt = count(dataframe, column_index);

    if (countt == 0)
        return 0;
    return (double)sum_int(dataframe, column_index) / countt;
}
