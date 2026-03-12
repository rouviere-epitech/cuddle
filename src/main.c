/*
** EPITECH PROJECT, 2026
** G-AIA-200-MPL-2-1-bscuddle-5
** File description:
** main
*/

#include "utils/utils.h"
#include "dataframe.h"
#include "unistd.h"
#include "stdio.h"

int main(void)
{
    dataframe_t *df = df_read_csv("tests/data.csv", ",");
    dataframe_shape_t shape = {0, 0};

    if (!df) {
        write(2, "Error: Could not read the CSV file.\n", 36);
        return ERROR;
    }
    df_info(df);
    write(1, "\n", 1);
    shape = df_shape(df);
    if (shape.nb_rows > 0 && shape.nb_columns > 0) {
        printf("Shape: %d rows, %d columns\n",
            shape.nb_rows, shape.nb_columns);
    }
    write(1, "\n", 1);
    df_display(df);
    df_free(df);
    return SUCCESS;
}
