/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   change_input.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 11:40:40 by ynoujoum          #+#    #+#             */
/*   Updated: 2025/07/06 01:22:47 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static void	handle_quotes(char *in, char *out, int *i, int *j)
{
	char	quote;

	quote = in[(*i)++];
	out[(*j)++] = quote;
	while (in[*i] && in[*i] != quote)
		out[(*j)++] = in[(*i)++];
	if (in[*i])
		out[(*j)++] = in[(*i)++];
}

static void	add_space_loop(char *in, char *out)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (in[i])
	{
		if (in[i] == '\'' || in[i] == '"')
			handle_quotes(in, out, &i, &j);
		else if (in[i] == '|' || in[i] == '<' || in[i] == '>')
		{
			out[j++] = ' ';
			out[j++] = in[i];
			if (in[i] == in[i + 1])
				out[j++] = in[i++];
			out[j++] = ' ';
			i++;
		}
		else
			out[j++] = in[i++];
	}
}

char	*add_space(char *input)
{
	char	*ptr;

	ptr = ft_calloc(ft_strlen(input) + (count_op(input) * 2) + 3, 1);
	if (!ptr)
		return (NULL);
	add_space_loop(input, ptr);
	return (ptr);
}
