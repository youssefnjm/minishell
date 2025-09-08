NAME=minishell

LSRC=libft/ft_strlen.c \
	libft/ft_calloc.c \
	libft/ft_strdup.c \
	libft/ft_strncmp.c \
	libft/ft_strjoin.c \
	libft/ft_strlcpy.c \
	libft/ft_substr.c \
	libft/ft_strtrim.c \
	libft/ft_split.c \
	libft/ft_atoi.c \
	libft/ft_itoa.c \
	libft/ft_strrchr.c \
	libft/ft_strchr.c \
	libft/ft_strcmp.c

SRC=src/main.c \
	src/garbage_collection/ft_malloc.c \
	src/parsing/change_input.c \
	src/parsing/error_hundling.c \
	src/parsing/expand_var.c \
	src/parsing/expand_var_help.c \
	src/parsing/handle_input.c \
	src/parsing/help_func1.c \
	src/parsing/help_func2.c \
	src/parsing/hundle_export.c \
	src/parsing/hundle_quotes.c \
	src/parsing/set_data.c \
	src/parsing/cmd_parser.c \
	src/execution/builtins_cmd/ft_cd.c \
	src/execution/builtins_cmd/ft_cd_utils.c \
	src/execution/builtins_cmd/ft_env.c \
	src/execution/builtins_cmd/ft_echo.c \
	src/execution/builtins_cmd/ft_exit.c \
	src/execution/builtins_cmd/ft_export.c \
	src/execution/builtins_cmd/ft_pwd.c \
	src/execution/builtins_cmd/ft_unset.c \
	src/execution/start_execution.c \
	src/execution/error_utils.c \
	src/execution/utils.c \
	src/execution/env_to_array.c \
	src/execution/create_env.c \
	src/execution/env_backup.c \
	src/execution/get_cmd_path.c \
	src/execution/execute_pipes.c \
	src/execution/execute_pipes_utils.c \
	src/execution/handle_redirection.c \
	src/execution/here-doc_utils.c \
	src/execution/here-doc.c \
	src/execution/run_builtins.c \
	src/execution/run_one_cmd.c

LOBJ=$(LSRC:.c=.o)

OBJ=$(SRC:.c=.o)

CC=cc

FLAGS=-Wall -Werror -Wextra

%.o : %.c include/minishell.h
	$(CC) $(FLAGS) -I/mnt/homes/ynoujoum/.brew/opt/readline/include -c $< -o $@

all: $(NAME)

$(NAME): $(OBJ) $(LOBJ)
	$(CC) $(FLAGS) $(OBJ) $(LOBJ) -lreadline -L/mnt/homes/ynoujoum/.brew/opt/readline/lib -o $(NAME)

clean:
	rm -f $(OBJ) $(LOBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
