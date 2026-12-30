/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: majesus <majesus@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:22:37 by majesus           #+#    #+#             */
/*   Updated: 2026/12/15 19:05:28 by majesus          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*s;
	char		*line;
	char		*rest;
	char		*nl;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	s = read_join(s, fd);
	if (!s)
		return (NULL);
	nl = ft_strchr(s, '\n');
	if (!nl)
		nl = s + ft_strlen(s) - 1;
	line = ft_substr(s, 0, nl - s + 1);
	rest = NULL;
	if (nl[1])
		rest = ft_substr(s, nl - s + 1, ft_strlen(nl + 1));
	free(s);
	s = rest;
	return (line);
}
