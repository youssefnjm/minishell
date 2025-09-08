/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_redirection.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-04-20 15:48:17 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-04-20 15:48:17 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h" 

static int	open_tmp_file(t_redir *current)
{
	ft_dup2(current->fd, 0);
	close(current->fd);
	return (0);
}

static	int	check_outfile(t_redir *current)
{
	if (current->type == REDIR_OUT)
		current->fd = open(current->file, O_WRONLY | O_TRUNC | O_CREAT, 0644);
	else
		current->fd = open(current->file, O_WRONLY | O_APPEND | O_CREAT, 0644);
	if (current->fd < 0)
	{
		ft_perror(current->file, NULL);
		free_malloc_list(1);
	}
	ft_dup2(current->fd, 1);
	return (0);
}

static	int	check_infile(t_redir *current)
{
	if (access(current->file, R_OK) != 0)
		return (ft_perror(current->file, NULL), 1);
	current->fd = open(current->file, O_RDONLY);
	if (current->fd < 0)
	{
		ft_perror(current->file, NULL);
		free_malloc_list(1);
	}
	ft_dup2(current->fd, 0);
	close(current->fd);
	return (0);
}

int	redirection(t_data *data)
{
	t_redir	*current;
	int		res;

	res = 1;
	current = data->redirs;
	while (current != NULL)
	{
		if (current->is_a == 1)
		{
			print_err(current->file, "ambiguous redirect");
			return (1);
		}
		if (current->type == REDIR_IN)
			res = check_infile(current);
		else if (current->type == REDIR_OUT || current->type == REDIR_APPEND)
			res = check_outfile(current);
		else if (current->type == REDIR_HEREDOC)
			res = open_tmp_file(current);
		if (res == 1)
			return (1);
		current = current->next;
	}
	return (0);
}
