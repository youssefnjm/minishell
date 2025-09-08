/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-04-08 18:01:18 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-04-08 18:01:18 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

static void	ft_putstr(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		write(1, &str[i], 1);
		i++;
	}
}

static void	print_home(t_env *env)
{
	t_env	*node;

	node = search_env(env, "HOME");
	if (!node)
		return ;
	ft_putstr(node->value);
}

static int	flag_echo(char **str, int *i)
{
	int	j;

	j = 1;
	if (str[(*i)] && ft_strncmp(str[(*i)], "-", 1))
		return (0);
	while (str[(*i)] && !ft_strncmp(str[(*i)], "-", 1))
	{
		j = 1;
		while (str[(*i)][j])
		{
			if (str[(*i)][j] != 'n')
				return (0);
			j++;
		}
		(*i)++;
	}
	return (1);
}

void	ft_echo(char **str, t_env *env)
{
	int	i;
	int	j;
	int	flag;

	1 && (i = 0, j = 0, flag = 0);
	flag = flag_echo(str, &i);
	while (str[i])
	{
		j = 0;
		if (str[i][j] == '~' && (str[i][j + 1] == '/' || str[i][j + 1] == '\0'))
		{
			print_home(env);
			j++;
		}
		ft_putstr(&str[i++][j]);
		if (str[i] != NULL)
			ft_putstr(" ");
	}
	if (!flag)
		ft_putstr("\n");
	globale_status(0);
}
