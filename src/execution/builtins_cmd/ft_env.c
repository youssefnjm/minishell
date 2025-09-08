/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-05-03 06:17:59 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-05-03 06:17:59 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

void	ft_env(t_env *env, int flag)
{
	t_env	*crt;

	crt = env;
	while (crt != NULL)
	{
		if (flag)
		{
			if (crt->has_value && crt->visible)
				printf("declare -x %s=\"%s\"\n", crt->key, crt->value);
			else if (crt->visible)
				printf("declare -x %s\n", crt->key);
		}
		else
		{
			if (crt->has_value && crt->visible)
				printf("%s=%s\n", crt->key, crt->value);
		}
		crt = crt->next;
	}
	globale_status(0);
}
