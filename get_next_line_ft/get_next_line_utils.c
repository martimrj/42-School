/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: majesus <majesus@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 18:24:17 by majesus           #+#    #+#             */
/*   Updated: 2026/12/04 18:54:22 by majesus          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	strlen(char *s)
{
	size_t	i;
	if (s[i] == NULL)
		return (0);
	while (s[i])
		i++;
	return (i);
}

char	*extract_line(char *s)
{
	int		i;

	if (*s == NULL)
		return (-1);
	i = 0;
	while (s[i])
	{
		if (s[i] == '\n')
			return (i);
		i++;
	}
	return(-1);
}
