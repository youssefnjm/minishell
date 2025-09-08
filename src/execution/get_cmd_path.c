/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_cmd_path.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-05-28 15:58:11 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-05-28 15:58:11 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static int	check_slash(char *cmd)
{
	int	i;

	i = -1;
	while (cmd[++i])
	{
		if (cmd[i] == '/')
			return (1);
	}
	return (0);
}

static int	is_path(char *cmd)
{
	int	flag;

	flag = check_slash(cmd);
	if (flag)
	{
		if (access(cmd, F_OK) == 0)
		{
			if (access(cmd, X_OK) == 0)
				return (1);
			ft_perror(cmd, NULL);
			free_malloc_list(126);
		}
		ft_perror(cmd, NULL);
		free_malloc_list(127);
	}
	return (0);
}

int	special_cases(char *cmd)
{
	if (ft_strcmp(cmd, "\0") == 0)
		return (print_err(NULL, ":command not found"), 127);
	if (ft_strcmp(cmd, "/") == 0)
	{
		print_err(NULL, "/: is a directory");
		return (126);
	}
	else if (ft_strcmp(cmd, "./") == 0)
	{
		print_err(NULL, "./: is a directory");
		return (126);
	}
	else if (ft_strcmp(cmd, ".") == 0)
	{
		print_err(NULL, ".: filename argument required");
		print_err(NULL, "usage: . filename [arguments]");
		return (2);
	}
	return (0);
}

int	get_cmd_path(t_env **env, t_data *data)
{
	t_env	*node;
	char	**paths;
	char	*cmd_paths;
	int		i;

	i = special_cases(data->cmd[0]);
	if (i != 0)
		return (i);
	if (is_path(data->cmd[0]))
		return (0);
	node = get_special_var(*env, "PATH");
	1 && (paths = ft_split(node->value, ':'), i = -1);
	while ((node->value[0] != '\0' || node->value != NULL) && paths[++i])
	{
		paths[i] = ft_strjoin(paths[i], "/");
		cmd_paths = ft_strjoin(paths[i], data->cmd[0]);
		if (access(cmd_paths, F_OK) == 0)
		{
			data->cmd[0] = cmd_paths;
			return (0);
		}
	}
	if (access(data->cmd[0], F_OK) == 0)
		return (0);
	return (print_err(data->cmd[0], "command not found"), 127);
}
