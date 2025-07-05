NAME = parsing

CC = CC

CFLAGS = -Wall -Wextra -Werror -I../includes

SOURCES = reading_file.c ambient_light.c camera.c light.c \
		  sphere.c plane.c cylinder.c utils_parsing.c

$(NAME):
	$(CC) $(CFLAGS) -c $(SOURCES)

all:$(NAME)

clean:

flcean:clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re