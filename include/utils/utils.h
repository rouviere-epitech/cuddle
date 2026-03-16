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
    bool (*sort_func)(void *value1, void *value2);
} sort_context_t;

#endif /* !UTILS_H_ */
