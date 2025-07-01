#include <miniRT.h>

t_ambient ambient_light(char **cordinate)
{
	t_ambient ambient;
	char **color;

	color = split(cordinate[1], ',');

	ambient.ratio = ft_atof(cordinate[0]);
	ambient.color.red = atoi(color[0]);
	ambient.color.blue = atoi(color[1]);
	ambient.color.green = atoi(color[2]);

}

int Camera(char **cordinate)
{

}

int Light(char **cordinate)
{

}

int Sphere(char **cordinate)
{

}

int Plane(char **cordinate)
{

}

int Cylinder(char **cordinate)
{
	
}