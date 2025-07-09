NAME = parsing

CC = cc

CFLAGS = -Wall -Wextra -Werror -I../../includes -I../../Minilibx -I$(LIBFT) -g

VAL_FLAGS =	-s								\
			--leak-check=full				\
			--track-origins=yes				\
			--show-reachable=yes			\
			--show-leak-kinds=all			\
			--track-fds=yes					\
			--trace-children=yes

LIBFT =	../../Libft

LIBFTAR = ../../Libft/libft.a

MLX_FLAGS = -L../../Minilibx -lmlx -lXext -lX11 -lm

SOURCES = main_parsing.c ambient_light.c camera.c control_conversion.c \
		cylinder.c error_mess.c light.c parsing.c plane.c print_scene.c \
		reading_file.c sphere.c utils.c ../cleanup/cleanup.c \
		../cleanup/expand_clean.c ../errors/error_management.c

$(NAME):
	make -C $(LIBFT)
	$(CC) $(CFLAGS) $(SOURCES) $(LIBFTAR) $(MLX_FLAGS) -o $(NAME)

all:$(NAME)

run:re clean
	./parsing cacca.rt

gdb:re clean
	gdb --args ./parsing cacca.rt

val:re clean
	valgrind $(VAL_FLAGS) ./parsing cacca.rt
clean:
	make clean -C $(LIBFT)

fclean:clean
	make fclean -C $(LIBFT)
	rm -f $(NAME)

re: fclean all
	make re -C $(LIBFT)


.PHONY: all clean fclean re