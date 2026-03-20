/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_to_type convert bool
*/

#include "utils/utils.h"
#include <stdlib.h>
#include <strings.h>

static int string_to_bool_value(const char *value, int *out)
{
    if (!value || !out)
        return ERROR;
    if (is_bool_str(value)) {
        *out = (strcasecmp(value, "true") == 0);
        return SUCCESS;
    }
    if (!df_is_numeric_string(value))
        return ERROR;
    *out = (strtod(value, NULL) != 0.0);
    return SUCCESS;
}

static int bool_from_value(void *value, column_type_t type, int *out)
{
    if (!value || !out)
        return ERROR;
    switch (type) {
        case BOOL:
        case INT:
            *out = (*(int *) value != 0);
            return SUCCESS;
        case UINT:
            *out = (*(unsigned int *) value != 0);
            return SUCCESS;
        case FLOAT:
            *out = (*(double *) value != 0.0);
            return SUCCESS;
        case STRING:
            return string_to_bool_value((char *) value, out);
        default:
            return ERROR;
    }
}

void *df_convert_bool(void *value, column_type_t type)
{
    int bool_val = 0;
    int *result = NULL;

    if (bool_from_value(value, type, &bool_val) == ERROR)
        return NULL;
    result = malloc(sizeof(int));
    if (!result)
        return NULL;
    *result = bool_val;
    return result;
}
