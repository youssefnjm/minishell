/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-04-08 17:18:56 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-04-08 17:18:56 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

static void	change_pwds(t_env *env, char *old_path, char *new_path)
{
	t_env	*node;
	char	*path;

	node = search_env(env, "OLDPWD");
	if (node)
	{
		node->value = ft_strdup(old_path);
		node->has_value = 1;
	}
	path = new_path;
	node = search_env(env, "PWD");
	if (node && path)
		node->value = path;
	node = get_special_var(env, "PWD");
	if (node && path)
		node->value = path;
}

char	*get_current_path(t_env *env)
{
	t_env	*node;
	char	*path;

	path = NULL;
	node = get_special_var(env, "PWD");
	if (node)
		path = node->value;
	if (!path)
	{
		path = ft_getcwd();
		if (!path)
			return (NULL);
	}
	return (ft_strdup(path));
}

void	pwds_permission_issue(t_env *env, char *old, char *abs, char *path)
{
	char	*tmp;

	tmp = NULL;
	print_err_cd("\0", "error retrieving current directory: getcwd: \
cannot access parent directories: Permission denied");
	tmp = getcwd(NULL, 0);
	if (!tmp)
	{
		old = ft_strjoin(old, "/");
		change_pwds(env, old, ft_strjoin(old, path));
	}
	else
		change_pwds(env, old, abs);
	free(tmp);
}

void	permission_issue(t_env *env, char *old_path, char *abs_path, char *path)
{
	if (chdir(path) != 0)
	{
		if (chdir(abs_path) == 0)
		{
			change_pwds(env, old_path, abs_path);
			return ;
		}
		globale_status(1);
		ft_perror("cd", path);
		return ;
	}
	pwds_permission_issue(env, old_path, abs_path, path);
}

void	ft_cd(char *path, t_env *env)
{
	char	*old_path;
	char	*abs_path;

	old_path = get_current_path(env);
	abs_path = get_absolute_path(path, env);
	if (!abs_path || !old_path)
		return ;
	globale_status(0);
	if (path[0] != '~' && (access(abs_path, X_OK) != 0
			|| access(path, X_OK) != 0))
	{
		permission_issue(env, old_path, abs_path, path);
	}
	else
	{
		if (chdir(abs_path) == 0)
			change_pwds(env, old_path, abs_path);
		else
		{
			globale_status(1);
			ft_perror("cd", path);
		}
	}
}
