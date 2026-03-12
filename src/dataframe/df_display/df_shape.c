/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-bscuddle-5
** File description:
** df_shape
*/

#include "dataframe.h"

dataframe_shape_t df_shape(dataframe_t *dataframe)
{
    if (!dataframe)
        return (dataframe_shape_t){0, 0};
    return (dataframe_shape_t){dataframe->nb_rows, dataframe->nb_columns};
}
