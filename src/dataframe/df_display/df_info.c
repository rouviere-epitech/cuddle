/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-bscuddle-5
** File description:
** df_info
*/

#include "dataframe.h"
#include <stdio.h>

static void df_print_data_type(column_type_t type)
{
    switch (type) {
        case BOOL:
            printf("bool");
            break;
        case INT:
            printf("int");
            break;
        case UINT:
            printf("unsigned int");
            break;
        case FLOAT:
            printf("float");
            break;
        case STRING:
            printf("string");
            break;
        default:
            printf("unknown");
    }
}

void df_info(dataframe_t *dataframe)
{
    if (!dataframe)
        return;
    printf("%d columns:\n", dataframe->nb_columns);
    for (int i = 0; i < dataframe->nb_columns; i++) {
        printf("- %s: ", dataframe->column_names[i]);
        df_print_data_type(dataframe->column_types[i]);
        printf("\n");
    }
}
