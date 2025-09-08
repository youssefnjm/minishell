/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_execution.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-04-10 15:47:28 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-04-10 15:47:28 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	handle_exit_status(int status)
{
	if (WIFEXITED(status))
	{
		status = WEXITSTATUS(status);
		globale_status(status);
	}
	else if (WIFSIGNALED(status))
	{
		status = WTERMSIG(status);
		globale_status(status + 128);
	}
	else
		globale_status(status);
	if (globale_status(-1) == 131)
		write(1, "Quit: 3\n", 9);
}

void	fork_and_run_pipeline(t_env **env, t_data *data, int *status)
{
	int	pid;

	pid = ft_fork(NULL, 0);
	if (pid == 0)
	{
		signal(SIGINT, SIG_IGN);
		signal(SIGQUIT, SIG_IGN);
		pipe_cmd(env, data);
	}
	waitpid(pid, status, 0);
}

void	start_execution(t_env **env, t_data **data)
{
	int				res;
	int				status;
	struct termios	original;

	globale_flag(1);
	tcgetattr(STDIN_FILENO, &original);
	res = execute_heredoc(*env, *data);
	if (res == 0)
		globale_status(1);
	else
	{
		if (!(*data)->pipe)
			one_cmd(env, data);
		else
		{
			fork_and_run_pipeline(env, *data, &status);
			handle_exit_status(status);
		}
	}
	tcsetattr(STDIN_FILENO, TCSANOW, &original);
	globale_flag(0);
}
