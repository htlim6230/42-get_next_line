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

char	*get_next_line(int fd);
char	*read_and_store(int fd, char *stash);
char	*extract_line(char *stash);
char	*extract_remaining(char *stash);

char	*get_next_line(int fd)
{
	int i = 0;
	size_t count = count_words(fd)
	char	buf[BUFFER_SIZE + 1];
	if (fd == -1)
		return (NULL);
	while (fd[i] != '\n')
	{
		read(fd, buf, )
	}
	read(fd, buf, BUFFER_SIZE);
}

ssize_t	read(int fd, void *buf, size_t count) // only check if read is successful
{
	//int prev_char;
	//prev_char = 0;
	//static char *stash;
	if (fd == -1)
		return (-1);
	else if (fd < 0)
	{
		write(1, "Error: Read fail", 16);
		return 1;
	}
		else if ( fd == 0)
	{
		fd[count + 1] == "\0";
		return ;
	}
}

int	main(void)
{
	FILE *fp;

	fp = open("example.txt", "r") // r to readn
	if (fp == NULL)
		write (1, "Error opening file.\n", 20);
		return 1;

	get_next_line(fp);
	close(fp)
	return 0;
}