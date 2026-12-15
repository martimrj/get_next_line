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


#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*s[1024];
	char		*line;

	if ((fd < 0 && fd > 1024)|| BUFFER_SIZE <= 0)
		return (NULL);
	s[fd] = read_join(s[fd], fd);
	if (!s[fd])
		return (NULL);
	line = extract_line(s[fd]);
	if (!line)
	{
		free(s[fd]);
		s[fd] = NULL;
		return (NULL);
	}
	s[fd] = keep_rest(s[fd]);
	return (line);
}

char	*keep_rest(char *s)
{
	char	*rest;
	size_t	i;
	size_t	j;

	i = 0;
	while (s[i] && s[i] != '\n')
		i++;
	if (!s[i] || !s[i + 1])
	{
		free(s);
		return (NULL);
	}
	i++;
	rest = malloc(ft_strlen(s) - i + 1);
	if (!rest)
	{
		free(s);
		return (NULL);
	}
	j = 0;
	while (s[i])
		rest[j++] = s[i++];
	rest[j] = '\0';
	free(s);
	return (rest);
}
