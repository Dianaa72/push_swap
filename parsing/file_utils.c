/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:57:09 by marvin            #+#    #+#             */
/*   Updated: 2026/12/08 14:57:09 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"
#include <fcntl.h>

static void	normalize_whitespace(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\n' || str[i] == '\t' || str[i] == '\r')
			str[i] = ' ';
		i++;
	}
}

static char	*append_buffer(char *content, char *buf)
{
	char	*joined;

	joined = ft_strjoin(content, buf);
	free(content);
	return (joined);
}

static char	*read_fd_to_str(int fd)
{
	char	buf[1025];
	char	*content;
	ssize_t	bytes;

	content = ft_strdup("");
	if (!content)
		return (NULL);
	bytes = read(fd, buf, 1024);
	while (bytes > 0)
	{
		buf[bytes] = '\0';
		content = append_buffer(content, buf);
		if (!content)
			return (NULL);
		bytes = read(fd, buf, 1024);
	}
	if (bytes < 0)
		return (free(content), NULL);
	return (content);
}

int	file_to_node(t_stack *a, char *filepath)
{
	int		fd;
	char	*content;
	int		ok;

	fd = open(filepath, O_RDONLY);
	if (fd < 0)
		return (0);
	content = read_fd_to_str(fd);
	close(fd);
	if (!content)
		return (0);
	normalize_whitespace(content);
	ok = 0;
	if (is_valid_number_str(content))
		ok = string_to_node(a, content);
	free(content);
	return (ok);
}
