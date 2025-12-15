/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiacome <pgiacome@student.42porto.co      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 15:53:56 by pgiacome          #+#    #+#             */
/*   Updated: 2025/11/03 15:54:16 by pgiacome         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*read_to_resto(int fd, char *resto)
{
	char	*buffer;
	int		bytes;
	char	*temp;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	bytes = 1;
	while (bytes > 0 && !ft_strchr(resto, '\n'))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes == -1)
		{
			free(buffer);
			free(resto);
			return (NULL);
		}
		buffer[bytes] = '\0';
		temp = ft_strjoin(resto, buffer);
		free(resto);
		resto = temp;
	}
	free(buffer);
	return (resto);
}

static char	*extract_line(char *resto)
{
	char	*c_newline;
	char	*linha;
	int		pos;

	if (!resto || !*resto)
		return (NULL);
	c_newline = ft_strchr(resto, '\n');
	if (c_newline)
	{
		pos = c_newline - resto;
		linha = ft_substr(resto, 0, pos + 1);
		return (linha);
	}
	return (ft_strdup(resto));
}

static char	*clean_resto(char *resto)
{
	char	*c_newline;
	char	*temp;
	int		pos;

	c_newline = ft_strchr(resto, '\n');
	if (c_newline)
	{
		pos = c_newline - resto;
		temp = ft_substr(resto, pos + 1, ft_strlen(resto) - pos - 1);
		free(resto);
		return (temp);
	}
	free(resto);
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*resto[1024];
	char		*linha;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 1024)
		return (NULL);
	if (!resto[fd])
		resto[fd] = ft_strdup("");
	resto[fd] = read_to_resto(fd, resto[fd]);
	if (!resto[fd])
		return (NULL);
	linha = extract_line(resto[fd]);
	resto[fd] = clean_resto(resto[fd]);
	return (linha);
}
