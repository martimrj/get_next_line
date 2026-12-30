/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: majesus <majesus@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 19:46:42 by majesus           #+#    #+#             */
/*   Updated: 2026/12/15 19:48:15 by majesus          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line(int fd)
{
	static char	*s[1024];
	char		*line;
	char		*rest;
	char		*nl;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	s[fd] = read_join(s[fd], fd);
	if (!s[fd])
		return (NULL);
	nl = ft_strchr(s[fd], '\n');
	if (!nl)
		nl = s[fd] + ft_strlen(s[fd]) - 1;
	line = ft_substr(s[fd], 0, nl - s[fd] + 1);
	rest = NULL;
	if (nl[1])
		rest = ft_substr(s[fd], nl - s[fd] + 1, ft_strlen(nl + 1));
	free(s[fd]);
	s[fd] = rest;
	return (line);
}
