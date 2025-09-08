/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-05-03 06:25:59 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-05-03 06:25:59 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

static char	*join_path_with_home(char *path, t_env *env)
{
	char	*path_tmp;
	t_env	*node;

	node = search_env(env, "HOME");
	if (!node)
		return (print_err("cd", "HOME not set"), NULL);
	if (path[1] == '\0')
		path_tmp = ft_strdup(node->value);
	else
		path_tmp = ft_strjoin(node->value, path + 1);
	return (path_tmp);
}

static char	*join_path(char **stack, int top)
{
	char	*result;
	int		j;

	result = NULL;
	j = 0;
	while (j <= top)
	{
		result = ft_strjoin(result, "/");
		result = ft_strjoin(result, stack[j]);
		j++;
	}
	if (!result || ft_strlen(result) == 0)
		result = ft_strdup("/");
	return (result);
}

static int	count_stack(char **split_path)
{
	int	count;
	int	i;

	count = 0;
	i = -1;
	while (split_path && split_path[++i])
	{
		if (ft_strcmp(split_path[i], "..") != 0
			&& ft_strcmp(split_path[i], ".") != 0
			&& split_path[i][0] != '\0')
			count++;
	}
	return (count);
}

static char	*normalize_path(char *path)
{
	char	**split_path;
	char	*result;
	char	**stack;
	int		top;
	int		i;

	1 && (i = -1, top = -1, result = ft_strdup(""));
	split_path = ft_split(path, '/');
	if (!split_path)
		return (NULL);
	stack = ft_calloc(sizeof(char *), count_stack(split_path));
	while (split_path[++i])
	{
		if (ft_strcmp(split_path[i], "..") == 0)
		{
			if (top >= 0)
				top--;
		}
		else if (ft_strcmp(split_path[i], ".") != 0 && split_path[i][0] != '\0')
			stack[++top] = split_path[i];
	}
	result = join_path(stack, top);
	return (result);
}

char	*get_absolute_path(char *path, t_env *env)
{
	t_env	*node;
	char	*path_tmp;
	char	*result;
	char	*temp;

	if (path[0] == '/')
		return (normalize_path(path));
	else if (path[0] == '~')
		path_tmp = join_path_with_home(path, env);
	else
	{
		node = get_special_var(env, "PWD");
		temp = ft_strjoin(node->value, "/");
		path_tmp = ft_strjoin(temp, path);
	}
	if (!path_tmp)
		return (NULL);
	result = normalize_path(path_tmp);
	return (result);
}
