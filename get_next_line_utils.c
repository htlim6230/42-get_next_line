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
