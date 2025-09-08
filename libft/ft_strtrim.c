/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynoujoum <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-04-09 11:53:45 by ynoujoum          #+#    #+#             */
/*   Updated: 2025-04-09 11:53:45 by ynoujoum         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static	int	in(char *set, char s1)
{
	while (*set && s1 != *set)
		set++;
	return (*set == s1);
}

char	*ft_strtrim(char *s1, char *set)
{
	int	first;
	int	last;

	if (!s1 || !set)
		return (ft_strdup(""));
	first = 0;
	last = ft_strlen(s1);
	while (s1[first] && in(set, s1[first]))
		first++;
	if (s1[first] == '\0')
		return (ft_strdup(""));
	while (last > first && in(set, s1[last - 1]))
		last--;
	return (ft_substr(s1, first, last - first));
}
