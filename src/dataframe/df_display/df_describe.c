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

static bool describe_load_value(column_type_t type, void *cell, double *value)
{
    if (!cell || !value)
        return false;
    switch (type) {
        case INT:
            *value = *(int *)cell;
            break;
        case UINT:
            *value = *(unsigned int *)cell;
            break;
        case FLOAT:
            *value = *(double *)cell;
            break;
        default:
            return false;
    }
    return true;
}

static bool describe_get_numeric_value(dataframe_t *df, int row,
    int column, double *value)
{
    void *cell = NULL;

    if (!df || !value || row < 0 || row >= df->nb_rows || column < 0
        || column >= df->nb_columns || !df_is_numeric_column(df, column))
        return false;
    cell = df->data[row][column];
    return describe_load_value(df->column_types[column], cell, value);
}

static void describe_reset_stats(describe_stats_t *stats)
{
    stats->has_data = false;
    stats->count = 0;
    stats->mean = 0;
    stats->std = 0;
    stats->min = 0;
    stats->max = 0;
}

static void describe_update_bounds(describe_stats_t *stats, double value)
{
    if (!stats->has_data) {
        stats->min = value;
        stats->max = value;
        stats->has_data = true;
        return;
    }
    if (value < stats->min)
        stats->min = value;
    if (value > stats->max)
        stats->max = value;
}

static void describe_finalize_stats(describe_stats_t *stats, double sum,
    double sum_sq)
{
    double variance = 0;

    if (!stats->has_data || stats->count == 0)
        return;
    stats->mean = sum / stats->count;
    if (stats->count == 1)
        return;
    variance = (sum_sq / stats->count) - (stats->mean * stats->mean);
    if (variance < 0)
        variance = 0;
    stats->std = sqrt(variance);
}

static void describe_compute_stats(dataframe_t *df, int column,
    describe_stats_t *stats)
{
    double sum = 0;
    double sum_sq = 0;
    double value = 0;
    int row = 0;

    describe_reset_stats(stats);
    if (!df_is_numeric_column(df, column))
        return;
    for (row = 0; row < df->nb_rows; row++) {
        if (!describe_get_numeric_value(df, row, column, &value))
            continue;
        describe_update_bounds(stats, value);
        stats->count++;
        sum += value;
        sum_sq += value * value;
    }
    describe_finalize_stats(stats, sum, sum_sq);
}

static void df_print_cell_data(dataframe_t *df, int column)
{
    describe_stats_t stats;

    if (!df)
        return;
    describe_compute_stats(df, column, &stats);
    if (!stats.has_data)
        return;
    printf("Column: %s\n", df->column_names[column]);
    printf("Count: %d\n", stats.count);
    printf("Mean: %.2f\n", stats.mean);
    printf("Std: %.2f\n", stats.std);
    printf("Min: %.2f\n", stats.min);
    printf("Max: %.2f\n", stats.max);
}

void df_describe(dataframe_t *df)
{
    if (!df)
        return;
    for (int column = 0; column < df->nb_columns; column++)
        df_print_cell_data(df, column);
}
