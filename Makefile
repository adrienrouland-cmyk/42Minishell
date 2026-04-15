CFLAGS= -Wall -Wextra -Werror
LDFLAGS= -lreadline

CFILES = $(wildcard srcs/*.c) $(wildcard srcs/env/*.c) $(wildcard srcs/signals/*.c)  $(wildcard srcs/free/*.c) \
	$(wildcard srcs/main_utils/*.c)  $(wildcard srcs/parsing/*.c) $(wildcard srcs/parsing/lexer/*.c) $(wildcard srcs/built_in/*.c)\
	$(wildcard srcs/expand/*.c) $(wildcard srcs/expand/wildcards/*.c) \
	 $(wildcard srcs/exec/*.c) $(wildcard srcs/exec/heredoc/*.c) \
	 $(wildcard srcs/parsing/check_syntax/*.c)

CFILES_BONUS = $(wildcard srcs/*.c) $(wildcard srcs/env/*.c) $(wildcard srcs/signals/*.c)  $(wildcard srcs/free/*.c) \
	$(wildcard srcs/main_utils/*.c)  $(wildcard srcs/parsing/*.c) $(wildcard srcs/parsing/lexer/*.c) $(wildcard srcs/built_in/*.c)\
	$(wildcard srcs/expand/*.c) $(wildcard srcs/expand/wildcards/*.c) \
	 $(wildcard srcs/exec/*.c) $(wildcard srcs/exec/heredoc/*.c) \
	 $(wildcard srcs/parsing/check_syntax/*.c)

OFILES = $(CFILES:.c=.o)

OFILES_BONUS = $(CFILES_BONUS:.c=.o)

LIBFT_DIR = includes/libft

LIBFT = $(LIBFT_DIR)/libft.a

NAME = minishell

NAME_BONUS = minishell_bonus

all : $(NAME)

$(NAME) : $(OFILES) $(LIBFT)
	$(CC) $(CFLAGS) $(OFILES) $(LIBFT) $(LDFLAGS) -o $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)


bonus : $(NAME_BONUS)

$(NAME_BONUS) : $(OFILES_BONUS) $(LIBFT)
	$(CC) $(CFLAGS) $(OFILES_BONUS) $(LIBFT) $(LDFLAGS) -o $(NAME_BONUS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OFILES)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	rm -f $(NAME_BONUS)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re