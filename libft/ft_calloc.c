/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboulagh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 12:26:19 by mboulagh          #+#    #+#             */
/*   Updated: 2025/04/09 12:53:53 by mboulagh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static void	ft_bzero(void *s, size_t n)
{
	while (n--)
	{
		*(unsigned char *) s = 0;
		s++;
	}
}

void	*ft_calloc(size_t count, size_t size)
{
	char	*ptr;
	size_t	all;

	all = count * size;
	ptr = (char *)ft_malloc(all);
	if (!ptr)
		free_malloc_list(1);
	ft_bzero(ptr, count * size);
	return ((void *)ptr);
}
