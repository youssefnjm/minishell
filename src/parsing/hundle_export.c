/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hundle_export.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 12:19:39 by mboulagh          #+#    #+#             */
/*   Updated: 2025/07/05 16:08:39 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static	int	is_valid(char *str)
{
	int	i;

	i = 0;
	if ((str[i] >= '0' && str[i] <= '9') || str[i] == '=' || str[i] == '\0')
		return (0);
	while (str[i] && str[i] != '=')
	{
		if (str[i] == '+' && str[i + 1] == '=')
			return (1);
		if (!((str[i] == '_')
				|| (str[i] >= '0' && str[i] <= '9')
				|| (str[i] >= 'a' && str[i] <= 'z')
				|| (str[i] >= 'A' && str[i] <= 'Z')))
			return (0);
		i++;
	}
	return (1);
}

void	has_quotes(char *input, int *flag)
{
	int	i;

	i = 0;
	while (input[i])
	{
		if (input[i] == '\'' || input[i] == '"')
		{
			*flag = 1;
			return ;
		}
		i++;
	}
	*flag = 0;
}

int	has_equal(char *input, char c)
{
	int		i;
	char	quotes;

	i = 0;
	while (input[i])
	{
		if (input[i] == '\'' || input[i] == '"')
		{
			quotes = input[i++];
			while (input[i] && input[i] != quotes)
				i++;
			i++;
		}
		else
		{
			while (input[i] && input[i] != '"' && input[i] != '\'')
			{
				if (input[i] == c)
					return (i + 1);
				i++;
			}
		}
	}
	return (0);
}

int	h_exp_help(t_data *head, int *flag, int *index, t_env *env)
{
	int	i;

	*flag = 0;
	i = *index;
	if (head->cmd && head->cmd[0] && is_export(head->cmd[0]))
		has_quotes(head->cmd[0], flag);
	if (!has_equal(head->cmd[i], '=') || *flag == 1)
	{
		head->cmd[i] = expanding(env, head->cmd[i]);
		head->cmd = split(head->cmd, i++);
		*index = i;
		return (0);
	}
	else
	{
		*index = i;
		return (1);
	}
}

void	hundle_export(t_data *head, t_env *env)
{
	int		flag;
	int		i;
	char	*b_e;

	while (head)
	{
		i = 1;
		while (head->cmd && head->cmd[0] && head->cmd[i])
		{
			if (h_exp_help(head, &flag, &i, env))
			{
				b_e = ft_calloc(has_equal(head->cmd[i], '=') + 1, 1);
				ft_strlcpy(b_e, head->cmd[i],
					has_equal(head->cmd[i], '='));
				flag = (has_equal(b_e, '$') || !is_valid(b_e));
				head->cmd[i] = expanding(env, head->cmd[i]);
				if (flag == 0)
					has_quotes(b_e, &flag);
				if (flag != 0)
					head->cmd = split(head->cmd, i);
				i++;
			}
		}
		head = head->next;
	}
}
