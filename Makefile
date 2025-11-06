NAME = minishell

CC = cc

CFLAGS = -Wall -Wextra -Werror

READLINE = $(shell brew --prefix readline)/lib
CPPFLAGS = -I$(shell brew --prefix readline)/include

HEADER = minishell.h

SRC = parsing/utils.c \
      parsing/tokenizer.c \
      parsing/lst_utils.c \
      parsing/build_commands.c \
      parsing/add_args_cmd.c \
      parsing/handle_redirection.c \
      parsing/check_syntax.c \
      parsing/ft_expanding.c\
      parsing/expand_tokens.c \
      parsing/expand_token_part.c \
      parsing/split_and_retoken.c \
      execution/check_path.c \
      execution/execve_commands.c \
      execution/g_c.c \
      execution/status_exit.c \
      parsing/minishell.c \
      execution/utilis_1.c \
      execution/utilis_2.c \
      execution/utilis_3.c \
      execution/gc_fds.c \
      execution/write_error.c \
      builtins/echo.c \
      builtins/cd.c \
      builtins/pwd.c \
      builtins/exit.c \
      builtins/export.c \
      builtins/unset.c \
      builtins/env.c \
      builtins/utilis_export.c \
      builtins/builtins.c

OBJ = $(SRC:.c=.o)

all: $(NAME)


$(NAME): $(OBJ) $(HEADER)
	$(CC) $(CFLAGS) $(OBJ) -L$(READLINE) -lreadline -lhistory -o $(NAME)


%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@


clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: clean