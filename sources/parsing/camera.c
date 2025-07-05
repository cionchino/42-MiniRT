#include <miniRT.h>

static void fill_coordinate(t_data *data, t_camera *camera, char **matrix)
{
	int i;

	i = 0;
	while(matrix[i] != NULL) 
	{
		if(ft_is_num_sign(matrix[i], TRUE) == FALSE || \
		ft_is_double(matrix[i]) == FALSE)
			data->errnmb = EINVAFF;
		i ++;
	}
	if(i != 3)
		data->errnmb = EINVAFF;
	if(data->errnmb == EINVAFF)
		ft_cleanup(data);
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

	if(skip == EINVAFF)
		return (FALSE);
	x = ft_atof(matrix[0]);
	y = ft_atof(matrix[1]);
	z = ft_atof(matrix[2]);
	
	magnitude = sqrt(x * x + y * y + z * z);
	
	if (magnitude >= 0.99 && magnitude <= 1.01)
		return (TRUE);
	return (FALSE);
}
static void fill_div(t_data *data, t_camera *camera, char **matrix)
{
	int i;

	i = 0;

	while(matrix[i] != NULL) 
	{
		if(ft_is_num_sign(matrix[i], TRUE) == FALSE || \
		ft_is_double(matrix[i]) == FALSE)
		{
			data->errnmb = EINVAFF;
			return (free_matrix(matrix));
		}
		i ++;
	}
	if (i != 3)
		data->errnmb = EINVAFF;
	if (check_value(matrix, data->errnmb) == FALSE)
		data->errnmb = EINVAFF;
	if (data->errnmb == EINVAFF)
		return(free_matrix(matrix));
	camera->dir.x = ft_atof(matrix[0]);
	camera->dir.y = ft_atof(matrix[1]);
	camera->dir.z = ft_atof(matrix[2]);
	free_matrix(matrix);
}
static void fill_fov(t_data *data, t_camera *camera, char **matrix)
{
	if (ft_is_num_sign(matrix[0], TRUE) == FALSE || \
		ft_is_double(matrix[0]) == FALSE)
		data->errnmb = EINVAFF;
	if (data->errnmb == EINVAFF)
		return (free_matrix(matrix));
	camera->fov = ft_atof(matrix[0]);
	if (camera->fov < 0 || camera->fov > 180)
		data->errnmb = EINVAFF;
	free_matrix(matrix);
}

t_camera *Camera(char **coordinate, t_data *data)
{
	t_camera *camera;
	char **matrix;

	if (num_args(coordinate, 3) == FALSE || data->scene->camera != NULL)
		return (data->errnmb = EINVAFF, NULL);
	camera = malloc(sizeof(t_camera));
	if(camera == NULL)
		return(data->errnmb = errno, NULL);
	matrix = split(coordinate[0], ',');
	if(matrix == NULL)
		return(data->errnmb = errno, free(camera), NULL);
	fill_coordinate(data, camera, matrix);
	matrix = split(coordinate[1], ',');
	if(matrix == NULL)
		return(data->errnmb = errno, free(camera), NULL);
	matrix = split(coordinate[2], ',');
	if(matrix == NULL)
		return(data->errnmb = errno, free(camera), NULL);
	fill_div(data, camera, matrix);
	fill_fov(data, camera, coordinate[3]);
	if (data->errnmb != SUCCESS)
		return(free(camera), NULL);
	return(camera);
}
