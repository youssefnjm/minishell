/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_var.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/14 15:45:24 by mboulagh          #+#    #+#             */
/*   Updated: 2025/07/06 01:33:17 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char	*replace_char(char *line, int flag)
{
	int	i;

	if (!line)
		return (NULL);
	i = 0;
	while (line && line[i])
	{
		if (flag == 1)
		{
			if (line[i] == '"')
				line[i] = 29;
			else if (line[i] == '\'')
				line[i] = 30;
		}
		else if (flag == 2)
		{
			if (line[i] == 29)
				line[i] = '"';
			else if (line[i] == 30)
				line[i] = '\'';
		}
		i++;
	}
	return (line);
}

void	help_quotes(char *input, char *new_buff, t_index *idx)
{
	new_buff[(idx->j)++] = input[(idx->i)++];
	if (input[idx->i - 1] == '"' && idx->in_quotes != 1)
	{
		if (idx->in_quotes == 2)
			idx->in_quotes = 0;
		else
			idx->in_quotes = 2;
	}
	else if (idx->in_quotes != 2)
	{
		if (idx->in_quotes == 1)
			idx->in_quotes = 0;
		else
		{
			while (input[idx->i] && input[idx->i] != '\'')
				new_buff[(idx->j)++] = input[(idx->i)++];
			if (input[idx->i] == '\'')
				new_buff[(idx->j)++] = input[(idx->i)++];
			idx->in_quotes = 0;
		}
	}
}

char	*get_exp(char *input, t_index *index, t_env *env)
{
	int		i;
	int		ex_len;
	char	*key;
	t_env	*e_v;

	i = index->i;
	if (input[i] == '?')
		return (index->i = i + 1, ft_itoa(globale_status(-1)));
	ex_len = ft_strlen_var(input + i);
	if (ex_len == 0)
	{
		if ((input[i] == '\'' || input[i] == '"' ) && (index->in_quotes != 2))
			return (index->i = i, ft_strdup(""));
		return (index->i = i, ft_strdup("$"));
	}
	key = ft_calloc(ex_len + 1, 1);
	ft_strncpy(key, &input[i], ex_len);
	e_v = search_env(env, key);
	if (e_v)
		return (index->i = i + ex_len, ft_strdup(e_v->value));
	else
		return (index->i = i + ex_len, ft_strdup(""));
}

char	*expanding(t_env *e, char *p)
{
	char		*n;
	char		*buff;
	t_index		i;

	1 && (i.in_quotes = -1, i.i = 0, i.j = 0, n = ft_calloc(len_exp(e, p), 2));
	while (p && i.i < ft_strlen(p) && p[i.i])
	{
		if ((p[i.i] == '\'' || p[i.i] == '"'))
			help_quotes(p, n, &i);
		else
		{
			if (p[i.i] && p[i.i] == '$')
			{
				i.i++;
				while (p[i.i] && p[i.i] == '$')
					n[i.j++] = p[i.i++];
				buff = replace_char(get_exp(p, &i, e), 1);
				ft_strcpy(&n[i.j], buff);
				i.j = ft_strlen(buff) + i.j;
			}
			while (p[i.i] && (p[i.i] != '\'' && p[i.i] != '"') && p[i.i] != '$')
				n[i.j++] = p[i.i++];
		}
	}
	return (n);
}
