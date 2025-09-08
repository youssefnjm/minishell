/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_data.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 12:18:18 by mboulagh          #+#    #+#             */
/*   Updated: 2025/07/05 16:25:34 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static int	is_ambiguous_redir(char *str, t_env *env)
{
	char	*buff;

	if (!str || !*str || !env)
		return (1);
	buff = expanding(env, str);
	if (words(buff) > 1 || words(buff) == 0)
		return (1);
	return (0);
}

static void	add_redir(char **ptr, int *position, t_redir **redir, t_env *env)
{
	int		j;
	t_redir	*tmp_redir;

	1 && (j = *position, tmp_redir = ft_calloc(sizeof(t_redir), 1));
	1 && (tmp_redir->file = ft_strdup(ptr[j + 1]), tmp_redir->next = NULL
		, tmp_redir->file = remove_quotes(ptr[j + 1]));
	if (ft_strcmp(ptr[j], "<<") == 0)
	{
		tmp_redir->type = REDIR_HEREDOC;
		has_quotes(ptr[j + 1], &tmp_redir->quotes);
	}
	else
	{
		tmp_redir->is_a = is_ambiguous_redir(ptr[j + 1], env);
		if (!tmp_redir->is_a)
			tmp_redir->file = expanding(env, tmp_redir->file);
		if (ft_strcmp(ptr[j], "<") == 0)
			tmp_redir->type = REDIR_IN;
		else if (ft_strcmp(ptr[j], ">") == 0)
			tmp_redir->type = REDIR_OUT;
		else if (ft_strcmp(ptr[j], ">>") == 0)
			tmp_redir->type = REDIR_APPEND;
	}
	ft_rediradd_back(redir, tmp_redir);
	*position = j + 2;
}

static	void	full(char **ptr, t_index *index, t_data *head, int count_cmd)
{
	int	k;
	int	j;

	k = 0;
	j = index->j;
	head->cmd = ft_calloc(sizeof(char *), (count_cmd + 1));
	while (index->i < j)
	{
		if (is_redirection(ptr[index->i]))
			index->i += 2;
		else
			head->cmd[k++] = ft_strdup(ptr[index->i++]);
	}
	head->cmd[k] = NULL;
	head->next = NULL;
}

t_data	*set_data(char **ptr, t_env *env)
{
	t_data	*head_data;
	t_data	*data_tmp;
	int		count_cmd;
	t_index	index;

	1 && (index.i = 0, head_data = NULL);
	while (ptr[index.i])
	{
		1 && (count_cmd = 0, data_tmp = ft_calloc(sizeof(t_data), 1));
		index.j = index.i;
		while (ptr && ptr[index.j] && ft_strcmp(ptr[index.j], "|"))
		{
			if (is_redirection(ptr[index.j]))
				add_redir(ptr, &index.j, &data_tmp->redirs, env);
			else
				1 && (count_cmd++, index.j++);
		}
		full(ptr, &index, data_tmp, count_cmd);
		ft_dataadd_back(&head_data, data_tmp);
		if (ptr[index.i] && ft_strcmp(ptr[index.i], "|") == 0)
			1 && (index.i++, data_tmp->pipe = 1);
	}
	return (hundle_export(head_data, env), head_data);
}
