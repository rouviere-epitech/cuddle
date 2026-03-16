/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_get_value
*/

#include "dataframe.h"
#include "utils/utils.h"
#include <unistd.h>
#include <stdio.h>
#include <string.h>

void *df_get_value(dataframe_t *dataframe, int row, const char *column)
{
    if (!dataframe || !column || row < 0 || row >= dataframe->nb_rows)
        return NULL;
    for (int i = 0; i < dataframe->nb_columns; i++) {
        if (strcmp(dataframe->column_names[i], column) == 0) {
            return dataframe->data[row][i];
        }
    }
    return NULL;
}
