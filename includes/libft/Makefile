CFILES = ft_isalpha.c ft_isdigit.c ft_isalnum.c ft_isascii.c ft_isprint.c \
	ft_strlen.c ft_memset.c ft_bzero.c ft_memcpy.c ft_memmove.c ft_strcmp.c\
	ft_strlcpy.c ft_strlcat.c ft_toupper.c ft_tolower.c ft_strchr.c \
	ft_strrchr.c ft_strncmp.c ft_memchr.c ft_memcmp.c ft_strnstr.c \
	ft_atoi.c ft_calloc.c ft_strdup.c ft_substr.c ft_strjoin.c \
	ft_strtrim.c ft_split.c ft_itoa.c ft_strmapi.c ft_striteri.c \
	ft_putchar_fd.c ft_putstr_fd.c ft_putendl_fd.c ft_putnbr_fd.c \
	ft_printf/ft_printf.c ft_printf/ft_printf_chr.c \
	ft_printf/ft_printf_hex.c ft_printf/ft_printf_nbr.c

BONUS_CFILES = ft_lstnew.c ft_lstadd_front.c ft_lstadd_back.c \
            ft_lstsize.c ft_lstlast.c ft_lstdelone.c ft_lstclear.c \
            ft_lstiter.c ft_lstmap.c

BONUS_OFILES = $(BONUS_CFILES:.c=.o)


OFILES = $(CFILES:.c=.o)

CFLAGS = -Wall -Werror -Wextra

NAME = libft.a

all: $(NAME)

$(NAME): $(OFILES)
	ar rcs $(NAME) $(OFILES)

%.o: %.c
	$(CC) $(CFLAGS) -I. -Ift_printf.c -c $< -o $@

bonus:
	make OFILES="$(OFILES) $(BONUS_OFILES)"

clean:
	rm -f $(OFILES) $(BONUS_OFILES)

fclean:  clean 
	rm -f $(NAME)

re: fclean all


.PHONY: all bonus clean fclean re
