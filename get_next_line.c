/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hui-tinl <hui-tinl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 12:50:26 by hui-tinl          #+#    #+#             */
/*   Updated: 2026/12/08 18:42:27 by hui-tinl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*extract_line(char *stash)
{
	char	*newline;
	int		newline_len;

	if (!stash || !*stash)
		return (NULL);
	newline = ft_strchr(stash, '\n');
	if (!newline)
		newline_len = ft_strlen(stash);
	else
		newline_len = newline - stash + 1;
	return (ft_substr(stash, 0, newline_len));
}

char	*extract_remaining(char *stash)
{
	char	*newline;
	int		newline_len;
	int		start;

	if (!stash || !*stash)
		return (NULL);
	newline = ft_strchr(stash, '\n');
	if (!newline)
		start = ft_strlen(stash);
	else
		start = newline - stash + 1;
	newline_len = ft_strlen(stash) - start;
	return (ft_substr(stash, start, newline_len));
}

char	*free_stash(char *buffer, t_stash *stash)
{
	free(buffer);
	free(stash->data);
	stash->data = NULL;
	stash->len = 0;
	stash->capacity = 0;
	return (NULL);
}

int	read_to_stash(int fd, t_stash *stash, char *buffer)
{
	int	bytes_read;
	int	i;

	if (ft_strchr(stash->data, '\n'))
		return (1);
	while (1)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (0);
		if (bytes_read == 0)
			return (1);
		buffer[bytes_read] = '\0';
		if (!resize_stash(stash, stash->len + bytes_read + 1))
			return (0);
		i = 0;
		while (i <= bytes_read)
		{
			stash->data[stash->len + i] = buffer[i];
			i++;
		}
		stash->len += bytes_read;
		if (ft_strchr(buffer, '\n'))
			return (1);
	}
}

char	*get_next_line(int fd)
{
	char			*buffer;
	char			*line;
	char			*temp;
	static t_stash	stash;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	if (!read_to_stash(fd, &stash, buffer))
		return (free_stash(buffer, &stash));
	free(buffer);
	line = extract_line(stash.data);
	if (!line)
		return (free_stash(NULL, &stash));
	temp = extract_remaining(stash.data);
	if (!temp)
		return (free(line), free_stash(NULL, &stash));
	free(stash.data);
	stash.data = temp;
	stash.len = ft_strlen(temp);
	stash.capacity = stash.len + 1;
	return (line);
}
