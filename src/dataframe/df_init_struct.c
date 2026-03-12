/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-bscuddle-5
** File description:
** df_init_struct
*/

#include "dataframe.h"
#include "stdlib.h"
#include "string.h"

dataframe_t *df_init_structure(const char *separator)
{
    dataframe_t *df = malloc(sizeof(dataframe_t));

    if (!df)
        return NULL;
    if (separator) {
        df->separator = malloc(strlen(separator) + 1);
        if (!df->separator) {
            free(df);
            return NULL;
        }
        strcpy(df->separator, separator);
    } else {
        df->separator = NULL;
    }
    df->nb_rows = 0;
    df->nb_columns = 0;
    df->column_names = NULL;
    df->column_types = NULL;
    df->data = NULL;
    return df;
}
