/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_to_type convert dispatch
*/

#include "utils/utils.h"
#include <stddef.h>

void *df_convert_value(void *value, column_type_t type,
    column_type_t downcast)
{
    if (!value)
        return NULL;
    if (type == downcast)
        return copy_data(value, type);
    switch (downcast) {
        case BOOL:
            return df_convert_bool(value, type);
        case INT:
            return df_convert_int(value, type);
        case UINT:
            return df_convert_uint(value, type);
        case FLOAT:
            return df_convert_float(value, type);
        case STRING:
            return df_convert_string(value, type);
        default:
            return NULL;
    }
}
