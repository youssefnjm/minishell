/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-04-08 18:13:15 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-04-08 18:13:15 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

static	int	is_valid_identifier(char *str)
{
	int	i;

	i = 0;
	if ((str[i] >= '0' && str[i] <= '9') || str[i] == '='
		|| str[i] == '+' || str[i] == '\0')
		return (0);
	while (str[i] && str[i] != '=')
	{
		if (str[i] == '+' && str[i + 1] == '=')
			return (2);
		if (!((str[i] == '_')
				|| (str[i] >= '0' && str[i] <= '9')
				|| (str[i] >= 'a' && str[i] <= 'z')
				|| (str[i] >= 'A' && str[i] <= 'Z')))
			return (0);
		i++;
	}
	return (1);
}

static void	add_or_update(t_env **env, char *key, char *value, int flag)
{
	t_env	*node;

	if (flag == 0)
	{
		node = ft_calloc(sizeof(t_env), 1);
		node->key = key;
		node->value = value;
		if (value)
			node->has_value = 1;
		else
			node->has_value = 0;
		node->visible = 1;
		node->next = NULL;
		ft_lstadd_back(env, node);
	}
	else
	{
		if ((flag == 1 && value) || (flag == 2 && !value))
			1 && ((*env)->value = value, (*env)->has_value = 1);
		else if (flag == 2 && value)
		{
			(*env)->value = ft_strjoin((*env)->value, value);
			(*env)->has_value = 1;
		}
	}
}

static	t_env	*is_exist(t_env *env, char *var, char **key, char **value)
{
	int		i;
	t_env	*node_speciale;

	i = 0;
	while (var[i] && var[i] != '=' && var[i] != '+')
		i++;
	(*key) = ft_substr(var, 0, i);
	if (var[i] == '+')
		i++;
	if (var[i] == '=')
		(*value) = ft_substr(var, (i + 1), (ft_strlen(var) - (i + 1)));
	if (ft_strcmp(*key, "PATH") == 0)
	{
		node_speciale = get_special_var(env, "PATH");
		if (is_valid_identifier(var) == 1)
			add_or_update(&node_speciale, *key, *value, 1);
		else
			add_or_update(&node_speciale, *key, *value, 2);
	}
	return (search_env(env, *key));
}

void	change_env(t_env **env, char *var)
{
	t_env	*node;
	char	*key;
	char	*value;

	key = NULL;
	value = NULL;
	node = is_exist(*env, var, &key, &value);
	if (node != NULL)
	{
		if (is_valid_identifier(var) == 1)
			add_or_update(&node, key, value, 1);
		else
			add_or_update(&node, key, value, 2);
	}
	else
		add_or_update(env, key, value, 0);
}

void	ft_export(t_env **env, char **var)
{
	int		i;
	int		status;

	i = 0;
	status = 0;
	while (var[i])
	{
		if (is_valid_identifier(var[i]))
			change_env(env, var[i]);
		else
		{
			print_err_vars("export", var[i]);
			status = 1;
		}
		i++;
	}
	globale_status(status);
}
