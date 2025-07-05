#include <miniRT.h>

static void fill_cordinate(t_data *data, t_camera *camera, char **matrix)
{
	int i;

	i = 0;
	while (matrix[i] != NULL)
	{
		if (ft_is_num_sign(matrix[i], TRUE) == FALSE || ft_is_double(matrix[i]) == FALSE)
			data->errnmb = EINVAFF;
		i++;
	}
	if (i != 3)
		data->errnmb = EINVAFF;
	if (data->errnmb == EINVAFF)
	{
		return (free_matrix(matrix));
		return;
	}
	camera->point.x = ft_atof(matrix[0]);
	camera->point.y = ft_atof(matrix[1]);
	camera->point.z = ft_atof(matrix[2]);
	free_matrix(matrix);
}


static int check_value(char **matrix, int skip)
{
	double_t	x;
	double_t	y;
	double_t	z;
	double_t	magnitude;

	if(skip != SUCCESS)
		return (FALSE);
	x = ft_atof(matrix[0]);
	y = ft_atof(matrix[1]);
	z = ft_atof(matrix[2]);
	
	magnitude = sqrt(x * x + y * y + z * z);
	
	if (magnitude >= 0.99 && magnitude <= 1.01)
		return (TRUE);
	return (FALSE);
}

static void fill_normal(t_data *data, char **value, t_sphere *sphere)
{
	int i;

	i = 0;
	while (value[i] != NULL)
	{
		if (ft_is_num_sign(value[i], TRUE) == FALSE || ft_is_double(value[i]) == FALSE)
			data->errnmb = EINVAFF;
		i++;
	}
	if (i != 3)
		data->errnmb = EINVAFF;
	if (check_value(value, data->errnmb) == FALSE)
		data->errnmb = EINVAFF;
	if (data->errnmb == EINVAFF)
		return (free_matrix(value));
	sphere->center.x = ft_atof(value[0]);
	sphere->center.y = ft_atof(value[1]);
	sphere->center.z = ft_atof(value[2]);
	free_matrix(value);
}

static int fill_color(t_data *data, t_sphere *sphere, char **matrix)
{
	int i;

	i = 0;
	while (matrix[i] != NULL)
	{
		if (ft_is_num(matrix[i], FALSE) == FALSE)
			data->errnmb = EINVAFF;
		i++;
	}
	if (i != 3)
		data->errnmb = EINVAFF;
	if (data->errnmb == EINVAFF)
		return (FALSE);
	if (atol(matrix[0]) < 0 || atol(matrix[0]) > 255)
		return (FALSE);
	sphere->color.red = (int)atol(matrix[0]);
	if (atol(matrix[1]) < 0 || atol(matrix[1]) > 255)
		return (FALSE);
	sphere->color.green = (int)atol(matrix[1]);
	if (atol(matrix[2]) < 0 || atol(matrix[2]) > 255)
		return (FALSE);
	sphere->color.blue = (int)atol(matrix[2]);
	return (TRUE);
}


t_plane *Plane(char **coordinate, t_data *data)
{
	t_plane	*plane;
	char	**matrix;

	if (num_args(coordinate, 3) == FALSE)
		return (data->errnmb = EINVAFF, NULL);
	plane = malloc(sizeof(t_plane));
	if (plane == NULL)
		return (data->errnmb = errno, NULL);
	matrix = ft_split(coordinate[0], ',');
	if (matrix == NULL)
		return (free(plane), data->errnmb = errno, NULL);
	fill_cordinate(data, plane, matrix);
	if (data->errnmb != SUCCESS)
		return (free_matrix(matrix), free(plane), NULL);
	matrix = ft_split(coordinate[1], ',');
	if (matrix == NULL)
		return (free(plane), data->errnmb = errno, NULL);
	fill_normal(data, matrix, plane);
	free_matrix(matrix);
	if (data->errnmb != SUCCESS)
		return (free_matrix(matrix), free(plane), NULL);
	matrix = ft_split(coordinate[2], ',');
	if (matrix == NULL)
		return (free(plane), data->errnmb = errno, NULL);
	if (fill_color(data, &plane->color, matrix) == FALSE)
		return (free_matrix(matrix), free(plane), NULL);
	free_matrix(matrix);
	return (plane);
}
