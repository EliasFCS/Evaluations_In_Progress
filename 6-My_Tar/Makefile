NAME	= my_tar
CC	= gcc
CFLAGS	= -Wall -Wextra -Werror -std=c11

SRCS	= main.c \
	  header.c \
	  archive_io.c \
	  ops_create.c \
	  ops_extract.c

OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

%.o: %.c my_tar.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re