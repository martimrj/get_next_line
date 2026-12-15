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

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	s = read_join(s, fd);
	if (!s)
		return (NULL);
	line = extract_line(s);
	if (!line)
	{
		free(s);
		s = NULL;
		return (NULL);
	}
	s = keep_rest(s);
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
