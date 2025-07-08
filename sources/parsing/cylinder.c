#include <miniRT.h>

static void fill_cordinate(t_data *data, t_cylinder *cylinder, char **matrix)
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
	cylinder->center.x = ft_atof(matrix[0]);
	cylinder->center.y = ft_atof(matrix[1]);
	cylinder->center.z = ft_atof(matrix[2]);
	free_matrix(matrix);
}

static void fill_val(t_data *data, char *value, char *va, t_cylinder *cylinder)
{
	if (ft_is_num_sign(value, TRUE) == FALSE || ft_is_double(value) == FALSE)
		data->errnmb = EINVAFF;
	if (data->errnmb == EINVAFF)
		return (free(cylinder));
	if (ft_atof(value) <= 0)
	{
		data->errnmb = EINVAFF;
		return (free(cylinder));
	}
	if (ft_is_num_sign(va, TRUE) == FALSE || ft_is_double(va) == FALSE)
		data->errnmb = EINVAFF;
	if (data->errnmb == EINVAFF)
		return (free(cylinder));
	if (ft_atof(va) <= 0)
	{
		data->errnmb = EINVAFF;
		return (free(cylinder));
	}
	cylinder->diameter = ft_atof(value);
	cylinder->height = ft_atof(va);
}

static int fill_color(t_data *data, t_cylinder *cylinder, char **matrix)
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
	cylinder->color.red = (int)atol(matrix[0]);
	if (atol(matrix[1]) < 0 || atol(matrix[1]) > 255)
		return (FALSE);
	cylinder->color.green = (int)atol(matrix[1]);
	if (atol(matrix[2]) < 0 || atol(matrix[2]) > 255)
		return (FALSE);
	cylinder->color.blue = (int)atol(matrix[2]);
	return (TRUE);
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

static void fill_normal(t_data *data, char **value, t_cylinder *cylinder)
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
	cylinder->axis.x = ft_atof(value[0]);
	cylinder->axis.y = ft_atof(value[1]);
	cylinder->axis.z = ft_atof(value[2]);
	free_matrix(value);
}

t_cylinder *Cylinder(char **coordinate, t_data *data)
{
	t_cylinder *cylinder;
	char **matrix;

	if(num_args(coordinate, 5) == FALSE)
		return (data->errnmb = EINVAFF, NULL);
	cylinder = malloc(sizeof(t_cylinder));
	if (cylinder == NULL)
		return (data->errnmb = errno, NULL);
	matrix = ft_split(coordinate[0], ',');
	if (matrix == NULL)
		return (data->errnmb = errno, free(cylinder), NULL);
	fill_cordinate(data, cylinder, matrix);
	fill_val(data, coordinate[2], coordinate[3], cylinder);
	if (data->errnmb != SUCCESS)
		return (free(cylinder), NULL);
	matrix = ft_split(coordinate[1], ',');
	if (matrix == NULL)
		return (data->errnmb = errno, free(cylinder), NULL);
	fill_normal(data, ft_split(coordinate[1], ','), cylinder);
	if (data->errnmb != SUCCESS)
		return (free(cylinder), NULL);
	matrix = ft_split(coordinate[4], ',');
	if (matrix == NULL)
		return (data->errnmb = errno, free(cylinder), NULL);
	if (fill_color(data, cylinder, matrix) == FALSE)
		return (free_matrix(matrix), free(cylinder), NULL);
	free_matrix(matrix);
	return (cylinder);
}
