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

int ft_strlen(const char *s)
{
	int	i;

	i = 0;
	if (s == NULL)
		return (-1);
	while (s[i] != '\0')
		i++;
	return (i);
}

int	find_newline(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '\0')
		return (i);
	while (str[i] != '\0')
	{
		if (str[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

char *ft_strchr(const char *str, int c)
{
	int i;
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

char	*ft_strjoin(char const *s1, char const *s2)
{
	char *joined;
	int i;

	i = 0;
	if (!s2)
		return (NULL);
	if (!s1)
		s1 = "";
	joined = (char *)malloc(sizeof (char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!joined)
		return (NULL);
	while (ft_strlen(s1) > i)
	{
		joined[i] = s1[i];
		i++;
	}
	while (ft_strlen(s2) > i)
	{
		joined[i] = s2[i];
		i++;
	}
	joined[ft_strlen(s1) + ft_strlen(s2)]= '\0';
	return (joined);
}

char *ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t slen;
	char *ptr;

	if (!s)
		return (NULL);
	slen = ft_strlen(s);
	if (start >= slen)
	{
		ptr = malloc(sizeof(char) * 1);
		if (!ptr)
			return (NULL);
		ptr[0] = '\0';
		return (ptr);
	}
	if (len > (slen - start))
		len = slen - start;
	ptr = (char *)malloc(len + 1);
	if (!ptr)
		return (NULL);
	ft_memcpy(ptr, s + start, len);
	ptr[len] = '\0';	
	return (ptr);
}



• ft_strjoin_free: Unlike standard libft's ft_strjoin, your helper must handle stash == NULL (on the very first call) and free the old stash before returning the newly allocated combined string, otherwise every read iteration will leak memory.
• BUFFER_SIZE edge cases: Make sure to test with BUFFER_SIZE=1, BUFFER_SIZE=42, and huge values like BUFFER_SIZE=10000000 (which is why buf should be allocated with malloc instead of a stack array char buf[BUFFER_SIZE + 1], avoiding stack overflow).


• Why static fits: A static variable is initialized once and stays alive for the whole program, so whatever leftover bytes you save in stash are still there the next time the function runs.
• Scope stays local: Declaring static char *stash; inside a function keeps its name hidden inside that function while preserving its contents across calls.
• Heap vs. static pointer: Even when stash itself is a static pointer, any memory you malloc for it lives on the heap until you free or update it.