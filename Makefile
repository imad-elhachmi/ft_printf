NAME	= libftprintf.a
CC		= cc
CFLAGS	= -Wall -Wextra -Werror
AR		= ar rcs

FUNCTS	= ft_putchar.c \
		  ft_puthex.c \
		  ft_putnbr.c \
		  ft_putptr.c \
		  ft_putstr.c \
		  ft_putunsnbr.c \
		  ft_printf.c

OBJS	= $(FUNCTS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(AR) $(NAME) $(OBJS)

%.o: %.c ft_printf.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: clean