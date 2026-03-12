##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Makefile for the cuddle project
##
CC = epiclang
CFLAGS = -W -Wall -Wextra -Iinclude -g3

NAME = cuddle
SRC = $(shell find src -name "*.c")
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) -o $@ $(OBJ) -lm

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re:	fclean all

%.o: %.c $(HEADERS)
	$(CC) -c $(CFLAGS) $< -o $@

.PHONY: all clean fclean re
