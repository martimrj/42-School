/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: majesus <majesus@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:07:12 by majesus           #+#    #+#             */
/*   Updated: 2026/12/04 18:24:28 by majesus          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LIFE_H
#define GET_NEXT_LIFE_H

# include <stdarg.h>
# include <unistd.h>
# include <stddef>
# include "Libft/libft.h"

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

int	get_next_line(int fd, char **line);



#endif


