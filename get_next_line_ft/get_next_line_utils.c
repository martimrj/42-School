/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: majesus <majesus@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 18:24:17 by majesus           #+#    #+#             */
/*   Updated: 2026/12/11 16:21:17 by majesus          ###   ########.fr       */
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
/*
Recebe o acumulado (Static)
Cria uma buffer temporario
Le o ficheiro e mete o no buffer temporario
*/
char	*read_join(char *s, int fd)
{
	char	*stored;
	int		i;

	stored = NULL;
	if (fd < 0 || !stored)
		return (-1);
	i = 0;
	while (s[i] != '\n')
	{

	}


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
