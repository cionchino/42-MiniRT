
#include <miniRT.h>

static int	check_file_valid(char *file, t_data *data)
{
	char	*str;
	int		fd;
	char	str2[3];

	fd = open(file, O_RDONLY);
	if (fd < 0 || !file)
		return (data->errnmb = EINVALF, ft_err_pri(PROG_NAME, file, data));
	if (read(fd, str2, 1) <= 0)
	{
		data->errnmb = EINVAFF;
		return (close(fd), ft_err_pri(PROG_NAME, file, data));
	}
	close(fd);
	str = ft_strrchr(file, '.');
	if (!str)
		return (data->errnmb = EINVALF, ft_err_pri(PROG_NAME, file, data));
	if (str[0] == '.' && str[1] == 'r' && str[2] == 't' && str[3] == '\0')
		return (SUCCESS);	
	return (data->errnmb = EINVALF, ft_err_pri(PROG_NAME, file, data));
}

int	check_num_args(int argc, t_data *data)
{
	if (argc != 2)
		data->errnmb = E2SMALL;

	else
		data->errnmb = SUCCESS;
	if (data->errnmb != SUCCESS)
		ft_print_error(PROG_NAME, NULL, data->errnmb);
	return (data->errnmb);
}

int	parse_scene(int argc, char **argv, t_data *data)
{
	data->scene = malloc(sizeof(t_scene));
	if (data->scene == NULL)
	{
		data->errnmb = errno;
		return (ft_err_pri(PROG_NAME, "malloc", data));
	}
	data->scene->ambient = NULL;
	data->scene->ligths = NULL;
	data->scene->camera = NULL;
	data->scene->objects = NULL;
	data->scene->num_objects = 0;
	if (check_num_args(argc, data) != SUCCESS)
		return (data->errnmb);
	if(check_file_valid(argv[1], data) != SUCCESS)
		return (data->errnmb);
	if(check_file(argv[1], data) != SUCCESS)
		return (data->errnmb);
	if(data->scene->ambient == NULL || data->scene->ligths == NULL \
		|| data->scene->camera == NULL)
		{
			data->errnmb = EINVAFF;
			return(data->errnmb);
		}
	return(SUCCESS);
}
