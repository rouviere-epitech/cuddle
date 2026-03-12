/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-bscuddle-5
** File description:
** df_free
*/

#include "utils/utils.h"
#include "dataframe.h"
#include "stdlib.h"
#include "stdio.h"

static void df_free_columns(dataframe_t *df)
{
    if (!df || !df->column_names)
        return;
    for (int i = 0; i < df->nb_columns; i++) {
        if (df->column_names[i])
            free(df->column_names[i]);
    }
    free(df->column_names);
    df->column_names = NULL;
    free(df->column_types);
    df->column_types = NULL;
}

static void df_free_data_contents(dataframe_t *df, int i)
{
    for (int j = 0; j < df->nb_columns; j++) {
        if (df->data[i][j])
            free(df->data[i][j]);
    }
    free(df->data[i]);
}

static void df_free_data(dataframe_t *df)
{
    if (!df || !df->data)
        return;
    for (int i = 0; i < df->nb_rows; i++) {
        if (df->data[i]) {
            df_free_data_contents(df, i);
        }
    }
    free(df->data);
}

void df_free(dataframe_t *df)
{
    if (!df)
        return;
    df_free_columns(df);
    df_free_data(df);
    free(df->separator);
    free(df);
}
