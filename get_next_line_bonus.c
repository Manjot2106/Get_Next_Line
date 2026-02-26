/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msingh <msingh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 12:06:00 by msingh            #+#    #+#             */
/*   Updated: 2025/11/13 16:32:01 by msingh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_join(char *s1, char *s2)
{
	int		i;
	int		j;
	char	*str;

	i = 0;
	j = 0;
	if (!s1 || !s2)
		return (NULL);
	str = malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!str)
		return (NULL);
	while (s1[i])
	{
		str[i] = s1[i];
		i++;
	}
	while (s2[j])
		str[i++] = s2[j++];
	str[i] = '\0';
	free(s1);
	return (str);
}

static char	*ft_str(char *s)
{
	int		i;
	char	*str;

	i = 0;
	while (s[i] && s[i] != '\n')
		i++;
	if (s[i] == '\n')
		i++;
	str = malloc(sizeof(char) * (i + 1));
	if (!str)
		return (NULL);
	i = 0;
	while (s[i] && s[i] != '\n')
	{
		str[i] = s[i];
		i++;
	}
	if (s[i] == '\n')
		str[i++] = '\n';
	str[i] = '\0';
	return (str);
}

static char	*ft_search(char *buffer, int fd)
{
	char	*sta;
	char	*tmp;
	char	*line;
	ssize_t	rd;

	rd = 1;
	if (buffer)
		sta = ft_strdup(buffer);
	else
		sta = ft_strdup("");
	if (!sta)
		return (NULL);
	while (!ft_strchr(sta, '\n') && rd > 0)
	{
		rd = read(fd, buffer, BUFFER_SIZE);
		if (rd == -1)
			break ;
		buffer[rd] = '\0';
		tmp = ft_join(sta, buffer);
		sta = tmp;
	}
	line = ft_str(sta);
	if (!line || ft_strlen(line) < 1)
		return (free(line), free(sta), NULL);
	return (free(sta), line);
}

char	*get_next_line(int fd)
{
	char		*str;
	static char	buffer[FD][BUFFER_SIZE + 1];
	int			i;
	int			j;

	if (fd < 0 || fd >= 512 || BUFFER_SIZE <= 0)
		return (NULL);
	i = 0;
	j = 0;
	if (ft_strchr(buffer[fd], '\n'))
	{
		while (buffer[fd][i] != '\n')
			i++;
		while (buffer[fd][i + 1])
		{
			buffer[fd][j] = buffer[fd][i + 1];
			i++;
			j++;
		}
		buffer[fd][j] = '\0';
	}
	str = ft_search(buffer[fd], fd);
	return (str);
}

// int	main(void)
// {
// 	int		fd;
// 	char	*line;

// 	fd = open("test.txt", O_RDONLY);
// 	line = get_next_line(fd);
// 	printf("%s", line);
// 	free(line);
// 	close(fd);
// }
