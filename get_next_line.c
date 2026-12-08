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


char	*get_next_line(int fd)
{
	char	buf[BUFFER_SIZE + 1];
	if (fd == -1)
		return (NULL);
	read(fd, buf, BUFFER_SIZE);
}

ssize_t	read(int fd, void *buf, size_t count)
{
	if (fd == -1)
		return (-1);
	else
		while (fd)
}

int	main(void)
{
	int	fd;

	get_next_line(0);