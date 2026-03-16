/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-bscuddle-5
** File description:
** dataframe
*/

#ifndef DATAFRAME_H_
    #define DATAFRAME_H_
    #include <stdbool.h>

typedef enum {
    BOOL,
    INT,
    UINT,
    FLOAT,
    STRING,
    UNDEFINED
} column_type_t;

typedef struct dataframe_s {
    int nb_rows;
    int nb_columns;
    char **column_names;
    column_type_t *column_types;
    void ***data;
    char *separator;
} dataframe_t;

typedef struct dataframe_shape_s {
    int nb_rows;
    int nb_columns;
} dataframe_shape_t;


int df_display(dataframe_t *df);
void df_info(dataframe_t *dataframe);
dataframe_t *df_head(dataframe_t *dataframe, int nb_rows);
dataframe_shape_t df_shape(dataframe_t *dataframe);

dataframe_t *df_sort(dataframe_t *dataframe,
    const char *column,
    bool (*sort_func)(void *value1, void *value2));

int df_convert_data(dataframe_t *df);
int df_analyze_types(dataframe_t *df);
dataframe_t *df_read_csv(const char *filename, const char *separator);

void df_free(dataframe_t *df);
dataframe_t *df_init_structure(const char *separator);

void *copy_data(void *data, column_type_t type);
void *df_get_value(dataframe_t *dataframe, int row, const char *column);
void **df_get_values(dataframe_t *dataframe, const char *column);
void **df_get_unique_values(dataframe_t *dataframe, const char *column);

int df_write_csv(dataframe_t *dataframe, const char *filename);
#endif /* !DATAFRAME_H_ */
