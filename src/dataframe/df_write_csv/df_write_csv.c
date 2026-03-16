/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** write csv
*/

#include "dataframe.h"
#include "utils/utils.h"
#include <stdio.h>

static int write_data(FILE *fd, void *data, column_type_t type)
{
    if (!fd || !data || type == UNDEFINED)
        return ERROR;
    if (type == INT)
        if (fprintf(fd, "%d", *(int *) data) < 0)
            return ERROR;
    if (type == UINT)
        if (fprintf(fd, "%u", *(unsigned int *) data) < 0)
            return ERROR;
    if (type == FLOAT)
        if (fprintf(fd, "%f", *(double *) data) < 0)
            return ERROR;
    if (type == BOOL)
        if (fprintf(fd, "%s", *(int *) data ? "true" : "false") < 0)
            return ERROR;
    if (type == STRING)
        if (fprintf(fd, "%s", (char *) data) < 0)
            return ERROR;
    return SUCCESS;
}

static int print_separator(dataframe_t *dataframe, FILE *fd, int pos)
{
    char *separator = dataframe->separator ? dataframe->separator : ",";

    if (!dataframe || !fd)
        return ERROR;
    if (pos < dataframe->nb_columns - 1)
        if (fprintf(fd, "%s", separator) < 0)
            return ERROR;
    return SUCCESS;
}

static int header_loop(dataframe_t *dataframe, FILE *fd)
{
    if (!dataframe || !fd)
        return ERROR;
    for (int i = 0; i < dataframe->nb_columns; i++) {
        if (fprintf(fd, "%s", dataframe->column_names[i]) < 0)
            return ERROR;
        if (print_separator(dataframe, fd, i) == ERROR)
            return ERROR;
    }
    return SUCCESS;
}

static int print_data(dataframe_t *dataframe, FILE *fd, int pos)
{
    if (!dataframe || !fd)
        return ERROR;
    for (int y = 0; y < dataframe->nb_columns; y++) {
        if (write_data(fd, dataframe->data[pos][y],
                dataframe->column_types[y]) == ERROR)
            return ERROR;
        if (print_separator(dataframe, fd, y) == ERROR)
            return ERROR;
    }
    if (fprintf(fd, "\n") < 0)
        return ERROR;
    return SUCCESS;
}

static int data_loop(dataframe_t *dataframe, FILE *fd)
{
    if (!dataframe || !fd)
        return ERROR;
    for (int j = 0; j < dataframe->nb_rows; j++) {
        if (print_data(dataframe, fd, j) == ERROR)
            return ERROR;
    }
    return SUCCESS;
}

int df_write_csv(dataframe_t *dataframe, const char *filename)
{
    FILE *fd = 0;

    if (!dataframe || !filename)
        return ERROR;
    fd = fopen(filename, "w");
    if (!fd)
        return ERROR;
    if (header_loop(dataframe, fd) == ERROR)
        return ERROR;
    if (fprintf(fd, "\n") < 0)
        return ERROR;
    if (data_loop(dataframe, fd) == ERROR)
        return ERROR;
    fclose(fd);
    return SUCCESS;
}
