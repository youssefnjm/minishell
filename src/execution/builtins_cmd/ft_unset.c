/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-04-10 13:12:35 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-04-10 13:12:35 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

static	int	is_valid_identifier(char *str)
{
	int	i;

	i = 0;
	if ((str[i] >= '0' && str[i] <= '9') || str[i] == '\0')
		return (0);
	if (str[i] == '#')
		i++;
	while (str[i])
	{
		if (!((str[i] == '_')
				|| (str[i] >= '0' && str[i] <= '9')
				|| (str[i] >= 'a' && str[i] <= 'z')
				|| (str[i] >= 'A' && str[i] <= 'Z')))
			return (0);
		i++;
	}
	return (1);
}

void	ft_unset(t_env **env, char **var)
{
	t_env	*node;
	int		status;
	int		i;

	i = 1;
	status = 0;
	while (var[i])
	{
		if (is_valid_identifier(var[i]))
		{
			node = search_env(*env, var[i]);
			if (node)
				node->visible = 0;
			node = get_special_var(*env, var[i]);
			if (node && ft_strcmp(node->key, "PWD"))
				node->value = ft_strdup("");
		}
		else
		{
			print_err_vars("unset", var[i]);
			status = 1;
		}
		i++;
	}
	globale_status(status);
}
