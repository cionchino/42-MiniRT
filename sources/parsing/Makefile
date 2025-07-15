NAME = parsing

CC = cc

FILE = cacca.rt
#MLX ------------------
MLX = ../../Minilibx/libmlx.a

MLX_PATH = ../../Minilibx/

MLX_FLAGS = -L../../Minilibx -lmlx -lXext -lX11 -lm

#-----------------------------
CFLAGS = -Wall -Wextra -Werror -I../../includes -I../../Minilibx -I$(LIBFT) -g

VAL_FLAGS =	-s								\
			--leak-check=full				\
			--track-origins=yes				\
			--show-reachable=yes			\
			--show-leak-kinds=all			\
			--track-fds=yes					\
			--trace-children=yes

LIBFT =	../../Libft

LIBFTAR = ../../Libft/mathlibft.a

OBJ = $(SOURCES:.c=.o)

SOURCES = main_parsing.c ambient_light.c camera.c control_conversion.c \
		cylinder.c error_mess.c light.c parsing.c plane.c print_scene.c \
		reading_file.c sphere.c utils.c ../cleanup/cleanup.c \
		../cleanup/expand_clean.c ../errors/error_management.c \
		draw_cylinder.c ../mlx/colors_management.c

$(NAME): $(OBJ) 
	make math -C $(LIBFT)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFTAR) $(MLX_FLAGS) -o $(NAME)


all:$(NAME)



#start the program 
run:
	./$(NAME) $(FILE)

mlx: $(NAME)
	make -C $(MLX_PATH)

	./$(NAME) $(FILE)

rerun:re clean
	./$(NAME) $(FILE)

gdb:
	gdb --args ./$(NAME) $(FILE)

val:
	valgrind $(VAL_FLAGS) ./$(NAME) $(FILE)

.PHONY: run rerun gdb val

#-----------------------------------------------
clean:
	make clean -C $(LIBFT)
#	make clean -C $(MLX_PATH)

fclean:clean
	make fclean -C $(LIBFT)
#	make fclean -C $(MLX_PATH)
	rm -f $(NAME)

re: fclean all
#	make re -C $(MLX_PATH)
	make re -C $(LIBFT)


.PHONY: all clean fclean re