/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: majesus <majesus@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:22:37 by majesus           #+#    #+#             */
/*   Updated: 2026/12/11 15:40:18 by majesus          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "get_next_line.h"

int	get_next_line(int fd, char **line)
{
	char stored[BUFFER_SIZE + 1];
	int						i;
	char				*temp;
	static char			   *s;

	if (fd < 0 || line == NULL)
		return (-1);
	i = read(fd, stored, BUFFER_SIZE);
	while (i > 0)
	{
		stored[i] = '\0';
		if (s == NULL)
			return (extract_line(s));
		temp = ...(s, stored);
		if (!temp)
			return (-1);
		free(s);
		s = temp;

		if (...(s, '\n'))
			break;
	}
	if (i < 0)
		return (-1);
	if (i == 0 && (s == NULL || s[0] == '\0' ))
		return (0);
	return (extract_line);
}
