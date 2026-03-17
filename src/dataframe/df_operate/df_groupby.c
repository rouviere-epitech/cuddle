/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-cuddle-4
** File description:
** df_groupby
*/

#include "dataframe.h"
#include <stdlib.h>
#include <string.h>

static int is_m(void *a, void *b, column_type_t t)
{
    if (!a || !b)
        return a == b;
    if (t == STRING)
        return strcmp(a, b) == 0;
    if (t == INT)
        return *(int *)a == *(int *)b;
    if (t == UINT)
        return *(unsigned int *)a == *(unsigned int *)b;
    if (t == FLOAT)
        return *(float *)a == *(float *)b;
    return 0;
}

static void *d_a(dataframe_t *d, int c, void **a)
{
    void *r;
    int k = 0;
    int c1 = 0;
    void **v = malloc(sizeof(void *) * d->nb_rows);

    for (; strcmp(d->column_names[c1], (const char *)a[2]); c1++);
    for (int i = 0; i < d->nb_rows; i++) {
        if (is_m(d->data[i][c], a[0], d->column_types[c])) {
            v[k] = d->data[i][c1];
            k++;
        }
    }
    r = ((void *(*)(void **, int))a[1])(v, k);
    free(v);
    return r;
}

static int i_h(dataframe_t *g, dataframe_t *d, const char *a, const char **t)
{
    int c = 0;
    int k = 0;

    for (; t[c]; c++);
    g->nb_columns = c + 1;
    g->column_names = calloc(c + 2, sizeof(char *));
    g->column_types = calloc(c + 2, sizeof(column_type_t));
    if (!g->column_names || !g->column_types)
        return 0;
    for (; strcmp(d->column_names[k], a); k++);
    g->column_names[0] = strdup(a);
    g->column_types[0] = d->column_types[k];
    for (int j = 0; t[j]; j++) {
        g->column_names[j + 1] = strdup(t[j]);
        for (k = 0; strcmp(d->column_names[k], t[j]); k++);
        g->column_types[j + 1] = d->column_types[k];
    }
    return 1;
}

static int a_d(dataframe_t *g, dataframe_t *d, void **a, const char **t)
{
    int c = 0;
    void **u = a[0];

    for (; strcmp(d->column_names[c], g->column_names[0]); c++);
    g->data = calloc(g->nb_rows + 1, sizeof(void *));
    if (!g->data)
        return 0;
    for (int i = 0; i < g->nb_rows; i++) {
        g->data[i] = calloc(g->nb_columns, sizeof(void *));
        if (!g->data[i])
            return 0;
        g->data[i][0] = u[i];
        for (int j = 0; j < g->nb_columns - 1; j++) {
            a[0] = u[i];
            a[2] = (void *)t[j];
            g->data[i][j + 1] = d_a(d, c, a);
        }
    }
    return 1;
}

dataframe_t *df_groupby(dataframe_t *dataframe, const char *aggregate_by,
    const char **to_aggregate, void *(*agg_func)(void **values, int nb_values))
{
    dataframe_t *g = dataframe && aggregate_by && to_aggregate && agg_func ?
        df_init_structure(dataframe->separator) : NULL;
    void **u = g ? df_get_unique_values(dataframe, aggregate_by) : NULL;
    void *arr[3] = {u, agg_func, NULL};

    if (!u) {
        if (g)
            df_free(g);
        return NULL;
    }
    for (; u[g->nb_rows]; g->nb_rows++);
    if (i_h(g, dataframe, aggregate_by, to_aggregate) &&
        a_d(g, dataframe, arr, to_aggregate)) {
        free(u);
        return g;
    }
    df_free(g);
    free(u);
    return NULL;
}
