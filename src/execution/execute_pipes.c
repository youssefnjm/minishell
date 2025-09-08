/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-04-29 16:21:41 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-04-29 16:21:41 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	parent_process(int pipe_count, int **fds, pid_t *pids)
{
	int	i;
	int	status;

	i = -1;
	while (++i < pipe_count)
	{
		close(fds[i][0]);
		close(fds[i][1]);
	}
	i = 0;
	while (i < (pipe_count + 1))
		waitpid(pids[i++], &status, 0);
	if (WIFEXITED(status))
	{
		status = WEXITSTATUS(status);
		free_malloc_list(status);
	}
	else if (WIFSIGNALED(status))
	{
		status = WTERMSIG(status);
		free_malloc_list(status + 128);
	}
	free_malloc_list(status);
}

static void	run_cmd(t_data *data, t_env **env)
{
	int		res;
	char	**arr_env;

	res = 0;
	if (is_builtin(data))
	{
		execute_builtin(env, data);
		free_malloc_list(globale_status(-1));
	}
	else
	{
		if (data->redirs != NULL)
			res = redirection(data);
		if (res == 1)
			free_malloc_list(126);
		if (data->cmd[0] == NULL && data->redirs != NULL)
			free_malloc_list(0);
		res = get_cmd_path(env, data);
		if (res != 0)
			free_malloc_list(res);
		arr_env = env_to_array(env);
		execve(data->cmd[0], data->cmd, arr_env);
		ft_perror(data->cmd[0], NULL);
		free_malloc_list(126);
	}
}

void	pipe_cmd(t_env **env, t_data *data)
{
	pid_t	*pids;
	int		pipe_count;
	int		**fds;
	int		i;

	i = 0;
	pipe_count = 0;
	fds = create_pipes(data, &pipe_count);
	pids = ft_calloc(sizeof(pid_t), (pipe_count + 1));
	while (data)
	{
		pids[i] = ft_fork(pids, i);
		if (pids[i] == 0)
		{
			signal(SIGINT, SIG_DFL);
			signal(SIGQUIT, SIG_DFL);
			handle_pipes(fds, pipe_count, i);
			run_cmd(data, env);
		}
		1 && (i++, data = data->next);
	}
	parent_process(pipe_count, fds, pids);
}
