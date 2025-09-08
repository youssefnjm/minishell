/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here-doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-04-24 13:36:25 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-04-24 13:36:25 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static void	here_doc(t_env *env, t_redir *crt_redir)
{
	char	*line;
	char	*tmp;
	int		len;

	len = ft_strlen(crt_redir->file);
	while (1)
	{
		line = readline(">");
		if (!line || ft_strncmp(line, crt_redir->file, (len + 1)) == 0)
			break ;
		tmp = ft_strdup(line);
		free(line);
		if (crt_redir->quotes != 1)
			tmp = expand_var(env, tmp);
		write(crt_redir->fd, tmp, ft_strlen(tmp));
		write(crt_redir->fd, "\n", 1);
	}
	free_malloc_list(0);
}

static char	*create_safe_tmpfile(int *fd)
{
	char	*path;
	int		i;

	i = 0;
	while (i < 1000)
	{
		path = ft_strjoin("/tmp/mytmpfile_", ft_itoa(i));
		path = ft_strjoin(path, ".txt");
		*fd = open(path, O_CREAT | O_EXCL | O_RDWR, 0666);
		if (*fd != -1)
			return (path);
		else if (errno != EEXIST)
		{
			ft_perror("cannot create temp file for here-document", NULL);
			free_malloc_list(1);
		}
		i++;
	}
	return (NULL);
}

static int	prepare_heredoc(t_env *env, t_redir *crt_redir)
{
	int		pid;
	int		status;
	char	*path;

	path = create_safe_tmpfile(&crt_redir->fd);
	if (!path)
		return (0);
	pid = ft_fork(NULL, 0);
	if (pid == 0)
	{
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
		here_doc(env, crt_redir);
	}
	close(crt_redir->fd);
	crt_redir->fd = open(path, O_RDONLY);
	unlink(path);
	if (crt_redir->fd < 0)
		return (ft_perror("cannot open heredoc file", NULL), 0);
	waitpid(pid, &status, 0);
	if (!(WIFEXITED(status) && WEXITSTATUS(status) == 0))
		return (0);
	return (1);
}

static void	check_heredoc_limit(t_data *data)
{
	t_redir	*crt_redir;
	int		count;

	count = 0;
	while (data)
	{
		crt_redir = data->redirs;
		while (crt_redir)
		{
			if (crt_redir->type == REDIR_HEREDOC)
				count++;
			crt_redir = crt_redir->next;
		}
		data = data->next;
	}
	if (count >= 17)
	{
		print_err(NULL, "maximum here-document count exceeded");
		free_malloc_list(2);
	}
}

int	execute_heredoc(t_env *env, t_data *data)
{
	t_redir	*crt_redir;
	t_data	*crt_data;
	int		res;

	check_heredoc_limit(data);
	res = 1;
	crt_data = data;
	while (crt_data)
	{
		crt_redir = crt_data->redirs;
		while (crt_redir)
		{
			if (crt_redir->type == REDIR_HEREDOC)
				res = prepare_heredoc(env, crt_redir);
			if (res == 0)
				return (close_fds(), 0);
			crt_redir = crt_redir->next;
		}
		crt_data = crt_data->next;
	}
	return (1);
}
