/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_to_type convert string
*/

#include "utils/utils.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

static int formatted_length(const char *fmt, va_list args)
{
    int len = vsnprintf(NULL, 0, fmt, args);

    return (len < 0) ? -1 : len;
}

static char *write_formatted(const char *fmt, va_list args, int len)
{
    char *buffer = malloc((size_t) len + 1);

    if (!buffer)
        return NULL;
    if (vsnprintf(buffer, (size_t) len + 1, fmt, args) < 0) {
        free(buffer);
        return NULL;
    }
    return buffer;
}

static char *dup_formatted(const char *fmt, ...)
{
    va_list args;
    va_list copy;
    int len = 0;
    char *buffer = NULL;

    if (!fmt)
        return NULL;
    va_start(args, fmt);
    va_copy(copy, args);
    len = formatted_length(fmt, copy);
    va_end(copy);
    if (len >= 0)
        buffer = write_formatted(fmt, args, len);
    va_end(args);
    return buffer;
}

void *df_convert_string(void *value, column_type_t type)
{
    if (!value)
        return NULL;
    switch (type) {
        case STRING:
            return copy_data(value, STRING);
        case BOOL:
            return dup_formatted("%s",
                (*(int *) value != 0) ? "true" : "false");
        case INT:
            return dup_formatted("%d", *(int *) value);
        case UINT:
            return dup_formatted("%u", *(unsigned int *) value);
        case FLOAT:
            return dup_formatted("%f", *(double *) value);
        default:
            return NULL;
    }
}
