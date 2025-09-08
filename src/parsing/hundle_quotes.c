/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hundle_quotes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 12:29:55 by mboulagh          #+#    #+#             */
/*   Updated: 2025/07/06 01:23:15 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char	*remove_quotes(char *input)
{
	char	*new;
	int		i;
	int		j;
	char	quotes;

	i = 0;
	j = 0;
	new = ft_calloc(ft_strlen(input) + 1, 1);
	while (input[i])
	{
		if (input[i] == '\'' || input[i] == '"')
		{
			quotes = input[i++];
			while (input[i] && input[i] != quotes)
				new[j++] = input[i++];
			i++;
		}
		else
		{
			while (input[i] && input[i] != '\'' && input[i] != '"')
				new[j++] = input[i++];
		}
	}
	return (new);
}

int	words(char *s)
{
	int		count;
	int		i;
	int		stp;
	char	quotes;

	1 && (i = 0, stp = 0, count = 0);
	while (s[i] != '\0')
	{
		stp = 0;
		while (s[i] != '\0' && is_space(s[i]))
			i++;
		while (s[i] != '\0' && !is_space(s[i]))
		{
			if (s[i] == '"' || s[i] == '\'')
			{
				quotes = s[i++];
				while (s[i] != quotes)
					i++;
			}
			if (stp == 0)
				1 && (stp = 1, count++);
			i++;
		}
	}
	return (count);
}

int	ft_count_words(char *s)
{
	int		count;
	int		i;
	int		stp;
	char	quotes;

	1 && (i = 0, stp = 0, count = 0);
	while (s[i] != '\0')
	{
		stp = 0;
		while (s[i] != '\0' && is_space(s[i]))
			i++;
		while (s[i] != '\0' && !is_space(s[i]))
		{
			if (s[i] == '"' || s[i] == '\'')
			{
				quotes = s[i++];
				while (s[i] != quotes)
					i++;
			}
			if (stp == 0)
				1 && (stp = 1, count++);
			i++;
		}
	}
	return (count);
}
