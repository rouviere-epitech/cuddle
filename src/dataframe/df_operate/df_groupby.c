/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_groupby
*/

#include "dataframe.h"
#include <stddef.h>

dataframe_t *df_groupby(dataframe_t *dataframe, const char *aggregate_by,
    const char **to_aggregate, void *(*agg_func)(void **values, int nb_values))
{
    (void)dataframe;
    (void)aggregate_by;
    (void)to_aggregate;
    (void)agg_func;
    return NULL;
}
