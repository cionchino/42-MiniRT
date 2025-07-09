#include <miniRT.h>

int main(int argc, char **argv)
{
	t_data *data;

	data = malloc(sizeof(t_data));
	data->mlx = NULL;
	if(parse_scene(argc, argv, data) != SUCCESS)
	{
		//ft_err_pri(PROG_NAME, NULL , data);
		ft_cleanup(data);
	}
	//print_scene_summary(data->scene);
	//print_scene_debug(data);
	ft_cleanup(data);
	return (0);
}