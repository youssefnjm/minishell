/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   help_func2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 12:20:59 by mboulagh          #+#    #+#             */
/*   Updated: 2025/07/06 01:23:05 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	trim(char *str)
{
	int	i;
	int	len;

	i = 0;
	len = ft_strlen(str);
	while (is_space(str[i]))
		i++;
	while (is_space(str[len--]))
		i++;
	return (ft_strlen(str) - i);
}

void	ft_rediradd_back(t_redir **head, t_redir *node)
{
	t_redir	*tmp;

	if (!head || !node)
		return ;
	if (!(*head))
	{
		*head = node;
		return ;
	}
	tmp = *head;
	while (tmp && tmp->next != NULL)
		tmp = tmp->next;
	tmp->next = node;
}

void	ft_dataadd_back(t_data **head, t_data *node)
{
	t_data	*tmp;

	if (!head || !node)
		return ;
	if (!(*head))
	{
		*head = node;
		node->next = NULL;
		return ;
	}
	tmp = *head;
	while (tmp && tmp->next != NULL)
		tmp = tmp->next;
	tmp->next = node;
}

char	*remove_dll(char *l)
{
	char	*new_buff;
	char	active_quote;
	t_index	ix;

	1 && (ix.i = 0, ix.j = 0, active_quote = 0);
	new_buff = ft_calloc(ft_strlen(l) + 1, 1);
	while (l[ix.i])
	{
		if (active_quote == 0)
		{
			if (l[ix.i] == '$' && (l[ix.i + 1] == '\'' || l[ix.i + 1] == '\"'))
				ix.i++;
			if (l[ix.i] == '\'' || l[ix.i] == '\"')
				active_quote = l[ix.i];
			new_buff[ix.j++] = l[ix.i];
		}
		else
		{
			new_buff[ix.j++] = l[ix.i];
			if (l[ix.i] == active_quote)
				active_quote = 0;
		}
		ix.i++;
	}
	return (new_buff);
}
