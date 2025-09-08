/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_var_help.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 12:24:05 by mboulagh          #+#    #+#             */
/*   Updated: 2025/07/06 01:34:11 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	ft_strlen_var(char *str)
{
	int	i;

	i = 0;
	if (str[i] && str[i] == '?')
		return (1);
	while (str[i] && ((str[i] >= 'a' && str[i] <= 'z')
			|| (str[i] >= 'A' && str[i] <= 'Z')
			|| (str[i] >= '0' && str[i] <= '9')
			|| str[i] == '_'))
	{
		i++;
	}
	return (i);
}

void	expand_ptr(char **ptr, t_env *env)
{
	int		i;
	char	*buff;

	i = 0;
	while (ptr && ptr[i])
	{
		buff = expanding(env, ptr[i]);
		ptr[i] = buff;
		i++;
	}
}

int	len_exp(t_env *env_src, char *input)
{
	int		i;
	int		cont;
	char	quotes;
	int		in_quotes;

	i = 0;
	cont = 1;
	quotes = 0;
	in_quotes = -1;
	while (input && input[i] && i < ft_strlen(input))
	{
		if (input[i] == '$' && input[i + 1] != '$')
		{
			i++;
			cont += handle_var(env_src, input, &i);
		}
		else
			1 && (cont++, i++);
	}
	return (cont);
}

int	handle_var(t_env *env_src, char *input, int *i)
{
	int		len;
	char	*buff;
	t_env	*env;

	if (input && input[*i] == '?')
	{
		return (3);
		(*i)++;
	}
	len = ft_strlen_var(&input[*i]);
	if (len == 0)
		return (1);
	buff = ft_calloc(len + 2, 1);
	ft_strlcpy(buff, &input[*i], len + 1);
	env = search_env(env_src, buff);
	*i += len;
	if (env)
		return (ft_strlen(env->value));
	return (0);
}
