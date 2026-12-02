/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abbensli <abbensli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 19:05:55 by abbensli          #+#    #+#             */
/*   Updated: 2026/11/30 19:40:30 by abbensli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_join_free(char *leftover, char *buf)
{
	char	*new_leftover;
	size_t	i;
	size_t	j;

	if (!buf)
		return (NULL);
	new_leftover = malloc(ft_len(leftover) + ft_len(buf) + 1);
	if (!new_leftover)
		return (free(leftover), NULL);
	i = 0;
	while (leftover && leftover[i])
	{
		new_leftover[i] = leftover[i];
		i++;
	}
	j = 0;
	while (buf[j])
	{
		new_leftover[i + j] = buf[j];
		j++;
	}
	new_leftover[i + j] = '\0';
	free(leftover);
	return (new_leftover);
}

static char	*fill_leftover(int fd, char *leftover)
{
	char	*buf;
	int		bytes_read;

	buf = malloc((size_t)BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	bytes_read = 1;
	while (!has_newline(leftover))
	{
		bytes_read = read(fd, buf, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free(buf), free(leftover), NULL);
		if (bytes_read == 0)
			break ;
		buf[bytes_read] = '\0';
		leftover = ft_join_free(leftover, buf);
		if (!leftover)
			return (free(buf), NULL);
	}
	free(buf);
	return (leftover);
}

static char	*extract_line(char *leftover)
{
	char	*line;
	size_t	len;
	size_t	i;

	if (!leftover || !*leftover)
		return (NULL);
	len = line_len(leftover);
	line = malloc(sizeof(char) * (len + 1));
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = leftover[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

static char	*trim_leftover(char *leftover, char *line)
{
	char	*new_leftover;
	size_t	i;
	size_t	index;
	size_t	new_len;

	if (!leftover)
		return (NULL);
	index = line_len(line);
	new_len = remain_len(leftover, index);
	if (new_len == 0)
		return (free(leftover), NULL);
	new_leftover = malloc(sizeof(char) * (new_len + 1));
	if (!new_leftover)
		return (free(leftover), NULL);
	i = 0;
	while (i < new_len)
	{
		new_leftover[i] = leftover[index];
		index++;
		i++;
	}
	new_leftover[i] = '\0';
	free(leftover);
	return (new_leftover);
}

char	*get_next_line(int fd)
{
	static char	*leftover;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	leftover = fill_leftover(fd, leftover);
	if (!leftover)
		return (NULL);
	line = extract_line(leftover);
	if (!line)
		return (free(leftover), leftover = NULL, NULL);
	leftover = trim_leftover(leftover, line);
	return (line);
}
