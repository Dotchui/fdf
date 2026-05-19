#include "fdf.h"

int	close_prog(t_fdf *data)
{
	mlx_destroy_image(data->mlx.mlx, data->mlx.image);
	mlx_destroy_window(data->mlx.mlx, data->mlx.window);
	mlx_destroy_display(data->mlx.mlx);
	free(data->mlx.mlx);
	free(data->z_values);
	free(data->colors);
	exit(0);
}

void	bonus_inputs(int key, t_fdf *data)
{
	if (key == P)
		data->parallelism = -data->parallelism;
	if (key == R)
	{
		if (data->rotation == 360)
			data->rotation = -1;
		data->rotation++;
	}
	if (key == T)
		data->rotation = 0;
}

int	key_press(int key, t_fdf *data)
{
	int	old_zoom;

	old_zoom = data->zoom;
	if (key == ESCAPE)
		close_prog(data);
	if (key == W)
		data->w = 1;
	if (key == S)
		data->s = 1;
	if (key == A)
		data->a = 1;
	if (key == D)
		data->d = 1;
	if (key == UP)
		data->zoom++;
	if (key == DOWN)
	{
		if (data->zoom > 1)
			data->zoom--;
	}
	bonus_inputs(key, data);
	if (data->zoom != old_zoom || key == W || key == S || key == A 
		|| key == D || key == P || key == R || key == T)
		data->redraw = 1;
	return (0);
}

int	key_release(int key, t_fdf *data)
{
	if (key == W)
		data->w = 0;
	if (key == S)
		data->s = 0;
	if (key == A)
		data->a = 0;
	if (key == D)
		data->d = 0;
	return (0);
}

void	project_point(t_fdf *d, int gx, int gy, float *sx, float *sy)
{
    int   idx = gy * d->width + gx;
    int   z = d->z_values[idx];
    float x = (float)gx;
    float y = (float)gy;

    x *= d->zoom;
    y *= d->zoom;
    *sx = (x - y) * cos(0.6f);
    *sy = (x + y) * sin(0.6f) - z;
    *sx += d->move_x;
    *sy += d->move_y;
}

void	clamp_move_projected(t_fdf *d)
{
	float	x0, y0, x1, y1, x2, y2, x3, y3;
    float	min_x, max_x, min_y, max_y;
	int		pad = 50;

    project_point(d, 0, 0, &x0, &y0);
    project_point(d, d->width - 1, 0, &x1, &y1);
    project_point(d, 0, d->height - 1, &x2, &y2);
    project_point(d, d->width - 1, d->height - 1, &x3, &y3);
    min_x = fminf(fminf(x0, x1), fminf(x2, x3));
    max_x = fmaxf(fmaxf(x0, x1), fmaxf(x2, x3));
    min_y = fminf(fminf(y0, y1), fminf(y2, y3));
    max_y = fmaxf(fmaxf(y0, y1), fmaxf(y2, y3));
    if (max_x < pad)
        d->move_x += (pad - max_x);
    else if (min_x > d->mlx.width - pad)
        d->move_x -= (min_x - (d->mlx.width- pad));
    if (min_y < pad)
 		d->move_y += (pad - min_y);
	else if (max_y > d->mlx.height - pad)
    	d->move_y -= (max_y - (d->mlx.height - pad));
}

int	key_detect(t_fdf *data)
{
	if (data->w == 1)
		data->move_y -= 50;
	if (data->s == 1)
		data->move_y += 50;
	if (data->a == 1)
		data->move_x -= 20;
	if (data->d == 1)
		data->move_x += 20;
	if (data->w == 1 || data->s == 1 || data->a == 1 || data->d == 1 || data->redraw == 1)
		draw(data);
	return (0);
}