/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_env.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-04-08 10:13:25 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-04-08 10:13:25 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static	void	fill_key_value(char *str, t_env *node)
{
	int	i;
	int	j;

	i = 0;
	while (str[i] != '\0' && str[i] != '=')
		1 && (node->key[i] = str[i], i++);
	j = i + 1;
	i = 0;
	while (str[j] != '\0')
		node->value[i++] = str[j++];
	node->has_value = 1;
	node->visible = 1;
	node->special = 0;
}

static	t_env	*create_node(char *str)
{
	t_env	*node;
	int		i;
	int		j;

	i = 0;
	if (ft_strncmp(str, "OLDPWD", 6) == 0 || ft_strncmp(str, "PWD", 3) == 0)
		return (NULL);
	node = ft_calloc(sizeof(t_env), 1);
	if (!node)
		return (NULL);
	while (str[i] != '\0' && str[i] != '=')
		i++;
	node->key = ft_calloc(sizeof(char) * (i + 1), 1);
	if (!node->key)
		return (NULL);
	j = i + 1;
	while (str[j] != '\0')
		j++;
	node->value = ft_calloc(sizeof(char) * (j + 1), 1);
	if (!node->value)
		return (NULL);
	fill_key_value(str, node);
	node->next = NULL;
	return (node);
}

void	ft_lstadd_back(t_env **head, t_env *node)
{
	t_env	*tmp;

	if (!head || !node)
		return ;
	if (!(*head))
	{
		*head = node;
		return ;
	}
	tmp = *head;
	while (tmp->next != NULL)
		tmp = tmp->next;
	tmp->next = node;
}

t_env	*create_env(int ac, char **av, char	**envp)
{
	int		i;
	t_env	*head;
	t_env	*node;

	((void)ac, (void)av);
	1 && (i = 0, head = NULL);
	if (!envp || !*envp || envp[0] == NULL)
		env_backup(&head);
	else
	{
		while (envp[i] != NULL)
		{
			node = create_node(envp[i]);
			if (node)
				ft_lstadd_back(&head, node);
			i++;
		}
	}
	set_special_var(&head);
	return (head);
}

t_env	*search_env(t_env *env, char *key)
{
	t_env	*current;

	current = env;
	while (current != NULL)
	{
		if (current->visible && ft_strcmp(current->key, key) == 0)
			return (current);
		current = current->next;
	}
	return (current);
}
