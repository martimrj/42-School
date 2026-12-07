/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: majesus <majesus@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:22:37 by majesus           #+#    #+#             */
/*   Updated: 2026/12/04 18:58:04 by majesus          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "get_next_line.h"

int	get_next_line(int fd, char **line)
{
	char BUF[BUFFER_SIZE + 1];
	int						i;
	char				*temp;
	static char			   *s;

	if (fd < 0 || line == NULL)
		return (-1);
	i = read(fd, BUF, BUFFER_SIZE);
	while (i > 0)
	{
		BUF[i] = '\0';
		if (s == NULL)
			return (extract_line(s));
		temp = ...(s, BUF);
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
