/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pgiacome <pgiacome@student.42porto.co      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 19:23:21 by pgiacome          #+#    #+#             */
/*   Updated: 2025/11/03 19:23:23 by pgiacome         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include "get_next_line.h"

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
	static char	*resto;
	char		*linha;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!resto)
		resto = ft_strdup("");
	resto = read_to_resto(fd, resto);
	if (!resto)
		return (NULL);
	linha = extract_line(resto);
	resto = clean_resto(resto);
	return (linha);
}
