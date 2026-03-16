/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-bscuddle-5
** File description:
** df_display
*/

#include "utils/utils.h"
#include "dataframe.h"
#include <stdio.h>

static const char *type_to_str(column_type_t type)
{
    const char *names[] = {"BOOL", "INT", "UINT", "FLOAT", "STRING", "UNDEF"};

    if (type > UNDEFINED)
        return "UNKNOWN";
    return names[type];
}

static void df_print_cell(void *cell, column_type_t type)
{
    if (!cell) {
        printf("");
        return;
    }
    if (type == BOOL)
        printf("%s", *(int *)cell ? "true" : "false");
    if (type == INT)
        printf("%d", *(int *)cell);
    if (type == UINT)
        printf("%u", *(unsigned int *)cell);
    if (type == FLOAT)
        printf("%g", *(double *)cell);
    if (type == STRING)
        printf("%s", (char *)cell);
}

static void df_print_header(dataframe_t *df)
{
    for (int i = 0; i < df->nb_columns; i++) {
        printf("%s (%s)", df->column_names[i],
            type_to_str(df->column_types[i]));
        if (i < df->nb_columns - 1)
            printf(", ");
    }
    printf("\n");
}

static void df_print_row(dataframe_t *df, int i)
{
    for (int j = 0; j < df->nb_columns; j++) {
        df_print_cell(df->data[i][j], df->column_types[j]);
        if (j < df->nb_columns - 1)
            printf(", ");
    }
    printf("\n");
}

static void df_print_rows(dataframe_t *df)
{
    for (int i = 0; i < df->nb_rows; i++)
        df_print_row(df, i);
}

int df_display(dataframe_t *df)
{
    if (!df)
        return ERROR;
    printf("DataFrame: %d rows, %d columns\n",
        df->nb_rows, df->nb_columns);
    df_print_header(df);
    df_print_rows(df);
    return SUCCESS;
}
