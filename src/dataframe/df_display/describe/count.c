/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_describe
*/

#include <stdlib.h>
#include "dataframe.h"

int count(dataframe_t *dataframe, int column_index)
{
    int count = 0;

    for (int i = 0; i < dataframe->nb_rows; i++) {
        if (dataframe->data[i][column_index] != NULL)
            count++;
    }
    return count;
}
