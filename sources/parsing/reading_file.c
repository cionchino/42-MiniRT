#include <miniRT.h>

add_object(t_object *object, t_data *data)
{

	if (data->scene->objects == NULL)
	{
		data->scene->objects = malloc(sizeof(t_object) * 2);
		if (data->scene->objects == NULL)
		{
			data->errnmb = errno;
			return (ft_print_error(PROG_NAME, "malloc"), data->errnmb);
		}
		return (SUCCESS);
	}
	tmp = data->scene->objects;
	while (tmp->next != NULL)
		tmp = tmp->next;
	tmp->next = object;
	return (SUCCESS);
}

static int check_format(char *line, t_data *data)
{
	char **matrix;
	int		error;

	matrix = ft_split(line, ' ');
	if(matrix == NULL)
		return (errno);
	if(ft_strncmp(matrix[0], "A", ft_strlen(matrix[0])) == 0)
		data->scene->ambient = ambient_light(&matrix[1], data);
	else if (ft_strncmp(matrix[0], "C", ft_strlen(matrix[0])) == 0)
		data->scene->camera =  Camera(&matrix[1], data);
	else if (ft_strncmp(matrix[0], "L", ft_strlen(matrix[0])) == 0)
		data->scene->ligths = Light(&matrix[1], data);
	else if (ft_strncmp(matrix[0], "sp", ft_strlen(matrix[0])) == 0)
		add_object Sphere(&matrix[1], data);
	else if (ft_strncmp(matrix[0], "pl", ft_strlen(matrix[0])) == 0)
		Plane(&matrix[1], data);
	else if (ft_strncmp(matrix[0], "cy", ft_strlen(matrix[0])) == 0)
		Cylinder(&matrix[1], data);
	else
		data->errnmb = EINVAFF;
	return (free(matrix), data->errnmb);
}

static int reading(char *name_file, t_data *data)
{
	int fd;
	char *line;

	fd = open(name_file, 777);
	while(1)
	{
		line = get_next_line(fd);
		if(line == NULL)
			break;
		if(check_format(line, data) != SUCCESS)

	}
	return ();
}



int check_file(char *file, t_data *data)
{
	//char *ins_file;

	//ins_file = reading(file);
	if((reading) != SUCCESS)
	{
		ft_print_error(PROG_NAME, file);
		return(errno);
	}
}