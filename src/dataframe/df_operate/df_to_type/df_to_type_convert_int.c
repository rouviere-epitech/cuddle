/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_to_type convert int
*/

#include "utils/utils.h"
#include <limits.h>
#include <stdlib.h>

static int int_from_uint(void *value, long long *out)
{
    if (!value || !out)
        return ERROR;
    *out = *(unsigned int *) value;
    if (*out > INT_MAX)
        return ERROR;
    return SUCCESS;
}

static int int_from_float(void *value, long long *out)
{
    double numeric = 0.0;

    if (!value || !out)
        return ERROR;
    numeric = *(double *) value;
    if (numeric > INT_MAX || numeric < INT_MIN)
        return ERROR;
    *out = (long long) numeric;
    return SUCCESS;
}

static int int_from_string(void *value, long long *out)
{
    if (!value || !out)
        return ERROR;
    *out = strtoll((char *) value, NULL, 10);
    if (*out > INT_MAX || *out < INT_MIN)
        return ERROR;
    return SUCCESS;
}

static int int_from_value(void *value, column_type_t type, long long *out)
{
    if (!value || !out)
        return ERROR;
    switch (type) {
        case BOOL:
            *out = (*(int *) value != 0);
            return SUCCESS;
        case INT:
            *out = *(int *) value;
            return SUCCESS;
        case UINT:
            return int_from_uint(value, out);
        case FLOAT:
            return int_from_float(value, out);
        case STRING:
            return int_from_string(value, out);
        default:
            return ERROR;
    }
}

void *df_convert_int(void *value, column_type_t type)
{
    long long tmp = 0;
    int *result = NULL;

    if (type == INT)
        return copy_data(value, INT);
    if (int_from_value(value, type, &tmp) == ERROR)
        return NULL;
    result = malloc(sizeof(int));
    if (!result)
        return NULL;
    *result = (int) tmp;
    return result;
}
