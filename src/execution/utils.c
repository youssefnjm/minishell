/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-05-30 20:14:36 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-05-30 20:14:36 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char	*ft_getcwd(void)
{
	char	*path;
	char	*tmp;

	tmp = getcwd(NULL, 0);
	if (EACCES == errno)
		return (ft_perror("getcwd", NULL), NULL);
	if (tmp == NULL)
	{
		ft_perror("getcwd", NULL);
		free_malloc_list(1);
	}
	path = ft_strdup(tmp);
	free(tmp);
	return (path);
}

int	ft_fork(int *pids, int stop)
{
	int	pid;
	int	i;

	i = 0;
	pid = fork();
	if (pid < 0)
	{
		if (pids != NULL)
		{
			while (i < stop)
			{
				kill(pids[i], SIGKILL);
				i++;
			}
		}
		ft_perror("fork", NULL);
		free_malloc_list(1);
	}
	return (pid);
}

void	ft_perror(char *cmd, char *flag)
{
	char	*msg;

	msg = ft_strjoin("minishell: ", cmd);
	if (flag)
	{
		msg = ft_strjoin(msg, ": ");
		msg = ft_strjoin(msg, flag);
	}
	perror(msg);
}

int	ft_dup2(int fd1, int fd2)
{
	int	fd;

	fd = dup2(fd1, fd2);
	if (fd < 0)
	{
		ft_perror("dup2", NULL);
		free_malloc_list(1);
	}
	return (fd);
}

int	ft_dup(int fd1)
{
	int	fd;

	fd = dup(fd1);
	if (fd < 0)
	{
		ft_perror("dup", NULL);
		free_malloc_list(1);
	}
	return (fd);
}
