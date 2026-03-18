/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-bscuddle-5
** File description:
** dataframe
*/

#ifndef DATAFRAME_H_
    #define DATAFRAME_H_
    #include <stdbool.h>

typedef enum { BOOL, INT, UINT, FLOAT, STRING, UNDEFINED } column_type_t;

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

int is_type(column_type_t type);
int count(dataframe_t *dataframe, int column_index);
int min_int(dataframe_t *dataframe, int column_index);
int max_int(dataframe_t *dataframe, int column_index);
int sum_int(dataframe_t *dataframe, int column_index);
double mean_int(dataframe_t *dataframe, int column_index);
double std_int(dataframe_t *dataframe, int column_index);
double
get_first_value_float(dataframe_t *dataframe, int column_index, int *found);
int get_first_value_int(dataframe_t *dataframe, int column_index, int *found);
unsigned int
get_first_value_uint(dataframe_t *dataframe, int column_index, int *found);
unsigned int
get_first_value_uint(dataframe_t *dataframe, int column_index, int *found);
unsigned int min_uint(dataframe_t *dataframe, int column_index);
unsigned int max_uint(dataframe_t *dataframe, int column_index);
unsigned int sum_uint(dataframe_t *dataframe, int column_index);
double mean_uint(dataframe_t *dataframe, int column_index);
double std_uint(dataframe_t *dataframe, int column_index);
double
get_first_value_float(dataframe_t *dataframe, int column_index, int *found);
double min_float(dataframe_t *dataframe, int column_index);
double max_float(dataframe_t *dataframe, int column_index);
double sum_float(dataframe_t *dataframe, int column_index);
double mean_float(dataframe_t *dataframe, int column_index);
double std_float(dataframe_t *dataframe, int column_index);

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
dataframe_t *df_tail(dataframe_t *dataframe, int nb_rows);
void df_describe(dataframe_t *dataframe);
dataframe_t *df_filter(dataframe_t *dataframe,
    const char *column,
    bool (*filter_func)(void *value));
dataframe_t *df_groupby(dataframe_t *dataframe,
    const char *aggregate_by,
    const char **to_aggregate,
    void *(*agg_func)(void **values, int nb_values));
dataframe_t *df_apply(dataframe_t *dataframe,
    const char *column,
    void *(*apply_func)(void *value));
dataframe_t *
df_to_type(dataframe_t *dataframe, const char *column, column_type_t downcast);

#endif /* !DATAFRAME_H_ */
