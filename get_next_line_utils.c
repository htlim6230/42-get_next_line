/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hui-tinl <hui-tinl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 12:50:19 by hui-tinl          #+#    #+#             */
/*   Updated: 2026/12/08 17:38:32 by hui-tinl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_strlen(const char *s)
{
	int	i;

	i = 0;
	if (s == NULL)
		return (-1);
	while (s[i] != '\0')
		i++;
	return (i);
}

// int	find_newline(char *str)
// {
// 	int	i;

// 	i = 0;
// 	if (str[i] == '\0')
// 		return (i);
// 	while (str[i] != '\0')
// 	{
// 		if (str[i] == '\n')
// 			return (i);
// 		i++;
// 	}
// 	return (-1);
// }

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t			i;
	unsigned char	*ptr1;
	unsigned char	*ptr2;

	i = 0;
	if (dest == NULL && src == NULL)
	{
		return (NULL);
	}
	ptr1 = (unsigned char *)dest;
	ptr2 = (unsigned char *)src;
	while (n > i)
	{
		ptr1[i] = ptr2[i];
		i++;
	}
	return (dest);
}

char	*ft_strchr(const char *str, int c)
{
	int				i;
	unsigned char	ch;

	i = 0;
	ch = (unsigned char)c;
	if (str == NULL)
		return (NULL);
	while ((unsigned char)str[i] != '\0')
	{
		if ((unsigned char)str[i] == ch)
			return ((char *)&str[i]);
		i++;
	}
	if (ch == '\0')
		return ((char *)&str[i]);
	return (NULL);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	slen;
	size_t	i;
	char	*ptr;

	if (!s)
		return (NULL);
	slen = (size_t)ft_strlen(s);
	if ((size_t)start >= slen)
		len = 0;
	else if (len > slen - (size_t)start)
		len = slen - (size_t)start;
	ptr = malloc(len + 1);
	if (!ptr)
		return (NULL);
	i = 0;
	while (i < len && s[start + i] != '\0')
	{
		ptr[i] = s[start + i];
		i++;
	}
	ptr[i] = '\0';
	return (ptr);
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
