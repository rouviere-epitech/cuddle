/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_to_type checks
*/

#include "utils/utils.h"
#include <limits.h>

int df_is_numeric_string(const char *value)
{
    if (!value)
        return 0;
    return is_int_str(value) || is_uint_str(value) || is_float_str(value);
}

static int can_convert_bool_impl(void *val, column_type_t type)
{
    if (type != STRING)
        return SUCCESS;
    return (is_bool_str((char *) val) || df_is_numeric_string((char *) val))
        ? SUCCESS : ERROR;
}

static int can_convert_int_impl(void *val, column_type_t type)
{
    double numeric = 0.0;

    if (type == STRING)
        return is_int_str((char *) val) ? SUCCESS : ERROR;
    if (type == UINT)
        return (*(unsigned int *) val <= INT_MAX) ? SUCCESS : ERROR;
    if (type == FLOAT) {
        numeric = *(double *) val;
        return (numeric >= INT_MIN && numeric <= INT_MAX)
            ? SUCCESS : ERROR;
    }
    return SUCCESS;
}

static int can_convert_uint_impl(void *val, column_type_t type)
{
    double numeric = 0.0;

    if (type == STRING)
        return is_uint_str((char *) val) ? SUCCESS : ERROR;
    if (type == INT)
        return (*(int *) val >= 0) ? SUCCESS : ERROR;
    if (type == FLOAT) {
        numeric = *(double *) val;
        return (numeric >= 0.0 && numeric <= (double) UINT_MAX)
            ? SUCCESS : ERROR;
    }
    return SUCCESS;
}

static int can_convert_float_impl(void *val, column_type_t type)
{
    if (type != STRING)
        return SUCCESS;
    return (is_float_str((char *) val) || is_int_str((char *) val) ||
        is_uint_str((char *) val)) ? SUCCESS : ERROR;
}

int df_can_convert_value(void *val, column_type_t type,
    column_type_t downcast)
{
    if (!val || type == UNDEFINED || downcast == UNDEFINED)
        return ERROR;
    if (type == downcast || downcast == STRING)
        return SUCCESS;
    if (downcast == BOOL)
        return can_convert_bool_impl(val, type);
    if (downcast == INT)
        return can_convert_int_impl(val, type);
    if (downcast == UINT)
        return can_convert_uint_impl(val, type);
    if (downcast == FLOAT)
        return can_convert_float_impl(val, type);
    return ERROR;
}
