/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_copy_values
*/

#include "dataframe.h"
#include "utils/utils.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static void *copy_int(void *data)
{
    int *val = 0;

    if (!data)
        return NULL;
    val = malloc(sizeof(int));
    if (!val)
        return NULL;
    *val = *(int *) data;
    return val;
}

static void *copy_uint(void *data)
{
    unsigned int *uval = 0;

    if (!data)
        return NULL;
    uval = malloc(sizeof(unsigned int));
    if (!uval)
        return NULL;
    *uval = *(unsigned int *) data;
    return uval;
}

static void *copy_float(void *data)
{
    double *fval = 0;

    if (!data)
        return NULL;
    fval = malloc(sizeof(double));
    if (!fval)
        return NULL;
    *fval = *(double *) data;
    return fval;
}

void *copy_data(void *data, column_type_t type)
{
    if (!data)
        return NULL;
    if (type == STRING)
        return strdup((char *) data);
    if (type == INT) {
        return copy_int(data);
    }
    if (type == UINT) {
        return copy_uint(data);
    }
    if (type == FLOAT) {
        return copy_float(data);
    }
    if (type == BOOL) {
        return copy_int(data);
    }
    return NULL;
}
