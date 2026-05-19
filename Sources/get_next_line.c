#include "fdf.h"

char	*read_file(int fd, char *buf)
{
	int	bytes;

	bytes = read(fd, buf, BUFFER_SIZE);
	if (bytes <= 0)
		return (NULL);
	buf[bytes] = '\0';
	return (buf);
}

void	assign_next_line(char *buf, char *next_line)
{
	int i;

	i = 1;
	while (next_line[i])
	{
		buf[i - 1] = next_line[i];
		i++;
	}
	buf[i - 1] = '\0';
}

int		assign_lines(char *buf, char **line)
{
	char	*new_line;

	new_line = ft_strchr(buf, '\n');
	if (new_line)
	{
		*new_line = '\0';
		*line = ft_strjoin(*line, buf);
		assign_next_line(buf, new_line);
		return (0);
	}
	else
	{
		*line = ft_strjoin(*line, buf);
		*buf = '\0';
		return (1);
	}
}

char	*get_next_line(int fd)
{
	static char	buf[BUFFER_SIZE + 1] = {0};
	char		*line;
	
	line = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (line);
	while (1)
	{
		if (!*buf)
		{
			if (read_file(fd, buf) == NULL)
				break ;
		}
		if (assign_lines(buf, &line) == 0)
			break;
	}
	return (line);
}