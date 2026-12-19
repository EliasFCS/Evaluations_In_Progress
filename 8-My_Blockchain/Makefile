NAME	= my_blockchain
CC	= gcc
CFLAGS	= -Wall -Wextra -Werror

SRCS	= main.c \
	  commands.c \
	  chain.c \
	  persistence.c \
	  util.c

OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

%.o: %.c blockchain.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re