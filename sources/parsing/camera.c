#include <miniRT.h>

int Camera(char **cordinate, t_data *data)
{
	t_camera *camera;
	char **matrix;

	camera = malloc(sizeof(t_camera));
	if(camera == NULL)
	{
		return (NULL)
	}
	matrix = split(cordinate[0], ',');

	matrix = split(cordinate[1], ',');


}