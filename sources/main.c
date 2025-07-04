
#include <miniRT.h>



int	main(int argc, char **argv)
{
	t_data	*data;

	data = ft_init_data(argc, argv);
	if (data == NULL)
		return (errno);
	// ...
	mlx_loop(data->mlx->mlx_session);
	ft_cleanup(data);
	return (EXIT_SUCCESS);
}
