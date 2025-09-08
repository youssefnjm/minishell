/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_one_cmd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-04-18 17:26:01 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-04-18 17:26:01 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static void	execute_none_builtin(t_env **env, t_data **data)
{
	int		res;
	char	**arr_env;

	res = 0;
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	if ((*data)->redirs != NULL)
		res = redirection(*data);
	if (res != 0)
		free_malloc_list(res);
	if ((*data)->cmd[0] == NULL && (*data)->redirs != NULL)
		free_malloc_list(0);
	res = get_cmd_path(env, *data);
	if (res != 0)
		free_malloc_list(res);
	arr_env = env_to_array(env);
	execve((*data)->cmd[0], (*data)->cmd, arr_env);
	ft_perror((*data)->cmd[0], NULL);
	free_malloc_list(126);
}

void	one_cmd(t_env **env, t_data **data)
{
	pid_t	pid;
	int		status;

	if (is_builtin(*data))
		execute_builtin(env, *data);
	else
	{
		pid = ft_fork(NULL, 0);
		if (pid == 0)
			execute_none_builtin(env, data);
		waitpid(pid, &status, 0);
		handle_exit_status(status);
	}
}
