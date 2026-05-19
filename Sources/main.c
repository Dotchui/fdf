#include "fdf.h"

int	main(int argc, char **argv)
{
	t_fdf	data;

	init_data(&data);
	parse_args(argc, argv);
	assign_map(&data, argv[1]);
	if (assign_z_values(&data) == 1)
		return (1);
	init_mlx(&data);
	draw(&data);
	mlx_hook(data.mlx.window, 2, 1L << 0, key_press, &data);
	mlx_hook(data.mlx.window, 3, 1L << 1, key_release, &data);
	mlx_hook(data.mlx.window, 17, 1L << 17, close_prog, &data);
	mlx_loop_hook(data.mlx.mlx, key_detect, &data);
	mlx_loop(data.mlx.mlx);
	free(data.z_values);
	free(data.colors);
	return (0);
}