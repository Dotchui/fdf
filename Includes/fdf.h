#ifndef FDF_H
# define FDF_H
# include <stdlib.h>
# include <stdint.h>
# include <unistd.h>
# include <fcntl.h>
# include <string.h>
# include <math.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <errno.h>
# include <stdio.h>
# include "mlx.h"

# define W 119
# define A 97
# define S 115
# define D 100
# define ESCAPE 65307
# define SPACE 32
# define UP 65362
# define DOWN 65364
# define LEFT 65361
# define RIGHT 65363
# define P 112
# define R 114
# define T 116

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

typedef struct	s_mlx
{
	void		*mlx;
	void		*window;
	void		*image;
	char		*address;
	int			bpp;
	int			endian;
	int			line_b;
	int			width;
	int			height;
}	t_mlx;

typedef	struct	s_fdf
{
	char		**map;
	int			*z_values;
	uint32_t	*colors;
	t_mlx		mlx;
	int			height;
	int			width;
	int			len;
	float		x;
	float		y;
	int			move_x;
	int			move_y;
	int			zoom;
	int			rotation;
	int			parallelism;
	int			w;
	int			s;
	int			a;
	int			d;
	int			redraw;
}	t_fdf;

int		parse_args(int argc, char **argv);
int		assign_map(t_fdf *data, char *path);
void	init_data(t_fdf *data);
int		assign_z_values(t_fdf *data);
char	**ft_split(char *str, char c);
char	*ft_strjoin(char *str1, char *str2);
char	*ft_strdup(char *src);
char	*ft_strchr(char *str, char c);
int		ft_strcmp(char *str1, char *str2);
size_t	ft_strlen(char *str);
void	free_map(t_fdf *data);
char	*get_next_line(int fd);
void	init_mlx(t_fdf *data);
void	draw(t_fdf *data);
int		close_prog(t_fdf *data);
int		key_press(int key, t_fdf *data);
int		key_release(int key, t_fdf *data);
int		key_detect(t_fdf *data);

#endif