/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_hundling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 12:22:37 by mboulagh          #+#    #+#             */
/*   Updated: 2025/07/06 01:25:29 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	check_error(char **ptr)
{
	int	i;

	i = 0;
	if (!ptr || !ptr[0])
		return (1);
	if (ptr && !ft_strcmp(ptr[0], "|"))
		return (print_syntax_error(ptr[0]), 0);
	while (ptr[i])
	{
		if (is_redirection(ptr[i]))
		{
			if (ptr[i + 1] == NULL || is_redirection(ptr[i + 1])
				|| ft_strcmp(ptr[i + 1], "|") == 0)
				return (print_syntax_error(ptr[i]), 0);
			i++;
		}
		else if (!ft_strcmp(ptr[i], "|"))
		{
			if (ptr[i + 1] == NULL || ft_strcmp(ptr[i + 1], "|") == 0)
				return (print_syntax_error(ptr[i]), 0);
		}
		i++;
	}
	return (1);
}

void	print_syntax_error(char *token)
{
	int	fd_stdout;

	fd_stdout = dup(STDOUT_FILENO);
	dup2(STDERR_FILENO, STDOUT_FILENO);
	if (ft_strcmp(token, "quotes") == 0)
		printf("syntax error near unclosed quotes\n");
	else if (token)
		printf("syntax error near unexpected token '%s'\n", token);
	else
		printf("syntax error near unexpected token '%s'\n", "newline");
	dup2(fd_stdout, STDOUT_FILENO);
	close(fd_stdout);
	globale_status(258);
}

int	check_quotes(char *str)
{
	int	single;
	int	dbl;
	int	i;

	single = 0;
	dbl = 0;
	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] == '\'' && !dbl)
			single = !single;
		else if (str[i] == '\"' && !single)
			dbl = !dbl;
		i++;
	}
	return (!single && !dbl);
}
