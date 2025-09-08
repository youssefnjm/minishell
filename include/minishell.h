/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 11:38:38 by ynoujoum          #+#    #+#             */
/*   Updated: 2025/07/06 01:28:59 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <fcntl.h>
# include <limits.h>
# include <termios.h>
# include <signal.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <errno.h>

typedef enum e_redir_type
{
	REDIR_IN,
	REDIR_OUT,
	REDIR_APPEND,
	REDIR_HEREDOC
}	t_redir_type;

typedef struct s_redir
{
	t_redir_type	type;
	char			*file;
	int				quotes;
	int				fd;
	int				is_a;
	struct s_redir	*next;
}	t_redir;

typedef struct s_data
{
	char			**cmd;
	t_redir			*redirs;
	int				pipe;
	struct s_data	*next;
}	t_data;

typedef struct s_temp
{
	char			*cmd;
	struct s_temp	*next;
}	t_temp;

typedef struct s_env
{
	char			*key;
	char			*value;
	int				has_value;
	int				visible;
	int				special;
	struct s_env	*next;
}	t_env;

typedef struct s_malloc
{
	void				*ptr;
	struct s_malloc		*next;
}	t_malloc;

typedef struct s_index
{
	int		in_quotes;
	int		i;
	int		j;
}	t_index;

int		is_space(char c);

int		ft_strlen(char *str);
char	*ft_strcpy(char *dest, char *src);
char	*ft_strncpy(char *dest, char *src, int n);
int		ft_strcmp(char *s1, char *s2);
char	*ft_strdup(char *s1);
char	*ft_strjoin(char *s1, char *s2);
size_t	ft_strlcpy(char *dst, char *src, size_t dstsize);
int		ft_strncmp(char *s1, char *s2, size_t n);
char	*ft_strtrim(char *s1, char *set);
char	*ft_substr(char *s, unsigned int start, size_t len);
char	**ft_split(char *s, char c);
void	*ft_calloc(size_t count, size_t size);
int		ft_atoi(char *str);
char	*ft_itoa(int n);
char	*ft_strchr(char *str, int c);
char	*ft_strrchr(char *str, int c);

void	*ft_malloc(size_t size);
void	free_malloc_list(int status);

void	print_pwd(t_env *env);
char	*get_absolute_path(char *path, t_env *env);
void	ft_cd(char *path, t_env *env);
void	ft_export(t_env **env, char **var);
void	ft_echo(char **str, t_env *env);
void	ft_env(t_env *env, int flag);
void	ft_unset(t_env **env, char **var);
void	ft_pwd(t_env *env);
void	ft_exit(char **status);
char	*get_absolute_path(char	*path, t_env *env);

t_env	*create_env(int ac, char **av, char	**envp);
void	env_backup(t_env **head);
void	ft_lstadd_back(t_env **head, t_env *node);
t_env	*search_env(t_env *env, char *key);
void	set_special_var(t_env **head);
t_env	*get_special_var(t_env *env, char *key);
char	**env_to_array(t_env **env);

void	handle_sigint(int sig);

int		globale_status(int val);
int		globale_flag(int val);

int		ft_fork(int *pids, int stop);
char	*ft_getcwd(void);
void	ft_perror(char *cmd, char *flag);
int		ft_dup2(int fd1, int fd2);
int		ft_dup(int fd1);

void	start_execution(t_env **env, t_data **data);
int		get_cmd_path(t_env **env, t_data *data);
int		is_builtin(t_data *data);
int		is_last(t_redir *current, int flag);
char	*expand_var(t_env *env, char *line);
void	execute_builtin(t_env **env, t_data *data);
void	one_cmd(t_env **env, t_data **data);
void	handle_exit_status(int status);
void	print_err_cd(char *var, char *msg);
void	print_err(char *var, char *msg);
void	print_err_vars(char *cmd, char *var);
void	print_err_export(char *var);
void	print_err_unset(char *var);
void	print_err_exit(char *var);
void	print_err_env(char *var);

int		redirection(t_data *data);
void	close_fds(void);
int		execute_heredoc(t_env *env, t_data *data);

void	pipe_cmd(t_env **env, t_data *data);
void	handle_pipes(int **fds, int pipe_count, int i);

t_data	*cmd_parser(t_env *env, char *line);

char	*remove_space(char *input);

char	*add_space(char *input);

int		check_quotes( char *str);

void	print_syntax_error(char *token);
int		check_error(char **ptr);

int		len_exp(t_env *env_src, char *input);
int		handle_var(t_env *env_src, char *input, int *i);
void	expand_ptr(char **ptr, t_env *env);
int		ft_strlen_var(char *str);

char	*expanding(t_env *env, char *input);
void	cont_sqoutes(char *input, int *index, int *count);
void	cp_squotes(int *index, char *new_buff, int *index_j, char *input);
char	*get_exanded(t_env *env_src, char *input, int *index_j, char *new_buff);
int		hudle_dollar(char *input, int *index, int *index_j, char *new_buff);

int		count_len(char *line, int *index);
char	**split(char **ptr, int posi);
char	**get_inputs(char *line, t_env *env);

int		ac_split(char **ptr);
int		is_redirection(char *ptr);
int		count_op(char *input);

int		trim(char *str);
void	ft_rediradd_back(t_redir **head, t_redir *node);
void	ft_tempadd_back(t_temp **head, t_temp *node);
void	ft_dataadd_back(t_data **head, t_data *node);

char	*replace_char(char *line, int flag);

int		is_export(char *input);
void	hundle_export(t_data *head, t_env *env);
int		has_equal(char *input, char c);
void	has_quotes(char *input, int *flag);

char	*remove_quotes(char *input);
int		words(char *s);
int		ft_count_words(char *s);

t_data	*set_data(char **ptr, t_env *env);
char	*remove_dll(char *l);
int		**create_pipes(t_data *data, int *pipe_count);

#endif