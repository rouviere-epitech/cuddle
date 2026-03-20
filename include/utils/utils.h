/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-bscuddle-5
** File description:
** utils
*/

#ifndef UTILS_H_
    #define UTILS_H_

    #define SUCCESS 0
    #define ERROR 84

    #include "dataframe.h"
    #include <stdbool.h>
typedef struct sort_context_t {
    int *indices;
    dataframe_t *dataframe;
    int col_index;
    bool (*sort_func)(void *, void *);
} sort_context_t;

typedef struct apply_t {
    dataframe_t *dataframe;
    dataframe_t *new_data;
    int index;
    void *(*apply_func)(void *value);
} apply_t;

typedef struct to_type_t {
    dataframe_t *dataframe;
    dataframe_t *new_data;
    int index;
    column_type_t downcast;
} to_type_t;

typedef struct describe_stats_s {
    bool has_data;
    int count;
    double mean;
    double std;
    double min;
    double max;
} describe_stats_t;

typedef struct groupby_context_s {
    dataframe_t *frame;
    dataframe_t *grouped;
    const char *aggregate_by;
    const char **targets;
    int value_count;
    int group_index;
    int *value_indexes;
    void **unique_values;
    int unique_count;
    void *(*agg_func)(void **values, int nb_values);
} groupby_context_t;

void df_quicksort_internal(int low, int high, sort_context_t *context);
int copy_columns_internal(dataframe_t *new_df, dataframe_t *df,
    sort_context_t *ctx);
dataframe_t *df_copy_sorted_internal(dataframe_t *df, sort_context_t *ctx);
void *copy_value(void *src, column_type_t type);

int get_index(dataframe_t *dataframe, const char *column);

int is_bool_str(const char *s);
int is_int_str(const char *s);
int is_float_str(const char *s);
int is_uint_str(const char *s);

int df_is_numeric_string(const char *value);
int df_can_convert_value(void *value, column_type_t type,
    column_type_t downcast);
void *df_convert_bool(void *value, column_type_t type);
void *df_convert_int(void *value, column_type_t type);
void *df_convert_uint(void *value, column_type_t type);
void *df_convert_float(void *value, column_type_t type);
void *df_convert_string(void *value, column_type_t type);
void *df_convert_value(void *value, column_type_t type,
    column_type_t downcast);

#endif /* !UTILS_H_ */
