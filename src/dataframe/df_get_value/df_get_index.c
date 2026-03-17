/*
** EPITECH PROJECT, 2026
** get index
** File description:
** df_get_index
*/

#include "dataframe.h"
#include <string.h>

int get_index(dataframe_t *dataframe, const char *column)
{
    int index = -1;

    if (!dataframe || !column)
        return index;
    for (int i = 0; dataframe->column_names[i]; i++) {
        if (strcmp(dataframe->column_names[i], column) == 0) {
            index = i;
            break;
        }
    }
    return index;
}
