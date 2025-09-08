/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 12:18:18 by mboulagh          #+#    #+#             */
/*   Updated: 2025/07/06 01:39:30 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	expand_without_export(t_data *data, t_env *env)
{
	int		i;
	char	*buff;

	if (!data || !env)
		return ;
	while (data)
	{
		buff = expanding(env, data->cmd[0]);
		if (data->cmd && data->cmd[0] && !is_export(buff))
		{
			expand_ptr(data->cmd, env);
			i = 0;
			while (data->cmd[i])
			{
				data->cmd = split(data->cmd, i);
				i++;
			}
		}
		else if (data->cmd && data->cmd[0] && is_export(buff))
		{
			data->cmd[0] = buff;
		}
		data = data->next;
	}
}

char	**remove_e_dollar(t_env *env, char **ptr)
{
	int		i;
	int		count;
	char	**new_ptr;

	i = 0;
	count = 0;
	while (ptr[i])
	{
		if (len_exp(env, ptr[i]) > 1)
			count++;
		i++;
	}
	new_ptr = ft_calloc(sizeof(char *), (count + 1));
	new_ptr[count] = NULL;
	i = 0;
	count = 0;
	while (ptr[i])
	{
		if (len_exp(env, ptr[i]) > 1)
			new_ptr[count++] = ft_strdup(ptr[i]);
		i++;
	}
	return (new_ptr);
}

void	remove_export_quotes(t_env *env, t_data *head)
{
	int		i;
	t_redir	*tmp_redirs;

	if (!head)
		return ;
	while (head)
	{
		i = 0;
		if (head->cmd)
			head->cmd = remove_e_dollar(env, head->cmd);
		tmp_redirs = head->redirs;
		while (tmp_redirs)
		{
			tmp_redirs->file = replace_char(tmp_redirs->file, 2);
			tmp_redirs = tmp_redirs->next;
		}
		while (head->cmd && head->cmd[i])
		{
			head->cmd[i] = remove_quotes(head->cmd[i]);
			head->cmd[i] = replace_char(head->cmd[i], 2);
			i++;
		}
		head = head->next;
	}
}

t_data	*cmd_parser(t_env *env, char *line)
{
	t_data	*data;
	char	**ptr;

	data = NULL;
	signal(SIGINT, SIG_IGN);
	ptr = NULL;
	ptr = get_inputs(line, env);
	if (ptr == NULL)
		return (NULL);
	data = set_data(ptr, env);
	expand_without_export(data, env);
	remove_export_quotes(env, data);
	return (data);
}
