/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 11:40:40 by ynoujoum          #+#    #+#             */
/*   Updated: 2025/07/06 01:20:24 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	globale_status(int val)
{
	static int	status = 0;

	if (val != -1)
		status = val;
	return (status);
}

int	globale_flag(int val)
{
	static int	sig = 0;

	if (val != -1)
		sig = val;
	return (sig);
}

void	handle_sigint(int sig)
{
	int	flag;

	flag = globale_flag(-1);
	if (sig == SIGINT)
	{
		if (flag == 0)
		{
			write(1, "\n", 1);
			rl_on_new_line();
			rl_replace_line("", 0);
			rl_redisplay();
			globale_status(1);
		}
		else
			write(1, "\n", 1);
	}
}

int	main(int ac, char **av, char **envp)
{
	char	*line;
	t_env	*env;
	t_data	*data;

	if (isatty(STDIN_FILENO) == 0)
		return (print_err(NULL, "standard input is not a terminal"), 1);
	rl_catch_signals = 0;
	env = create_env(ac, av, envp);
	while (1)
	{
		signal(SIGQUIT, SIG_IGN);
		signal(SIGINT, handle_sigint);
		line = readline("➜ minishell>");
		if (!line)
			break ;
		data = cmd_parser(env, line);
		if (data)
			start_execution(&env, &data);
		close_fds();
		free(line);
	}
	free_malloc_list(globale_status(-1));
	return (0);
}
