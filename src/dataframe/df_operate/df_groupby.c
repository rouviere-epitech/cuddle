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
    dataframe_t *grouped = NULL;

    if (!dataframe || !aggregate_by || !to_aggregate || !agg_func)
        return NULL;
    grouped = df_init_structure(dataframe->separator);
    if (!grouped)
        return NULL;
    return grouped;
}
