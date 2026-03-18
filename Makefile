##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Makefile for cuddle project
##

CC = epiclang
CFLAGS = -Iinclude -W -Wall -Wextra
LDLIBS = -lm
AR = ar rcs
RM = rm -f

SAN_FLAGS ?=
SAN_FLAGS ?= -fsanitize=address,undefined,integer,bounds,null,shift,float-div-by-zero -fno-omit-frame-pointer -g

NAME = libcuddle.a

SRC = $(shell find src -name '*.c')
SRC_OBJ = $(SRC:.c=.o)

TESTS_SRCS = $(shell find tests -name '*.c')
TESTS_BIN = unit_tests
TESTS_CFLAGS = -lcriterion --coverage

all: $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(SRC_OBJ)
	$(AR) $(NAME) $(SRC_OBJ)

clean:
	$(RM) $(SRC_OBJ) *.gcda *.gcno *.gcov $(TESTS_BIN)

fclean: clean
	$(RM) $(NAME)

re: fclean all

$(TESTS_BIN): $(SRC) $(TESTS_SRCS)
	$(CC) -o $@ $^ $(TESTS_CFLAGS) $(CFLAGS) $(LDLIBS)

tests_run: $(TESTS_BIN)
	./$(TESTS_BIN)

test: re
	epiclang tests/main.c -o cuddle libcuddle.a -Iinclude $(LDLIBS)
	./cuddle

try:
	$(MAKE) re SAN_FLAGS="-fsanitize=address,undefined,integer,bounds,null,shift,float-div-by-zero -fno-omit-frame-pointer -g"
	$(CC) $(CFLAGS) $(SAN_FLAGS) tests/main.c -o cuddle libcuddle.a -Iinclude $(LDLIBS)
	ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 ./cuddle

.PHONY: all clean fclean re tests_run test try
