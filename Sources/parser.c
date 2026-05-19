#include "fdf.h"

int		hex_val(char c)
{
	if (c >= '0' && c <= '9')
		return (c - '0');
	if (c >= 'a' && c <= 'f')
		return (10 + (c - 'a'));
	if (c >= 'A' && c <= 'F')
		return (10 + (c- 'A'));
	return (-1);
}

void	assign_color(t_fdf *data, int j, int *k, int z)
{
	uint32_t	color;
	int			v;
	int			i;

	color = 0;
	i = 0;
	(*k)++;
	if (data->map[j][*k] == '0' && (data->map[j][*k + 1] == 'x'
            || data->map[j][*k + 1] == 'X'))
        *k = *k + 2;
	while (data->map[j][*k] && data->map[j][*k] != ' '
		&& data->map[j][*k] != '\t'
		&& data->map[j][*k] != '\n'
		&& data->map[j][*k] != '\r'
		&& (v = hex_val(data->map[j][*k])) != -1)
	{
		color = (color << 4) | (uint32_t)v;
		(*k)++;
		i++;
	}
	if (i == 6)
		data->colors[z] = color;
	else
		data->colors[z] = 0xFFFFFF;
}

void	assign_value(t_fdf *data, int z, int j, int *k)
{
	int	sign;
	int	res;

	sign = 1;
	if (data->map[j][*k] == '-')
	{
		sign = -sign;
		(*k)++;
	}
	res = 0;
	while (data->map[j][*k] >= '0' && data->map[j][*k] <= '9')
	{
		res = res * 10 + (data->map[j][*k] - '0');
		(*k)++;
	}
	data->z_values[z] = (res * sign);
	if (data->map[j][*k] && data->map[j][*k] != ',')
		data->colors[z] = 0xFFFFFF;
}

int	assign_z_values(t_fdf *data)
{
	int	z;
	int	j;
	int	k;
	int	col;

	data->z_values = malloc(sizeof(int) * data->len);
	if (!data->z_values)
	{
		free_map(data);
		return (1);
	}
	data->colors = malloc(sizeof(uint32_t) * data->len);
	if (!data->colors)
	{
		free_map(data);
		free(data->z_values);
		return (1);
	}
	printf("%d\n\n", data->len);
	z = 0;
	j = 0;
	while (data->map[j])
	{
		k = 0;
		col = 0;
		while (data->map[j][k])
		{
			if (data->map[j][k] == ' ' || data->map[j][k] == '\t'
				|| data->map[j][k] == '\r' || data->map[j][k] == '\n')
			{
				k++;
				continue ;
			}
			if (data->map[j][k] == ',')
			{
				if (z > 0)
					assign_color(data, j, &k, z - 1);
				else
					k++;
				continue ;
			}
			if ((data->map[j][k] >= '0' && data->map[j][k] <= '9') &&
				(k == 0 || data->map[j][k - 1] == ' ' || data->map[j][k - 1] == '\t' ||
				data->map[j][k - 1] == '\n' || data->map[j][k - 1] == '\r'))
			{
				assign_value(data, z, j, &k);
				z++;
				col++;
				continue;
			}
			k++;
		}
		while (col < data->width)
		{
			// printf("coucou\n");
			data->z_values[z] = 0;
			data->colors[z] = 0xFFFFFF;
			z++;
			col++;
		}
		j++;
	}
	printf("Z = %d\n", z);
	free_map(data);
	return (0);
}

int	check_line(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if ((line[i] < '0' || line[i] > '9') && line[i] != ' ' &&
		line[i] != ',' && line[i] != 'x' && line[i] != 'X' && line[i] != '-'
		&& (line[i] < 'a' || line[i] > 'f') && line[i] != '\r'
		&& (line[i] < 'A' || line[i] > 'F') && line[i] != '\t')
			return (1);
		i++;
	}
	return (0);
}

int	line_len(char *line)
{
	int		count;
	int		i;
	int		coma;

	i = 0;
	count = 0;
	while (line[i])
	{
		coma = 0;
		while (line[i] == ' ' || line[i] == '\t' || line[i] == '\n' || line[i] == '\r')
			i++;
		if (!line[i])
			break ;
		count++;
		while (line[i] && line[i] != ' ' && line[i] != '\t'
			&& line[i] != '\n' && line[i] != '\r')
		{
			if (line[i] == ',')
				coma++;
			if (coma > 1)
				return (0);
			i++;
		}
	}
	return (count);
}

int	parse_height_and_width(t_fdf *data, int fd)
{
	char	*line;
	int		i;
	int		w;

	i = 0;
	line = get_next_line(fd);
	if (!line)
	{
		close(fd);
		exit (1);
	}
	while (line)
	{
		w = line_len(line);
		if (w > data->width)
			data->width = w;
		if (check_line(line) == 1)
		{
			close(fd);
			free(line);
			exit (1);
		}
		free(line);
		line = get_next_line(fd);
		i++;
	}
	data->height = i;
	return (0);
}

int	assign_map(t_fdf *data, char *path)
{
	char	*line;
	int		fd;
	int		i;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		exit (1);
	parse_height_and_width(data, fd);
	close(fd);
	fd = open(path, O_RDONLY);
	data->map = malloc(sizeof(char *) * (data->height + 1));
	line = get_next_line(fd);
	i = 0;
	while (line)
	{
		data->map[i] = ft_strdup(line);
		free(line);
		line = get_next_line(fd);
		i++;
	}
	data->map[i] = NULL;
	data->len = data->width * data->height;
	close(fd);
	return (0);
}

int	parse_args(int argc, char **argv)
{
	size_t	len;

	if (argc != 2)
		exit (1);
	len = ft_strlen(argv[1]);
	if (len < 4)
		exit (1);
	if (ft_strcmp(argv[1] + (len - 4), ".fdf") != 0)
		exit (1);
	return (0);
}