PROJDIR := $(CURDIR)
SOURCEDIR := $(PROJDIR)/Sources
INCDIR := $(PROJDIR)/Includes

NAME = fdf

MLX = libmlx.a

INCLUDES = $(addprefix -I,$(INCDIR))

SRCS := $(SOURCEDIR)/main.c			\
	$(SOURCEDIR)/parser.c			\
	$(SOURCEDIR)/get_next_line.c	\
	$(SOURCEDIR)/ft_utils.c			\
	$(SOURCEDIR)/utils.c			\
	$(SOURCEDIR)/init_data.c		\
	$(SOURCEDIR)/draw.c				\
	$(SOURCEDIR)/inputs.c
		
OBJS := ${SRCS:.c=.o}

DEPS = $(OBJS:.o=.d)

CC = cc

CFLAGS = -Wall -Werror -Wextra -g3

all: $(MLX) $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -Lminilibx-linux -lmlx -L/usr/lib -Iminilibx-linux -lXext -lX11 -lm -lz -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -I/usr/include -Iminilibx-linux -O3 -c $< -o $@

$(MLX):
	@make -sC ./minilibx-linux/

clean:
	@make -sC ./minilibx-linux/ clean
	$(RM) $(OBJS) $(DEPS)

fclean:	clean
	$(RM) $(NAME)

re:	fclean all

.PHONY: re clean fclean all
