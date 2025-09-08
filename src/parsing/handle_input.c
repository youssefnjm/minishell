/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_input.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 11:40:40 by ynoujoum          #+#    #+#             */
/*   Updated: 2025/07/06 01:22:58 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	count_len(char *line, int *index)
{
	int		len;
	int		i;
	char	active_quote;

	1 && (len = 0, i = *index, active_quote = 0);
	while (is_space(line[i]))
		i++;
	while (line[i])
	{
		if (active_quote == 0)
		{
			if (is_space(line[i]))
				break ;
			if (line[i] == '\'' || line[i] == '\"')
				active_quote = line[i];
		}
		else
		{
			if (line[i] == active_quote)
				active_quote = 0;
		}
		1 && (len++, i++);
	}
	return (*index = i, len);
}

static void	get_help(char **line, int *len)
{
	*line = ft_strtrim(*line, " ");
	*line = add_space(*line);
	*line = remove_dll(*line);
	*len = ft_count_words(*line);
}

char	**new_split(char *input)
{
	int		len;
	char	**new_ptr;
	int		i;
	int		k;
	int		word_len;

	len = ft_count_words(input);
	new_ptr = ft_calloc(sizeof(char *), (len + 1));
	i = 0;
	k = 0;
	while (i < len)
	{
		word_len = count_len(input, &k);
		new_ptr[i] = ft_calloc(word_len + 1, 1);
		ft_strlcpy(new_ptr[i++], input + (k - word_len), word_len + 1);
	}
	new_ptr[i] = NULL;
	return (new_ptr);
}

char	**split(char **ptr, int ps)
{
	int		i;
	int		j;
	char	**buff;
	char	**new_ptr;
	int		word;

	1 && (i = 0, buff = NULL, new_ptr = NULL);
	if (!ptr || ps < 0 || ps >= ac_split(ptr) || ft_count_words(ptr[ps]) <= 1)
		return (ptr);
	buff = new_split(ptr[ps]);
	word = ac_split(buff);
	new_ptr = ft_calloc(sizeof(char *), (ac_split(ptr)+ word));
	while (i < ps)
	{
		new_ptr[i] = ft_strdup(ptr[i]);
		i++;
	}
	j = 0;
	while (j < word)
		new_ptr[i++] = ft_strdup(buff[j++]);
	j = ps + 1;
	while (j < ac_split(ptr))
		new_ptr[i++] = ft_strdup(ptr[j++]);
	new_ptr[i] = NULL;
	return (new_ptr);
}

char	**get_inputs(char *line, t_env *env)
{
	char	**ptr;
	int		i;
	int		len;
	int		my;
	int		k;

	env = NULL;
	1 && (ptr = NULL, i = 0, k = 0);
	if (trim(line) > 0)
		add_history(line);
	if (!check_quotes(line))
		return (print_syntax_error("quotes"), NULL);
	get_help(&line, &len);
	ptr = ft_calloc(sizeof(char *), (len + 1));
	ptr[len] = NULL;
	while (len--)
	{
		my = count_len(line, &k);
		ptr[i] = ft_calloc(my + 1, 1);
		ft_strlcpy(ptr[i++], line + (k - my), my + 1);
	}
	if (!check_error(ptr))
		return (NULL);
	return (ptr);
}
