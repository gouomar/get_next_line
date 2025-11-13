/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gomar <gomar@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 15:48:03 by gomar             #+#    #+#             */
/*   Updated: 2025/11/13 01:20:09 by gomar            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_read_and_fill_save(int fd, char *save)
{
	char	*read_buffer;
	int		bytes_read;

	read_buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!read_buffer)
		return (NULL);
	bytes_read = 1;
	while (!ft_strchr(save, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, read_buffer, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(read_buffer);
			return (NULL);
		}
		if (bytes_read == 0)
			break ;
		read_buffer[bytes_read] = '\0';
		save = ft_strjoin_and_free(save, read_buffer);
	}
	free(read_buffer);
	return (save);
}

static char	*ft_extract_line_from_save(char *save)
{
	char	*line;
	int		i;
	int		len;

	i = 0;
	if (!save[i])
		return (NULL);
	while (save[i] && save[i] != '\n')
		i++;
	if (save[i] == '\n')
		i++;
	len = i;
	line = malloc(sizeof(char) * (len + 1));
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = save[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

static char	*ft_update_save(char *old_save)
{
	char	*new_save;
	int		i;
	int		j;

	i = 0;
	while (old_save[i] && old_save[i] != '\n')
		i++;
	if (!old_save[i])
	{
		free(old_save);
		return (NULL);
	}
	i++;
	new_save = malloc(ft_strlen(old_save) - i + 1);
	if (!new_save)
	{
		free(old_save);
		return (NULL);
	}
	j = 0;
	while (old_save[i])
		new_save[j++] = old_save[i++];
	new_save[j] = '\0';
	free(old_save);
	return (new_save);
}

char	*get_next_line(int fd)
{
	static char	*save[FD_MAX];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= FD_MAX)
		return (NULL);
	save[fd] = ft_read_and_fill_save(fd, save[fd]);
	if (!save[fd])
		return (NULL);
	line = ft_extract_line_from_save(save[fd]);
	save[fd] = ft_update_save(save[fd]);
	return (line);
}
