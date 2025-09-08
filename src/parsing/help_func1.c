/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   help_func1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 12:20:57 by mboulagh          #+#    #+#             */
/*   Updated: 2025/07/06 01:22:32 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}

int	is_export(char *input)
{
	char	*buff;

	if (!input || !input[0])
		return (1);
	buff = remove_quotes(input);
	return (!ft_strcmp(buff, "export"));
}

int	ac_split(char **ptr)
{
	int	i;

	i = 0;
	if (!ptr || !ptr[0])
		return (0);
	while (ptr[i])
		i++;
	return (i);
}

int	is_redirection(char *ptr)
{
	if (!ptr)
		return (0);
	return (ft_strcmp(ptr, "<") == 0
		|| ft_strcmp(ptr, ">") == 0
		|| ft_strcmp(ptr, "<<") == 0
		|| ft_strcmp(ptr, ">>") == 0);
}

int	count_op(char *inp)
{
	int		i;
	int		count;
	char	op;

	1 && (i = 0, count = 0);
	while (i < ft_strlen(inp))
	{
		if (inp[i] == '\'' || inp[i] == '"')
		{
			op = inp[i++];
			while (inp[i] != op && inp[i] && i < ft_strlen(inp))
				i++;
			i++;
		}
		else if (inp[i] == '|')
			count++;
		else if (inp[i] == '<' || (inp[i] == '>' && i + 1 < ft_strlen(inp)))
		{
			if ((inp[i] && inp[i + 1]) && inp[i] == inp[i + 1])
				i++;
			count++;
		}
		i++;
	}
	return (count);
}
