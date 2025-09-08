/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pwd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-04-13 11:03:04 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-04-13 11:03:04 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

void	ft_pwd(t_env *env)
{
	char	*path;
	t_env	*node;

	node = get_special_var(env, "PWD");
	if (node)
		path = node->value;
	else
		path = ft_getcwd();
	if (path)
	{
		printf("%s\n", path);
		globale_status(0);
	}
	else
		globale_status(1);
}
