
#include <miniRT.h>

int	main(int argc, char **argv)
{
	t_data	*data;

	(void) argc;
	(void) argv;
	data = ft_calloc(1, sizeof(t_data));
	if (data == NULL)
		return (ft_malloc_error(NULL, NULL), errno);
	data->mlx = ft_init_mlx();
	if (data->mlx == NULL)
		return (free(data), errno);
	data->scene = NULL;
	// ...
	mlx_loop(data->mlx->mlx_session);
	ft_cleanup(data);
	return (EXIT_SUCCESS);
}
