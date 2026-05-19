#include "fdf.h"

void	error_mlx(t_mlx *mlx, t_fdf *data)
{
	if (mlx->image)
		mlx_destroy_image(mlx->mlx, mlx->image);
	if (mlx->window)
		mlx_destroy_window(mlx->mlx, mlx->window);
	if (mlx->mlx)
	{
		mlx_destroy_display(mlx->mlx);
		free(mlx->mlx);
	}
	free(data->z_values);
	free(data->colors);
	printf("Error: MLX encountered an error during initialization\n");
	exit(1);
}

void	init_mlx(t_fdf *data)
{
	t_mlx	*mlx = &data->mlx;

	mlx->mlx = mlx_init();
	if (!mlx->mlx)
		error_mlx(mlx, data);
	mlx->window = mlx_new_window(mlx->mlx, mlx->width, mlx->height, "FdF");
	if (!mlx->window)
		error_mlx(mlx, data);
	mlx->image = mlx_new_image(mlx->mlx, mlx->width, mlx->height);
	if (!mlx->image)
		error_mlx(mlx, data);
	mlx->address = mlx_get_data_addr(mlx->image, &mlx->bpp,
		&mlx->line_b, &mlx->endian);
	if (!mlx->address)
		error_mlx(mlx, data);
}

void	init_data(t_fdf *data)
{
	data->mlx.mlx = NULL;
	data->mlx.window = NULL;
	data->mlx.image = NULL;
	data->mlx.address = NULL;
	data->mlx.width = 1200;
	data->mlx.height = 600;
	data->width = 0;
	data->height = 0;
	data->move_x = data->mlx.width / 2;
	data->move_y = data->mlx.height / 2;
	data->len = 0;
	data->zoom = 2;
	data->rotation = 0;
	data->parallelism = 0;
	data->w = 0;
	data->s = 0;
	data->a = 0;
	data->d = 0;
	data->redraw = 0;
	data->parallelism = -1;
	data->rotation = 0;
}