/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-bscuddle-5
** File description:
** df_read_csv
*/

#include "utils/utils.h"
#include "dataframe.h"
#include "string.h"
#include "stdlib.h"
#include "stdbool.h"
#include <stdio.h>

static int df_add_column_name(dataframe_t *df, char *token)
{
    char **new_names = NULL;

    new_names = realloc(df->column_names,
        sizeof(char *) * (df->nb_columns + 1));
    if (!new_names)
        return ERROR;
    df->column_names = new_names;
    df->column_names[df->nb_columns] = strdup(token);
    if (!df->column_names[df->nb_columns])
        return ERROR;
    df->nb_columns += 1;
    return SUCCESS;
}

static int df_init_column_types(dataframe_t *df)
{
    if (!df->nb_columns)
        return ERROR;
    df->column_types = malloc(sizeof(column_type_t) * df->nb_columns);
    if (!df->column_types)
        return ERROR;
    for (int i = 0; i < df->nb_columns; i++)
        df->column_types[i] = STRING;
    return SUCCESS;
}

static int df_parse_header(dataframe_t *df, char *line, const char *sep)
{
    char *parsed_line = line;
    char *token = strsep(&parsed_line, sep);

    while (token != NULL) {
        if (df_add_column_name(df, token) == ERROR)
            return ERROR;
        token = strsep(&parsed_line, sep);
    }
    if (df_init_column_types(df) == ERROR)
        return ERROR;
    return SUCCESS;
}

static int clean_row_error(dataframe_t *df, int column)
{
    for (int i = 0; i < column; i++)
        free(df->data[df->nb_rows][i]);
    free(df->data[df->nb_rows]);
    return ERROR;
}

static int df_parse_row(dataframe_t *df, char *line, const char *sep,
    int column)
{
    void ***new_data = NULL;
    char *p_line = line;
    char *token = NULL;

    new_data = realloc(df->data, sizeof(void **) * (df->nb_rows + 1));
    if (!new_data)
        return ERROR;
    df->data = new_data;
    df->data[df->nb_rows] = calloc(df->nb_columns, sizeof(void *));
    if (!df->data[df->nb_rows])
        return ERROR;
    for (token = strsep(&p_line, sep); token && column < df->nb_columns;
        column++) {
        df->data[df->nb_rows][column] = strdup(token);
        if (!df->data[df->nb_rows][column])
            return clean_row_error(df, column);
        token = strsep(&p_line, sep);
    }
    return SUCCESS;
}

static int df_parse_rows(dataframe_t *df, FILE *file, const char *sep)
{
    char line[1024];
    int column = 0;

    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0')
            continue;
        if (df_parse_row(df, line, sep, 0) != SUCCESS)
            return ERROR;
        df->nb_rows += 1;
    }
    (void) column;
    return SUCCESS;
}

dataframe_t *df_get_csv_data(dataframe_t *df, FILE *file, const char *separator)
{
    char line[1024];
    const char *sep = separator ? separator : ",";

    if (!df || !file)
        return NULL;
    if (!fgets(line, sizeof(line), file))
        return df;
    line[strcspn(line, "\r\n")] = '\0';
    if (df_parse_header(df, line, sep) != SUCCESS)
        return NULL;
    if (df_parse_rows(df, file, sep) != SUCCESS)
        return NULL;
    if (df_analyze_types(df) != SUCCESS)
        return NULL;
    return df;
}

dataframe_t *df_read_csv(const char *filename, const char *separator)
{
    FILE *file = fopen(filename, "r");
    dataframe_t *df= NULL;

    if (!file)
        return NULL;
    df = df_init_structure(separator);
    if (!df) {
        fclose(file);
        return NULL;
    }
    if (!df_get_csv_data(df, file, separator)) {
        df_free(df);
        fclose(file);
        return NULL;
    }
    fclose(file);
    return df;
}
