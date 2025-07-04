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

void free_objects(t_object **object)
{
	int i;

	if (*object == NULL)
		return;
	i = 0;
	while(object[i] != NULL)
	{
		free(object[i]);
		object[i] = NULL;
		
		i++;
	}
	free(*object);
	*object = NULL;
}
