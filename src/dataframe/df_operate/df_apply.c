/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_apply
*/

#include "dataframe.h"
#include <stddef.h>

dataframe_t *df_apply(dataframe_t *dataframe, const char *column,
    void *(*apply_func)(void *value))
{
    (void)dataframe;
    (void)column;
    (void)apply_func;
    return NULL;
}
