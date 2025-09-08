/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-04-07 20:42:17 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-04-07 20:42:17 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

static	int	check_overflow(char *str)
{
	int		i;
	int		signe;
	size_t	n;

	i = 0;
	n = 0;
	signe = 1;
	while ((str[i] >= 9 && str[i] <= 13) || str[i] == 32)
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			signe = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		n = n * 10 + (str[i] - 48);
		if ((n > ((size_t)LONG_MAX + 1) && signe == -1)
			|| (n > LONG_MAX && signe == 1))
			return (1);
		i++;
	}
	return (0);
}

int	is_all_digit(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (str[i] == '\0')
		return (0);
	while (str[i])
	{
		if (!(str[i] >= '0' && str[i] <= '9'))
			return (0);
		i++;
	}
	return (1);
}

void	ft_exit(char **status)
{
	unsigned char	sts;

	if (is_all_digit(status[0]) == 0 || check_overflow(status[0]) == 1)
	{
		print_err_exit(status[0]);
		free_malloc_list(255);
	}
	if (status[1] != NULL)
	{
		globale_status(1);
		print_err(NULL, "exit: too many arguments");
		return ;
	}
	sts = ft_atoi(status[0]);
	sts = sts % 256;
	if (sts)
		printf("exit %d\n", sts);
	else
		printf("exit\n");
	free_malloc_list(sts);
}
