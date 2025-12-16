##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile for my_printf.
##

SRC = lib/pool/diucso.c \
      lib/pool/xfnz.c \
      lib/pool/e.c \
      lib/pool/e2.c \
      lib/pool/a.c \
      lib/pool/a2.c \
      lib/pool/w_diucso.c \
      lib/pool/w_xfa.c \
      lib/pool/w_nz.c \
      lib/pool/my_printf.c \
      lib/pool/functions.c \
      lib/trim1/function_setting_up.c \
      lib/windows.c \
      lib/shooting.c \
      lib/more_functions.c \
      my_hunter.c

OBJ = $(SRC:.c=.o)

NAME = libmy.a

all: $(NAME)

$(NAME): $(OBJ)
	ar rc $(NAME) $(OBJ)
	clang my_hunter.c -L. -lmy -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio -o my_hunter

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)
	rm my_hunter

re:     clean fclean all
