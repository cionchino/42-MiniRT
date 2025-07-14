#include <miniRT.h>
 
t_object *create_object(t_data *data)
{
	t_object 		*object;
	unsigned int		 i;

	i = 0;
	object = malloc(sizeof(t_object) * (data->scene->num_objects + 1));
	if (object == NULL)
	{
		data->errnmb = errno;
		return (NULL);
	}
	while(data->scene->num_objects > i)
	{
		object[i] = data->scene->objects[i];
		i++;
	}
	free(data->scene->objects);
	return (object);
}

static int add_obj(void *obj, t_data *data, int type, unsigned int pos)
{	
	data->scene->objects[pos].object = malloc(sizeof(t_obj_union));
	if(type == SPHERE)
		data->scene->objects[pos].object->sphere = obj;
	else if(type == CYLINDER)
		data->scene->objects[pos].object->cylinder = obj;
	else if(type == PLANE)
		data->scene->objects[pos].object->plane = obj;
	else
		return (FALSE);
	data->scene->objects[pos].type = type;
	return (TRUE);
}

int add_object(void *object, t_data *data, int typea)
{
	t_object *tmp;
	if (data->scene->objects == NULL)
	{
		data->scene->objects = malloc(sizeof(t_object));
		if (data->scene->objects == NULL)
		{
			data->errnmb = errno;
			return (ft_malloc_error(NULL, NULL), data->errnmb);
		}
		data->scene->num_objects ++;
		add_obj(object, data, typea, 0);
		return (SUCCESS);
	}
	tmp = create_object(data);
	data->scene->objects = tmp;
	add_obj(object, data, typea, data->scene->num_objects);
	data->scene->num_objects ++;
	return (SUCCESS);
}

static int check_format(char *line, t_data *data)
{
	char **matrix;

	matrix = ft_split_alt(line, " \t\r\v\f");
	if(matrix == NULL)
		return (errno);
	if(ft_strncmp(matrix[0], "A", ft_strlen(matrix[0])) == 0)
		data->scene->ambient = ambient_light(&matrix[1], data);
	else if (ft_strncmp(matrix[0], "C", ft_strlen(matrix[0])) == 0)
		data->scene->camera =  Camera(&matrix[1], data);
	else if (ft_strncmp(matrix[0], "L", ft_strlen(matrix[0])) == 0)
		data->scene->ligths = Light(&matrix[1], data);
	else if (ft_strncmp(matrix[0], "sp", ft_strlen(matrix[0])) == 0)
		add_object(Sphere(&matrix[1], data), data, SPHERE);
	else if (ft_strncmp(matrix[0], "pl", ft_strlen(matrix[0])) == 0)
		add_object(Plane(&matrix[1], data), data, PLANE);
	else if (ft_strncmp(matrix[0], "cy", ft_strlen(matrix[0])) == 0)
		add_object(Cylinder(&matrix[1], data), data, CYLINDER);
	else
		data->errnmb = EINVAFF;
	return (free_matrix(matrix), data->errnmb);
}

static int reading(char *name_file, t_data *data)
{
	int fd;
	char *line;
	fd = open(name_file, O_RDONLY);
	while(1)
	{
		line = get_next_line(fd);
		if (line == NULL)
			break;
		line = remove_newline(line);
		if (line[0] == '\0')
		{
			free(line);
			continue ;
		}
		if (check_format(line, data) != SUCCESS)
		{
			while(line != NULL)
			{
				free(line);
				line = get_next_line(fd);	
			}
			close(fd);
			return (data->errnmb);
		}
		free(line);
	}
	close(fd);
	return (SUCCESS);
}

int check_file(char *file, t_data *data)
{
	data->scene->num_objects = 0;
	if(reading(file, data) != SUCCESS)
	{
		ft_print_error(PROG_NAME, file, data->errnmb);
		return(data->errnmb);
	}
	return(SUCCESS);
}