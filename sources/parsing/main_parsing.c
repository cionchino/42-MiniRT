#include <miniRT.h>

int main(int argc, char **argv)
{
	t_data *data;

	data = malloc(sizeof(data));
	if(parse_scene(argc, argv, data) != SUCCESS)
	{
		//ft_err_pri(PROG_NAME, NULL , data);
		ft_cleanup(data);
	}
	//print_scene_summary(data->scene);
	print_scene_debug(data);
	return (0);
}