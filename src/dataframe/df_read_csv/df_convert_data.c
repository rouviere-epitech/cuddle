/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-bscuddle-5
** File description:
** df_convert_data
*/

#include "dataframe.h"
#include "utils/utils.h"
#include <stdlib.h>
#include <strings.h>

static void *convert_to_bool(const char *str)
{
    int *val = malloc(sizeof(int));

    if (!val)
        return NULL;
    if (!str) {
        *val = 0;
        return val;
    }
    *val = (strcasecmp(str, "true") == 0) ? 1 : 0;
    return val;
}

static void *convert_to_int(const char *str)
{
    int *val = malloc(sizeof(int));

    if (!val)
        return NULL;
    if (!str) {
        *val = 0;
        return val;
    }
    *val = atoi(str);
    return val;
}

static void *convert_to_uint(const char *str)
{
    unsigned int *val = malloc(sizeof(unsigned int));

    if (!val)
        return NULL;
    if (!str) {
        *val = 0;
        return val;
    }
    *val = (unsigned int)strtoul(str, NULL, 10);
    return val;
}

static void *convert_to_float(const char *str)
{
    double *val = malloc(sizeof(double));

    if (!val)
        return NULL;
    if (!str) {
        *val = 0.0;
        return val;
    }
    *val = atof(str);
    return val;
}

static void *convert_cell(const char *str, column_type_t type)
{
    if (type == BOOL)
        return convert_to_bool(str);
    if (type == INT)
        return convert_to_int(str);
    if (type == UINT)
        return convert_to_uint(str);
    if (type == FLOAT)
        return convert_to_float(str);
    return NULL;
}

static int convert_column(dataframe_t *df, int col)
{
    void *new_val = NULL;

    for (int i = 0; i < df->nb_rows; i++) {
        new_val = convert_cell(df->data[i][col], df->column_types[col]);
        if (!new_val)
            return ERROR;
        free(df->data[i][col]);
        df->data[i][col] = new_val;
    }
    return SUCCESS;
}

int df_convert_data(dataframe_t *df)
{
    if (!df)
        return ERROR;
    for (int i = 0; i < df->nb_columns; i++) {
        if (df->column_types[i] == STRING)
            continue;
        if (convert_column(df, i) == ERROR)
            return ERROR;
    }
    return SUCCESS;
}
