/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_groupby
*/

#include "dataframe.h"
#include "utils/utils.h"
#include <stdlib.h>
#include <string.h>

static int is_match(void *first, void *second, column_type_t type)
{
    if (!first || !second)
        return first == second;
    switch (type) {
        case STRING:
            return strcmp((char *) first, (char *) second) == 0;
        case INT:
            return *(int *) first == *(int *) second;
        case UINT:
            return *(unsigned int *) first == *(unsigned int *) second;
        case FLOAT:
            return *(double *) first == *(double *) second;
        case BOOL:
            return *(int *) first == *(int *) second;
        default:
            return 0;
    }
}

static int count_null_terminated(const void *const *array)
{
    int count = 0;

    if (!array)
        return 0;
    while (array[count])
        count++;
    return count;
}

static void cleanup_context(groupby_context_t *ctx, int keep_grouped)
{
    if (!ctx)
        return;
    if (ctx->value_indexes) {
        free(ctx->value_indexes);
        ctx->value_indexes = NULL;
    }
    if (ctx->unique_values) {
        for (int i = 0; i < ctx->unique_count; i++)
            free(ctx->unique_values[i]);
        free(ctx->unique_values);
        ctx->unique_values = NULL;
    }
    if (!keep_grouped && ctx->grouped) {
        df_free(ctx->grouped);
        ctx->grouped = NULL;
    }
}

static int prepare_indexes(groupby_context_t *ctx)
{
    int idx = 0;
    const void *const *targets = (const void *const *) ctx->targets;

    ctx->value_count = count_null_terminated(targets);
    if (ctx->value_count <= 0)
        return ERROR;
    ctx->group_index = get_index(ctx->frame, ctx->aggregate_by);
    if (ctx->group_index < 0)
        return ERROR;
    ctx->value_indexes = malloc(sizeof(int) * ctx->value_count);
    if (!ctx->value_indexes)
        return ERROR;
    for (int i = 0; i < ctx->value_count; i++) {
        idx = get_index(ctx->frame, ctx->targets[i]);
        if (idx < 0)
            return ERROR;
        ctx->value_indexes[i] = idx;
    }
    return SUCCESS;
}

static int setup_unique_values(groupby_context_t *ctx)
{
    const void *const *values = NULL;

    if (!ctx || !ctx->frame || !ctx->aggregate_by)
        return ERROR;
    ctx->grouped = df_init_structure(ctx->frame->separator);
    if (!ctx->grouped)
        return ERROR;
    ctx->unique_values = df_get_unique_values(ctx->frame, ctx->aggregate_by);
    if (!ctx->unique_values)
        return ERROR;
    values = (const void *const *) ctx->unique_values;
    ctx->unique_count = count_null_terminated(values);
    ctx->grouped->nb_rows = ctx->unique_count;
    return SUCCESS;
}

static int build_grouped_columns(groupby_context_t *ctx)
{
    int cols = ctx->value_count + 1;

    ctx->grouped->nb_columns = cols;
    ctx->grouped->column_names = calloc(cols + 1, sizeof(char *));
    ctx->grouped->column_types = malloc(sizeof(column_type_t) * cols);
    if (!ctx->grouped->column_names || !ctx->grouped->column_types)
        return ERROR;
    ctx->grouped->column_names[0] = strdup(ctx->aggregate_by);
    if (!ctx->grouped->column_names[0])
        return ERROR;
    ctx->grouped->column_types[0] = ctx->frame->column_types[ctx->group_index];
    for (int i = 0; i < ctx->value_count; i++) {
        ctx->grouped->column_names[i + 1] = strdup(ctx->targets[i]);
        if (!ctx->grouped->column_names[i + 1])
            return ERROR;
        ctx->grouped->column_types[i + 1] =
            ctx->frame->column_types[ctx->value_indexes[i]];
    }
    return SUCCESS;
}

static void *aggregate_column(groupby_context_t *ctx, void *group_value,
    int value_index)
{
    int size = ctx->frame->nb_rows > 0 ? ctx->frame->nb_rows : 1;
    void **buffer = calloc(size, sizeof(void *));
    column_type_t type = ctx->frame->column_types[ctx->group_index];
    int count = 0;
    void *result = NULL;

    if (!buffer)
        return NULL;
    for (int i = 0; i < ctx->frame->nb_rows; i++) {
        if (is_match(ctx->frame->data[i][ctx->group_index], group_value,
                type)) {
            buffer[count] = ctx->frame->data[i][value_index];
            count++;
        }
    }
    result = ctx->agg_func(buffer, count);
    free(buffer);
    return result;
}

static int fill_grouped_row(groupby_context_t *ctx, int row)
{
    if (!ctx || !ctx->grouped || row < 0 || row >= ctx->grouped->nb_rows)
        return ERROR;
    ctx->grouped->data[row] = calloc(ctx->grouped->nb_columns,
        sizeof(void *));
    if (!ctx->grouped->data[row])
        return ERROR;
    ctx->grouped->data[row][0] = ctx->unique_values[row];
    ctx->unique_values[row] = NULL;
    for (int col = 0; col < ctx->value_count; col++) {
        ctx->grouped->data[row][col + 1] = aggregate_column(ctx,
            ctx->grouped->data[row][0], ctx->value_indexes[col]);
        if (!ctx->grouped->data[row][col + 1])
            return ERROR;
    }
    return SUCCESS;
}

static int fill_grouped_rows(groupby_context_t *ctx)
{
    if (!ctx || !ctx->grouped)
        return ERROR;
    if (ctx->grouped->nb_rows == 0)
        return SUCCESS;
    ctx->grouped->data = calloc(ctx->grouped->nb_rows, sizeof(void **));
    if (!ctx->grouped->data)
        return ERROR;
    for (int row = 0; row < ctx->grouped->nb_rows; row++) {
        if (fill_grouped_row(ctx, row) == ERROR)
            return ERROR;
    }
    return SUCCESS;
}

dataframe_t *df_groupby(dataframe_t *dataframe, const char *aggregate_by,
    const char **to_aggregate, void *(*agg_func)(void **values, int nb_values))
{
    groupby_context_t ctx = {0};

    if (!dataframe || !aggregate_by || !to_aggregate || !agg_func)
        return NULL;
    ctx.frame = dataframe;
    ctx.aggregate_by = aggregate_by;
    ctx.targets = to_aggregate;
    ctx.agg_func = agg_func;
    if (prepare_indexes(&ctx) == ERROR ||
        setup_unique_values(&ctx) == ERROR ||
        build_grouped_columns(&ctx) == ERROR ||
        fill_grouped_rows(&ctx) == ERROR) {
        cleanup_context(&ctx, 0);
        return NULL;
    }
    cleanup_context(&ctx, 1);
    return ctx.grouped;
}
