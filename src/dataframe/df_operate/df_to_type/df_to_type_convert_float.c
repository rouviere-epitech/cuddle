/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_to_type convert float
*/

#include "utils/utils.h"
#include <stdlib.h>

static double *alloc_double_value(double numeric)
{
    double *result = malloc(sizeof(double));

    if (!result)
        return NULL;
    *result = numeric;
    return result;
}

void *df_convert_float(void *value, column_type_t type)
{
    if (!value)
        return NULL;
    if (type == FLOAT)
        return copy_data(value, FLOAT);
    if (type == BOOL)
        return alloc_double_value((*(int *) value != 0) ? 1.0 : 0.0);
    if (type == INT)
        return alloc_double_value((double) *(int *) value);
    if (type == UINT)
        return alloc_double_value((double) *(unsigned int *) value);
    if (type == STRING)
        return alloc_double_value(strtod((char *) value, NULL));
    return NULL;
}
