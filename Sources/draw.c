#include "fdf.h"

void	my_mlx_pixel_put(t_fdf *data, int x, int y, int color)
{
	char	*dest;

	dest = data->mlx.address + (y * data->mlx.line_b + x * (data->mlx.bpp / 8));
	*(unsigned int *)dest = color;
}

void	max_steps(float *x_step, float *y_step)
{
	float	abs_x;
	float	abs_y;
	float	max;

	if (*x_step < 0)
		abs_x = -*x_step;
	else
		abs_x = *x_step;
	if (*y_step < 0)
		abs_y = -*y_step;
	else
		abs_y = *y_step;
	if (abs_x >= abs_y)
		max = abs_x;
	else
		max = abs_y;
	if (max == 0)
		max = 0.000001;
	*x_step /= max;
	*y_step /= max;
}

void	coor_move(float *x_next, float *y_next, t_fdf *data)
{
	data->x += data->move_x;
	*x_next += data->move_x;
	data->y += data->move_y;
	*y_next += data->move_y;
}

void	rotation(float *x, float *y, t_fdf *data)
{
	float   angle;
    float   cx;
    float   cy;
    float   tx;
    float   ty;

    if (data->rotation == 0)
        return;
    angle = (float)data->rotation * (M_PI / 180.0f);
    cx = (data->width - 1) / 2.0f;
    cy = (data->height - 1) / 2.0f;
    tx = *x - cx;
    ty = *y - cy;
    *x = tx * cosf(angle) - ty * sinf(angle) + cx;
    *y = tx * sinf(angle) + ty * cosf(angle) + cy;
}

void	parallelism(float *x, float *y, t_fdf *data)
{
	int     z;
    float   angle;
    float   scale;

    if (data->parallelism == -1)
        return;
    z = data->z_values[(int)((int)*y * data->width + (int)*x)];
    angle = 0.8f;
    scale = 0.5f;

    *x += cosf(angle) * z * scale;
    *y += sinf(angle) * z * scale;
}

void	isometry(float *x, float *y, t_fdf *data)
{
	float	t;
	int		z;

	z = data->z_values[(int)((int)*y * data->width + (int)*x)];
	t = *x;
	parallelism(x, y, data);
	rotation(x, y, data);
	if (data->zoom > 1)
	{
		*x *= data->zoom;
		*y *= data->zoom;
	}
	*x = (*x - *y) * cos(0.6);
	*y = (t + *y) * sin(0.6) - z;
}

void	draw_line(float x_next, float y_next, t_fdf *data)
{
	float	x_step;
	float	y_step;
	int		color;

	x_step = 0;
	y_step = 0;
	color = data->colors[(int)(data->y * data->width + data->x)];
	isometry(&data->x, &data->y, data);
	isometry(&x_next, &y_next, data);
	coor_move(&x_next, &y_next, data);
	x_step = x_next - data->x;
	y_step = y_next - data->y;
	max_steps(&x_step, &y_step);
	while ((int)(data->x - x_next) || (int)(data->y - y_next))
	{
		if (data->x < 0 || data->x > data->mlx.width || data->y < 0 || data->y > data->mlx.height)
			break ;
		my_mlx_pixel_put(data, data->x, data->y, color);
		data->x += x_step;
		data->y += y_step;
	}
}

void	reset_image(t_fdf *data)
{
	mlx_destroy_image(data->mlx.mlx, data->mlx.image);
	data->mlx.image = mlx_new_image(data->mlx.mlx, data->mlx.width, data->mlx.height);
	data->mlx.address = mlx_get_data_addr(data->mlx.image, &data->mlx.bpp, &data->mlx.line_b, &data->mlx.endian);
	data->redraw = 0;
	data->w = 0;
	data->s = 0;
	data->a = 0;
	data->d = 0;
}

void	draw(t_fdf *data)
{
	int	x;
	int	y;
	int	x_next;
	int	y_next;

	y = 0;
	if (data->redraw == 1)
		reset_image(data);
	while (y < data->height)
	{
		x = 0;
		while (x < data->width)
		{
			x_next = x + 1;
			y_next = y;
			data->x = x;
			data->y = y;
			if (x < data->width - 1)
				draw_line(x_next, y_next, data);
			x_next = x;
			y_next = y + 1;
			data->x = x;
			data->y = y;
			if (y < data->height - 1)
				draw_line(x_next, y_next, data);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(data->mlx.mlx, data->mlx.window, data->mlx.image, 0, 0);
}