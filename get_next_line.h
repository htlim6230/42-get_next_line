/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hui-tinl <hui-tinl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 12:45:38 by hui-tinl          #+#    #+#             */
/*   Updated: 2026/12/08 12:55:00 by hui-tinl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <unistd.h>
# include <stdlib.h>

typedef struct s_stash
{
	char	*data;
	size_t	len;
	size_t	capacity;
}	t_stash;

int		ft_strlen(const char *s);
// int		find_newline(char *str);
void	*ft_memcpy(void *dest, const void *src, size_t n);
char	*ft_strchr(const char *str, int c);
char	*ft_substr(char const *s, unsigned int start, size_t len);
int		read_to_stash(int fd, t_stash *stash, char *buffer);
char	*extract_line(char *stash);
char	*extract_remaining(char *stash);
char	*free_stash(char *buffer, t_stash *stash);
int		resize_stash(t_stash *stash, size_t needed);
char	*get_next_line(int fd);

#endif