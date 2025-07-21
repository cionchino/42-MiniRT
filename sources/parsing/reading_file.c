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
	{
		data->scene->objects[pos].object->sphere = obj;
  		data->scene->objects[pos].def_color = \
			data->scene->objects[pos].object->sphere->color;
	}
	else if(type == CYLINDER)
	{
		data->scene->objects[pos].object->cylinder = obj;
	 	data->scene->objects[pos].def_color = \
			data->scene->objects[pos].object->cylinder->color;
	}
	else if(type == PLANE)
	{
		data->scene->objects[pos].object->plane = obj;
		data->scene->objects[pos].def_color = \
			data->scene->objects[pos].object->plane->color;
	}
	else
		return (FALSE);
	data->scene->objects[pos].type = type;
	return (TRUE);
}

int add_object(void *object, t_data *data, int typea)
{
	t_object *tmp;
	if(object == NULL)
		return (data->errnmb);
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
	if (tmp == NULL)
		return (data->errnmb);
	data->scene->objects = tmp;
	add_obj(object, data, typea, data->scene->num_objects);
	data->scene->num_objects ++;
	return (SUCCESS);
}

static void copy_va(t_ligth *new, t_ligth *old, int pos, int ze)
{
	int new_pos;
	if(ze == FALSE)
		new_pos = 0;
	else
		new_pos = pos;
	new[pos].color = old[new_pos].color;
	new[pos].def_color = old[new_pos].def_color;
	new[pos].point = old[new_pos].point;
	new[pos].ratio = old[new_pos].ratio;
}

t_ligth *add_light(t_ligth *light, t_data *data)
{
	t_ligth *tmp;
	unsigned int i;

	i = 0;
	if (light == NULL)
		return (NULL);
	if (data->scene->ligths == NULL)
		return (data->scene->num_lights++, light);
	printf("%d\n", data->scene->num_lights);
	tmp = malloc(sizeof(t_ligth) * ((data->scene->num_lights)  + 1));
	if (tmp == NULL)
		return (data->errnmb = errno, ft_malloc_error(NULL, NULL), NULL);
	data->scene->num_lights++;
	while(data->scene->num_lights - 1 > i)
	{
		copy_va(tmp, data->scene->ligths, i, TRUE);
		i++;
	}
	copy_va(tmp, light, i, FALSE);
	free(light);
	free(data->scene->ligths);
	return (tmp);
}

static int check_format(char *line, t_data *data)
{
	char **matrix;

	matrix = ft_split_alt(line, " \t\r\v\f");
	if(matrix == NULL)
		return (errno);
	if(ft_strncmp(matrix[0], "A", ft_strlen(matrix[0])) == 0)
	{
		data->scene->ambient = ambient_light(&matrix[1], data);
		if (data->scene->ambient == NULL)
			return (free_matrix(matrix), data->errnmb);
	}
	else if (ft_strncmp(matrix[0], "C", ft_strlen(matrix[0])) == 0)
	{
		data->scene->camera =  Camera(&matrix[1], data);
		if (data->scene->camera == NULL)
			return (free_matrix(matrix), data->errnmb);
	}
	else if (ft_strncmp(matrix[0], "L", ft_strlen(matrix[0])) == 0)
	{
		data->scene->ligths = add_light(Light(&matrix[1], data), data);
		if (data->scene->ligths == NULL)
			return (free_matrix(matrix), data->errnmb);
	}
	else if (ft_strncmp(matrix[0], "sp", ft_strlen(matrix[0])) == 0)
	{
		if (add_object(Sphere(&matrix[1], data), data, SPHERE) != SUCCESS)
			return (free_matrix(matrix), data->errnmb);
	}
	else if (ft_strncmp(matrix[0], "pl", ft_strlen(matrix[0])) == 0)
	{
		if (add_object(Plane(&matrix[1], data), data, PLANE) != SUCCESS)
			return (free_matrix(matrix), data->errnmb);
	}
	else if (ft_strncmp(matrix[0], "cy", ft_strlen(matrix[0])) == 0)
	{
		if (add_object(Cylinder(&matrix[1], data), data, CYLINDER) != SUCCESS)
			return (free_matrix(matrix), data->errnmb);
	}
	else
		data->errnmb = ENOTEXI;
	return (free_matrix(matrix), data->errnmb);
}

static int reading(char *nf, t_data *data, int *n_li)
{
	int 	fd;
	char 	*line;
	int i;

	i = 0;
	fd = open(nf, O_RDONLY);
	while(1)
	{
		line = get_next_line(fd);
		if (line == NULL)
			break;
		if (line[0] == '#')
		{
			free(line);
			continue ;
		}
		(*n_li)++;
		line = remove_newline(line);
		if(line == NULL)
			continue;
		while (ft_isspace(line[i]) && line[i] != '\0')
			i++;
		if(line[i] == '\0')
		{
			free(line);
			continue;
		}
		if (check_format(line, data) != SUCCESS)
		{
			while(line != NULL)
			{
				free(line);
				line = get_next_line(fd);	
			}
			return (close(fd), data->errnmb);
		}
		free(line);
	}
	return close(fd), (data->errnmb);
}

int check_file(char *file, t_data *data)
{
	int num_line;

	num_line = 0;
	data->scene->num_objects = 0;
	if(reading(file, data, &num_line) != SUCCESS)
	{
		
		ft_err_pri(PROG_NAME, file, data, num_line);
		return(data->errnmb);
	}
	return(SUCCESS);
}