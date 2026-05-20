##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Makefile for my_world
##

CC = epiclang 

SRC		=	src/main.c\
			src/map.c\
			src/game_loop.c\
			src/create_map.c\
			src/init.c\
			src/handle_event.c\
			src/button.c\
			src/menu.c\
			src/select_point.c\
			src/init_button.c\
			src/destroy_game.c

OBJ	=	$(SRC:.c=.o)

NAME = my_world

CPPFLAGS = -I./build

CFLAGS = -Wall -Wextra -g

LDFLAGS	=	-lcsfml-graphics -lcsfml-window -lcsfml-system -Wall -Wextra -lcsfml-audio -lm

all:	$(NAME)

$(NAME): $(OBJ)
	@epiclang $(SRC) $(CFLAGS) -o $(NAME) $(LDFLAGS)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re:	fclean all

auteur:
	echo $(USER) > auteur