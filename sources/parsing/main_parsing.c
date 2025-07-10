#include <miniRT.h>

int main(int argc, char **argv)
{
	t_data *data;
	t_chan	errnmb;

	data = malloc(sizeof(t_data));
	if (data == NULL)
		return (printf("LUIS METTI I CONTROLLI!!!\n"), 1);
	data->mlx = NULL;
	if(parse_scene(argc, argv, data) != SUCCESS)
	{
		//ft_err_pri(PROG_NAME, NULL , data);
		errnmb = data->errnmb;
		ft_cleanup(data);
		exit(errnmb);
	}
	//print_scene_summary(data->scene);
	//print_scene_debug(data);
	ft_cleanup(data);
	return (0);
}