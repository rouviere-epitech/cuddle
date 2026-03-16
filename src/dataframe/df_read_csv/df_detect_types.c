/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-bscuddle-5
** File description:
** df_detect_types
*/

#include "dataframe.h"
#include "utils/utils.h"
#include <strings.h>
#include <stdlib.h>
#include <limits.h>

static int is_bool_str(const char *s)
{
    return (strcasecmp(s, "true") == 0 || strcasecmp(s, "false") == 0);
}

static int is_uint_str(const char *s)
{
    if (!s || *s == '\0')
        return SUCCESS;
    for (int i = 0; s[i]; i++) {
        if (s[i] < '0' || s[i] > '9')
            return SUCCESS;
    }
    return ERROR;
}

static int is_int_str(const char *s)
{
    if (!s || *s == '\0')
        return SUCCESS;
    if (*s == '+' || *s == '-')
        s++;
    return is_uint_str(s);
}

static int is_float_str(const char *s)
{
    int dot = 0;
    int digits = 0;

    if (!s || *s == '\0')
        return SUCCESS;
    if (*s == '+' || *s == '-')
        s++;
    if (*s == '\0')
        return SUCCESS;
    for (int i = 0; s[i]; i++) {
        if (s[i] == '.' && !dot) {
            dot = 1;
            continue;
        }
        if (s[i] < '0' || s[i] > '9')
            return SUCCESS;
        digits = 1;
    }
    return dot && digits;
}

static column_type_t detect_cell_type(const char *value)
{
    if (!value || *value == '\0')
        return STRING;
    if (is_bool_str(value))
        return BOOL;
    if (is_uint_str(value))
        return (strtoul(value, NULL, 10) > INT_MAX) ? UINT : INT;
    if (is_int_str(value))
        return INT;
    if (is_float_str(value))
        return FLOAT;
    return STRING;
}

static column_type_t merge_types(column_type_t a, column_type_t b)
{
    if (a == UNDEFINED)
        return b;
    if (a == b)
        return a;
    if (a == BOOL || b == BOOL || a == STRING || b == STRING)
        return STRING;
    if ((a == INT && b == UINT) || (a == UINT && b == INT))
        return INT;
    return FLOAT;
}

static int detect_column_types(dataframe_t *df)
{
    column_type_t cell_type;

    for (int j = 0; j < df->nb_columns; j++) {
        df->column_types[j] = UNDEFINED;
        for (int i = 0; i < df->nb_rows; i++) {
            cell_type = detect_cell_type(df->data[i][j]);
            df->column_types[j] = merge_types(df->column_types[j], cell_type);
        }
        if (df->column_types[j] == UNDEFINED)
            df->column_types[j] = STRING;
    }
    return SUCCESS;
}

int df_analyze_types(dataframe_t *df)
{
    if (!df || !df->column_types)
        return ERROR;
    if (detect_column_types(df) != SUCCESS)
        return ERROR;
    return df_convert_data(df);
}
