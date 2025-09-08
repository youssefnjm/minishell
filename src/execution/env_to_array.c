/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_to_array.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-06-19 22:32:50 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-06-19 22:32:50 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	is_inheritable_var(t_env *current)
{
	return (current->has_value == 1
		&& current->visible == 1
		&& current->special == 0);
}

static int	count_env(t_env *env)
{
	int	len;

	len = 0;
	while (env)
	{
		if (is_inheritable_var(env))
			len++;
		env = env->next;
	}
	return (len);
}

static char	*join_var(char *key, char *value)
{
	char	*str;
	int		key_len;
	int		value_len;
	int		i;
	int		j;

	j = 0;
	i = 0;
	key_len = ft_strlen(key);
	value_len = ft_strlen(value);
	str = ft_calloc(key_len + value_len + 2, sizeof(char));
	while (key[j])
		str[i++] = key[j++];
	j = 0;
	str[i++] = '=';
	while (value[j])
		str[i++] = value[j++];
	return (str);
}

char	**env_to_array(t_env **env)
{
	char	**arr_env;
	t_env	*current;
	int		len;

	len = count_env(*env);
	arr_env = ft_calloc(len + 1, sizeof(char *));
	current = *env;
	len = 0;
	while (current)
	{
		if (is_inheritable_var(current))
		{
			arr_env[len++] = join_var(current->key, current->value);
		}
		current = current->next;
	}
	arr_env[len] = NULL;
	return (arr_env);
}
