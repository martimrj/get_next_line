/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: majesus <majesus@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 19:46:11 by majesus           #+#    #+#             */
/*   Updated: 2026/12/15 19:46:25 by majesus          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
		i++;
	return (i);
}

char	*ft_grow(char *s, size_t len, size_t *cap)
{
	char	*new;
	size_t	i;

	if (s && len + BUFFER_SIZE + 1 <= *cap)
		return (s);
	while (*cap < len + BUFFER_SIZE + 1)
		*cap *= 2;
	new = malloc(*cap);
	if (!new)
	{
		free(s);
		return (NULL);
	}
	i = 0;
	while (i < len)
	{
		new[i] = s[i];
		i++;
	}
	new[i] = '\0';
	free(s);
	return (new);
}

char	*ft_strchr(char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s)
	{
		if (*s == (char)c)
			return (s);
		s++;
	}
	if ((char)c == '\0')
		return (s);
	return (NULL);
}

char	*read_join(char *s, int fd)
{
	size_t	len;
	size_t	cap;
	ssize_t	bytes;

	len = ft_strlen(s);
	cap = len + 1;
	if (ft_strchr(s, '\n'))
		return (s);
	while (1)
	{
		s = ft_grow(s, len, &cap);
		if (!s)
			return (NULL);
		bytes = read(fd, s + len, BUFFER_SIZE);
		if (bytes <= 0)
			break ;
		s[len + bytes] = '\0';
		if (ft_strchr(s + len, '\n'))
			break ;
		len += bytes;
	}
	if (bytes >= 0 && s[0])
		return (s);
	free(s);
	return (NULL);
}

char	*ft_substr(char *s, size_t start, size_t len)
{
	char	*sub;
	size_t	i;

	sub = malloc(len + 1);
	if (!sub)
		return (NULL);
	i = 0;
	while (i < len && s[start + i])
	{
		sub[i] = s[start + i];
		i++;
	}
	sub[i] = '\0';
	return (sub);
}
