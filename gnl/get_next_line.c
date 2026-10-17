/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdadak <sdadak@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 09:24:01 by sdadak            #+#    #+#             */
/*   Updated: 2025/08/04 16:19:29 by sdadak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	read_to_stash(char **stash, int fd)
{
	char	*buffer;
	char	*temp;
	ssize_t	bytes_read;

	buffer = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
		return (free(*stash), *stash = NULL, -1);
	while (!ft_strchr(*stash, '\n'))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free(*stash), free(buffer), *stash = NULL, -1);
		if (bytes_read == 0)
			return (free(buffer), (*stash)[0] != '\0');
		buffer[bytes_read] = '\0';
		temp = ft_strjoin(*stash, buffer);
		if (!temp)
			return (free(*stash), free(buffer), *stash = NULL, -1);
		free(*stash);
		*stash = temp;
	}
	return (free(buffer), 2);
}

static char	*ft_line(char **stash)
{
	char	*line;
	char	*new_stash;
	int		i;

	i = 0;
	while ((*stash)[i] != '\n')
		i++;
	line = ft_substr(*stash, 0, i + 1);
	if (!line)
		return (free(*stash), *stash = NULL, NULL);
	if ((*stash)[i] == '\n' && !(*stash)[i + 1])
		return (free(*stash), *stash = NULL, line);
	new_stash = ft_substr(*stash, i + 1, ft_strlen(*stash) - i - 1);
	free(*stash);
	if (!new_stash)
		return (free(line), *stash = NULL, NULL);
	*stash = new_stash;
	return (line);
}

int	get_next_line_status(int fd, char **line)
{
	static char	*stash;
	int			ctrl;

	if (!line)
		return (-1);
	*line = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (free(stash), stash = NULL, -1);
	if (!stash)
		stash = ft_strdup("");
	if (!stash)
		return (-1);
	ctrl = read_to_stash(&stash, fd);
	if (ctrl <= 0)
		return (free(stash), stash = NULL, ctrl);
	if (ctrl == 1)
		return (*line = stash, stash = NULL, 1);
	*line = ft_line(&stash);
	if (!*line)
		return (-1);
	return (1);
}

char	*get_next_line(int fd)
{
	char	*line;

	if (get_next_line_status(fd, &line) != 1)
		return (NULL);
	return (line);
}

void	get_next_line_reset(void)
{
	char	*line;

	get_next_line_status(-1, &line);
}
