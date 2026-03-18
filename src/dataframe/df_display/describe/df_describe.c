/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_describe
*/

#include <stdio.h>
#include "dataframe.h"

int is_type(column_type_t type)
{
    if (type == INT || type == UINT || type == FLOAT)
        return 0;
    return 1;
}

static void print_int(dataframe_t *dataframe, int i)
{
    printf("Column: %s\n", dataframe->column_names[i]);
    printf("Count: %d\n", count(dataframe, i));
    printf("Mean: %.2f\n", mean_int(dataframe, i));
    printf("Std: %.2f\n", 0.00);
    printf("Min: %d\n", min_int(dataframe, i));
    printf("Max: %d\n\n", max_int(dataframe, i));
}

static void print_float(dataframe_t *dataframe, int i)
{
    printf("Column: %s\n", dataframe->column_names[i]);
    printf("Count: %d\n", count(dataframe, i));
    printf("Mean: %.2f\n", mean_float(dataframe, i));
    printf("Std: %.2f\n", 0.00);
    printf("Min: %.2f\n", min_float(dataframe, i));
    printf("Max: %.2f\n\n", max_float(dataframe, i));
}

static void print_uint(dataframe_t *dataframe, int i)
{
    printf("Column: %s\n", dataframe->column_names[i]);
    printf("Count: %d\n", count(dataframe, i));
    printf("Mean: %.2f\n", mean_uint(dataframe, i));
    printf("Std: %.2f\n", 0.00);
    printf("Min: %u\n", min_uint(dataframe, i));
    printf("Max: %u\n\n", max_uint(dataframe, i));
}

void df_describe(dataframe_t *dataframe)
{
    if (!dataframe)
        return;
    for (int i = 0; i < dataframe->nb_columns; i++) {
        if (dataframe->column_types[i] == INT)
            print_int(dataframe, i);
        if (dataframe->column_types[i] == UINT)
            print_uint(dataframe, i);
        if (dataframe->column_types[i] == FLOAT)
            print_float(dataframe, i);
    }
}
