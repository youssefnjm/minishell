/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipes_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-05-06 17:31:20 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-05-06 17:31:20 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	handle_pipes(int **fds, int pipe_count, int i)
{
	int	j;

	if (i > 0)
		ft_dup2(fds[i - 1][0], STDIN_FILENO);
	if (i < pipe_count)
		ft_dup2(fds[i][1], STDOUT_FILENO);
	j = 0;
	while (j < pipe_count)
	{
		close(fds[j][0]);
		close(fds[j][1]);
		j++;
	}
}

int	**create_pipes(t_data *data, int *pipe_count)
{
	int	**fds;
	int	i;

	while (data)
	{
		if (data->pipe)
			(*pipe_count)++;
		data = data->next;
	}
	1 && (fds = ft_calloc(sizeof(int *), (*pipe_count)), i = -1);
	while (++i < (*pipe_count))
	{
		fds[i] = ft_calloc(sizeof(int), 2);
		if (!fds[i] || pipe(fds[i]) < 0)
		{
			ft_perror("pipe", NULL);
			while (--i >= 0)
			{
				close(fds[i][0]);
				close(fds[i][1]);
			}
			free_malloc_list(1);
		}
	}
	return (fds);
}
