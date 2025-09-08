/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-04-21 18:09:59 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-04-21 18:09:59 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	print_err(char *var, char *msg)
{
	int	fd_stdout;

	fd_stdout = ft_dup(STDOUT_FILENO);
	ft_dup2(STDERR_FILENO, STDOUT_FILENO);
	if (var)
		printf("minishell: %s: %s\n", var, msg);
	else
		printf("minishell: %s\n", msg);
	ft_dup2(fd_stdout, STDOUT_FILENO);
	close(fd_stdout);
}

void	print_err_vars(char *cmd, char *var)
{
	int	fd_stdout;

	fd_stdout = ft_dup(STDOUT_FILENO);
	ft_dup2(STDERR_FILENO, STDOUT_FILENO);
	if (var)
		printf("minishell: %s: '%s': not a valid identifie\n", cmd, var);
	ft_dup2(fd_stdout, STDOUT_FILENO);
	close(fd_stdout);
}

void	print_err_env(char *var)
{
	int	fd_stdout;

	fd_stdout = ft_dup(STDOUT_FILENO);
	ft_dup2(STDERR_FILENO, STDOUT_FILENO);
	if (var)
		printf("minishell: env: '%s': No such file or directory\n", var);
	ft_dup2(fd_stdout, STDOUT_FILENO);
	close(fd_stdout);
}

void	print_err_cd(char *var, char *msg)
{
	int	fd_stdout;

	fd_stdout = ft_dup(STDOUT_FILENO);
	ft_dup2(STDERR_FILENO, STDOUT_FILENO);
	if (var)
		printf("minishell: cd: %s: %s\n", var, msg);
	ft_dup2(fd_stdout, STDOUT_FILENO);
	close(fd_stdout);
}

void	print_err_exit(char *var)
{
	int	fd_stdout;

	fd_stdout = ft_dup(STDOUT_FILENO);
	ft_dup2(STDERR_FILENO, STDOUT_FILENO);
	if (var)
		printf("minishell: exit: '%s': numeric argument required\n", var);
	ft_dup2(fd_stdout, STDOUT_FILENO);
	close(fd_stdout);
}
