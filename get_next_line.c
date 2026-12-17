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
	int		i;
	int		newline_len;
	char	*first_newline;

	i = 0;
	if (!stash || !*stash)
		return (NULL);
	newline_len = find_newline(stash) //+ 2; 
	//first_newline = (char *)malloc(sizeof(char) * newline_len);
	if (newline_len == -1)
		newline_len = ft_strlen(stash);
	else
		newline_len++;
	return(ft_substr(stash, 0, newline_len));
	// if (!first_newline)
	// 	return (NULL);
	// while ((newline_len - 1) > i)
	// {
	// 	first_newline[i] = stash[i];
	// 	i++;
	// }
	// first_newline[newline_len - 1] = '\0';
	// return (first_newline);
}

char	*extract_remaining(char *stash)
{
	int		i;
	int		newline_len;
	int		stash_len;
	char	*remaining;
	int		start;

	if (stash == NULL || stash[0] == '\0')
		return (NULL);
	start = find_newline(stash);
	if (start == -1)
		start = ft_strlen(stash);
	else
		start++;
	newline_len = ft_strlen(stash) - start;
	return (ft_substr(stash, start, newline_len));
	// newline_len = find_newline(stash);
	// if (newline_len == (int)ft_strlen(stash))
	// 	return (NULL);
	// stash_len = ft_strlen(stash) - (newline_len + 1);
	// remaining = malloc(sizeof(char) * (stash_len + 1));
	// if (!remaining)
	// 	return (NULL);
	// i = 0;
	// while (i < stash_len)
	// {
	// 	remaining[i] = stash[newline_len + 1 + i];
	// 	i++;
	// }
	// remaining[stash_len] = '\0';
	// return (remaining);
}

char	*free_stash(char *buffer, char **stash)
{
	free(*stash);
	*stash = NULL;
	free(buffer);
	return (NULL);
}

int	*read_to_stash(int fd, char **stash, char *buffer)
{
	char	*temp;
	int	bytes_read;

	bytes_read = 1;
	while (!ft_strchr(stash, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buf, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free_stash(buf, &stash));
		if (bytes_read == 0)
			break ;
		buf[bytes_read] = '\0';
		temp = ft_strjoin(stash, buf);
		if (!temp)
			return (-1);
		free(*stash);
		*stash = temp;
	}
	return (0);
}

char	*get_next_line(int fd)
{
	char		*buffer;
	char		*line;
	char		*temp;
	static char	*stash;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	if (read_to_stash(fd, &stash, buffer) == -1)
		return (free_stash(buffer, &stash));
	free(buffer);
	line = extract_line(stash);
	if (!line)
		return (free_stash(NULL, &stash));
	temp = extract_remaining(stash);
	if (!temp)
		return (free(line), free_stash(NULL, &stash));
	free(stash);
	stash = temp;
	return (line);
}

char	*get_next_line(int fd)
{
	char		*buffer;
	char		*line;
	char		*temp;
	static char	*stash;
	int			bytes_read;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	bytes_read = 1;
	while (!ft_strchr(stash, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free_stash(buffer, &stash));
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		temp = ft_strjoin(stash, buffer);
		if (!temp)
			return (free_stash(buffer, &stash));
		free(stash);
		stash = temp;
	}
	free(buffer);
	line = extract_line(stash);
	free ?
	temp = extract_remaining(stash);
	free ?
	return (line);
}