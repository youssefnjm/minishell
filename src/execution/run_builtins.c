/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_builtins.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-04-11 19:13:58 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-04-11 19:13:58 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static void	set_to_min(char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] >= 'A' && str[i] <= 'Z')
			str[i] = str[i] + 32;
		i++;
	}
}

static void	find_and_execute2(t_env **env, t_data *data)
{
	if (ft_strcmp(data->cmd[0], "cd") == 0)
	{
		if (data->cmd[1] == NULL)
			ft_cd("~", *env);
		else
			ft_cd(data->cmd[1], *env);
	}
	if (ft_strcmp(data->cmd[0], "echo") == 0)
		ft_echo(&data->cmd[1], *env);
	else if (ft_strcmp(data->cmd[0], "env") == 0)
	{
		if (data->cmd[1] == NULL)
			ft_env(*env, 0);
		else
		{
			print_err_env(data->cmd[1]);
			globale_status(127);
		}
	}
	else if (ft_strcmp(data->cmd[0], "pwd") == 0)
		ft_pwd(*env);
}

static void	find_and_execute(t_env **env, t_data *data)
{
	set_to_min(data->cmd[0]);
	if (ft_strcmp(data->cmd[0], "unset") == 0)
	{
		if (data->cmd[1] != NULL)
			ft_unset(env, data->cmd);
	}
	else if (ft_strcmp(data->cmd[0], "export") == 0)
	{
		if (data->cmd[1] == NULL)
			ft_env(*env, 1);
		else
			ft_export(env, &data->cmd[1]);
	}
	else if (ft_strcmp(data->cmd[0], "exit") == 0)
	{
		if (data->cmd[1] == NULL)
		{
			printf("exit\n");
			free_malloc_list(globale_status(-1));
		}
		else
			ft_exit(&data->cmd[1]);
	}
	else
		find_and_execute2(env, data);
}

int	is_builtin(t_data *data)
{
	char	*cmd_lower;

	if (data->cmd[0] == NULL)
		return (0);
	cmd_lower = ft_strdup(data->cmd[0]);
	set_to_min(cmd_lower);
	return (ft_strcmp(cmd_lower, "echo") == 0
		|| ft_strcmp(cmd_lower, "env") == 0
		|| ft_strcmp(cmd_lower, "pwd") == 0
		|| ft_strcmp(data->cmd[0], "unset") == 0
		|| ft_strcmp(data->cmd[0], "export") == 0
		|| ft_strcmp(data->cmd[0], "cd") == 0
		|| ft_strcmp(data->cmd[0], "exit") == 0);
}

void	execute_builtin(t_env **env, t_data *data)
{
	int	fd_stdin;
	int	fd_stdout;
	int	res;

	res = 0;
	fd_stdin = ft_dup(STDIN_FILENO);
	fd_stdout = ft_dup(STDOUT_FILENO);
	if (data->redirs != NULL)
		res = redirection(data);
	if (res == 1)
	{
		close(fd_stdin);
		close(fd_stdout);
		globale_status(1);
		return ;
	}
	find_and_execute(env, data);
	ft_dup2(fd_stdout, STDOUT_FILENO);
	ft_dup2(fd_stdin, STDIN_FILENO);
	close(fd_stdout);
	close(fd_stdin);
}
