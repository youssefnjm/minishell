/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_backup.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-04-27 18:21:01 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-04-27 18:21:01 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	env_backup(t_env **head)
{
	t_env	*node;

	node = ft_calloc(sizeof(t_env), 1);
	node->key = ft_strdup("SHLVL");
	node->value = ft_strdup("1");
	node->has_value = 1;
	node->visible = 1;
	node->special = 0;
	ft_lstadd_back(head, node);
	node = ft_calloc(sizeof(t_env), 1);
	node->key = ft_strdup("_");
	node->value = ft_strdup("./minishell");
	node->has_value = 1;
	node->visible = 1;
	node->special = 0;
	ft_lstadd_back(head, node);
}

void	create_speciale_pwd_path(t_env **head)
{
	t_env	*node;
	char	*tmp;

	node = ft_calloc(sizeof(t_env), 1);
	node->key = ft_strdup("PWD");
	tmp = ft_getcwd();
	if (tmp)
		1 && (node->value = tmp, node->has_value = 1);
	else
		1 && (node->value = ft_strdup(""), node->has_value = 0);
	1 && (node->visible = 0, node->special = 1);
	ft_lstadd_back(head, node);
	node = search_env(*head, "PATH");
	if (node)
		tmp = node->value;
	else
		tmp = "/usr/gnu/bin:/usr/local/bin:/bin:/usr/bin:.";
	node = ft_calloc(sizeof(t_env), 1);
	node->key = ft_strdup("PATH");
	node->value = ft_strdup(tmp);
	1 && (node->has_value = 1, node->visible = 0, node->special = 1);
	ft_lstadd_back(head, node);
}

void	set_special_var(t_env **head)
{
	t_env	*node;
	char	*path;

	node = ft_calloc(sizeof(t_env), 1);
	node->key = ft_strdup("PWD");
	path = ft_getcwd();
	if (path)
		1 && (node->value = path, node->has_value = 1);
	else
		1 && (node->value = ft_strdup(""), node->has_value = 0);
	1 && (node->visible = 1, node->special = 0);
	ft_lstadd_back(head, node);
	node = ft_calloc(sizeof(t_env), 1);
	node->key = ft_strdup("OLDPWD");
	node->value = ft_strdup("");
	1 && (node->has_value = 0, node->visible = 1, node->special = 0);
	ft_lstadd_back(head, node);
	create_speciale_pwd_path(head);
}

t_env	*get_special_var(t_env *env, char *key)
{
	t_env	*current;

	current = env;
	while (current != NULL)
	{
		if (current->special && ft_strcmp(current->key, key) == 0)
			return (current);
		current = current->next;
	}
	return (current);
}
