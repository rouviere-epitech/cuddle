/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_describe
*/

#include "utils/utils.h"
#include "dataframe.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

static bool df_is_numeric_column(dataframe_t *df, int column)
{
    column_type_t type;

    if (!df || column < 0 || column >= df->nb_columns)
        return false;
    type = df->column_types[column];
    return type == INT || type == UINT || type == FLOAT;
}

static double describe_get_value(dataframe_t *df, int row, int column)
{
    column_type_t type;

    if (!df || row < 0 || row >= df->nb_rows || column < 0
        || column >= df->nb_columns)
        return 0;
    type = df->column_types[column];
    if (type == INT)
        return *(int *)df->data[row][column];
    if (type == UINT)
        return *(unsigned int *)df->data[row][column];
    if (type == FLOAT)
        return *(double *)df->data[row][column];
    return 0;
}

static double df_get_mean(dataframe_t *df, int column)
{
    double sum = 0;
    int row;

    if (!df_is_numeric_column(df, column) || df->nb_rows == 0)
        return 0;
    for (row = 0; row < df->nb_rows; row++)
        sum += describe_get_value(df, row, column);
    return sum / df->nb_rows;
}

static double df_get_std(dataframe_t *df, int column)
{
    double mean = df_get_mean(df, column);
    double sum = 0;
    double diff;
    int row;

    if (!df_is_numeric_column(df, column) || df->nb_rows == 0)
        return 0;
    for (row = 0; row < df->nb_rows; row++) {
        diff = describe_get_value(df, row, column) - mean;
        sum += diff * diff;
    }
    return sqrt(sum / df->nb_rows);
}

static double df_get_min(dataframe_t *df, int column)
{
    double min;
    double value;
    int row;

    if (!df_is_numeric_column(df, column) || df->nb_rows == 0)
        return 0;
    min = describe_get_value(df, 0, column);
    for (row = 1; row < df->nb_rows; row++) {
        value = describe_get_value(df, row, column);
        if (value < min)
            min = value;
    }
    return min;
}

static double df_get_max(dataframe_t *df, int column)
{
    double max;
    double value;
    int row;

    if (!df_is_numeric_column(df, column) || df->nb_rows == 0)
        return 0;
    max = describe_get_value(df, 0, column);
    for (row = 1; row < df->nb_rows; row++) {
        value = describe_get_value(df, row, column);
        if (value > max)
            max = value;
    }
    return max;
}

static void df_print_cell_data(dataframe_t *df, int column)
{
    if (!df_is_numeric_column(df, column))
        return;
    printf("Column: %s\n", df->column_names[column]);
    printf("Count: %d\n", df->nb_rows);
    printf("Mean: %.2f\n", df_get_mean(df, column));
    printf("Std: %.2f\n", df_get_std(df, column));
    printf("Min: %.2f\n", df_get_min(df, column));
    printf("Max: %.2f\n", df_get_max(df, column));
}

void df_describe(dataframe_t *df)
{
    int column;

    if (!df)
        return;
    for (column = 0; column < df->nb_columns; column++)
        df_print_cell_data(df, column);
}
