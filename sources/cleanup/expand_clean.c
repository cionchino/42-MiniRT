#include <miniRT.h>

void free_camera(t_camera **camera)
{
	if (*camera == NULL)
		return ;
	free(*camera);
	*camera = NULL;
}

void free_ambient(t_ambient **ambient)
{
	if (*ambient == NULL)
		return ;
	free(*ambient);
	*ambient = NULL;
}

void free_ligths(t_ligth **ligths)
{

	if (*ligths == NULL)
		return ;
	free(*ligths);
	*ligths = NULL;
}

void free_objects(t_object *object, unsigned int num)
{
	unsigned int i;

	if (object == NULL)
		return;
	i = 0;
	while(i < num)
	{
		if(object[i].type == SPHERE)
			free(object[i].object->sphere);
		if(object[i].type == CYLINDER)
			free(object[i].object->cylinder);
		if(object[i].type == PLANE)
			free(object[i].object->plane);
		free(object[i].object);
		i++;
	}
	free(object);
}
