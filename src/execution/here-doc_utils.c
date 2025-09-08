/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here-doc_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-05-04 14:52:20 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-05-04 14:52:20 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static char	*get_var(t_env *env, char *line)
{
	int		i;
	int		len;
	char	*key;
	char	*value;
	t_env	*node;

	i = 0;
	len = ft_strlen_var(line);
	key = ft_calloc(sizeof(char) * (len + 1), 1);
	while (i < len)
	{
		key[i] = line[i];
		i++;
	}
	node = search_env(env, key);
	if (!node)
		return (NULL);
	value = ft_strdup(node->value);
	return (value);
}

static char	*add_value(char *line, char *value, int d_pos)
{
	int		i;
	int		j;
	int		k;
	char	*cpy_line;

	i = 0;
	j = 0;
	k = 0;
	cpy_line = ft_calloc(sizeof(char) * (ft_strlen(line)
				- (ft_strlen_var(&line[d_pos + 1]) + 1)
				+ ft_strlen(value) + 1), 1);
	while (j < d_pos)
		cpy_line[j++] = line[k++];
	while (value[i])
		cpy_line[j++] = value[i++];
	k += ft_strlen_var(&line[d_pos + 1]) + 1;
	while (line[k])
		cpy_line[j++] = line[k++];
	return (cpy_line);
}

static char	*skip_key(char *line, int dollar_pos)
{
	int		i;
	int		j;
	int		len;
	int		var_len;
	char	*cpy_line;

	i = 0;
	j = 0;
	var_len = ft_strlen_var(&line[dollar_pos + 1]);
	if (!var_len)
		return (line);
	len = ft_strlen(line) - var_len;
	cpy_line = ft_calloc(sizeof(char) * (len + 1), 1);
	if (len == 0)
		return (cpy_line);
	while (i < dollar_pos)
		cpy_line[j++] = line[i++];
	i += var_len + 1;
	while (line[i])
		cpy_line[j++] = line[i++];
	return (cpy_line);
}

char	*expand_var(t_env *env, char *line)
{
	int		i;
	int		dollar;
	char	*cpy_line;
	char	*value;

	1 && (i = 0, cpy_line = ft_strdup(line));
	while (cpy_line[i])
	{
		if (cpy_line[i] == '$')
		{
			1 && (dollar = i++, value = get_var(env, &cpy_line[i]));
			if (value)
			{
				i = i + ft_strlen_var(&cpy_line[i]);
				cpy_line = add_value(cpy_line, value, dollar);
			}
			else
				cpy_line = skip_key(cpy_line, dollar);
			continue ;
		}
		i++;
	}
	return (cpy_line);
}

void	close_fds(void)
{
	int	fds;

	fds = 3;
	while (fds <= OPEN_MAX)
	{
		close(fds);
		fds++;
	}
}
