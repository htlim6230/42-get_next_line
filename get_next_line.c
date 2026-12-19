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

int	resize_stash(t_stash *stash, size_t needed)
{
	char	*new_data;
	size_t	new_capacity;

	if (needed <= stash->capacity)
		return (1);
	new_capacity = stash->capacity;
	if (new_capacity == 0)
		new_capacity = 1;
	while (new_capacity < needed)
		new_capacity *= 2;
	new_data = malloc(new_capacity);
	if (!new_data)
		return (0);
	if (stash->data)
		ft_memcpy(new_data, stash->data, stash->len + 1);
	else
		new_data[0] = '\0';
	free(stash->data);
	stash->data = new_data;
	stash->capacity = new_capacity;
	return (1);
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
