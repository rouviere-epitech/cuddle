/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_to_type convert uint
*/

#include "utils/utils.h"
#include <limits.h>
#include <stdlib.h>

static int uint_from_int(void *value, unsigned long long *out)
{
    if (!value || !out)
        return ERROR;
    if (*(int *) value < 0)
        return ERROR;
    *out = (unsigned long long) *(int *) value;
    return SUCCESS;
}

static int uint_from_float(void *value, unsigned long long *out)
{
    double numeric = 0.0;

    if (!value || !out)
        return ERROR;
    numeric = *(double *) value;
    if (numeric < 0.0 || numeric > (double) UINT_MAX)
        return ERROR;
    *out = (unsigned long long) numeric;
    return SUCCESS;
}

static int uint_from_string(void *value, unsigned long long *out)
{
    if (!value || !out)
        return ERROR;
    *out = strtoull((char *) value, NULL, 10);
    if (*out > UINT_MAX)
        return ERROR;
    return SUCCESS;
}

static int uint_from_value(void *value, column_type_t type,
    unsigned long long *out)
{
    if (!value || !out)
        return ERROR;
    switch (type) {
        case BOOL:
            *out = (*(int *) value != 0) ? 1 : 0;
            return SUCCESS;
        case UINT:
            *out = *(unsigned int *) value;
            return SUCCESS;
        case INT:
            return uint_from_int(value, out);
        case FLOAT:
            return uint_from_float(value, out);
        case STRING:
            return uint_from_string(value, out);
        default:
            return ERROR;
    }
}

void *df_convert_uint(void *value, column_type_t type)
{
    unsigned long long tmp = 0;
    unsigned int *result = NULL;

    if (!value)
        return NULL;
    if (type == UINT)
        return copy_data(value, UINT);
    if (uint_from_value(value, type, &tmp) == ERROR)
        return NULL;
    result = malloc(sizeof(unsigned int));
    if (!result)
        return NULL;
    *result = (unsigned int) tmp;
    return result;
}
