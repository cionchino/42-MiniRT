
#include <miniRT.h>

/*
DESCRIPTION
Utility functions per operazioni sui colori
*/
t_color	color_multiply(t_color c1, t_color c2)
{
	t_color result;

	result.red = (t_chan) (((double_t) c1.red * c2.red) / 255.0);
	result.green = (t_chan) (((double_t) c1.green * c2.green) / 255.0);
	result.blue = (t_chan) (((double_t) c1.blue * c2.blue) / 255.0);
	result.transparency = c1.transparency;
	return (result);
}

t_color	color_add(t_color c1, t_color c2)
{
	t_color result;

	result.red = (t_chan) (fmin(255, c1.red + c2.red));
	result.green = (t_chan) (fmin(255, c1.green + c2.green));
	result.blue = (t_chan) (fmin(255, c1.blue + c2.blue));
	result.transparency = c1.transparency;
	return (result);
}

t_color	color_scale(t_color color, double_t scale)
{
	t_color result;

	result.red = (t_chan) (fmin(255, color.red * scale));
	result.green = (t_chan) (fmin(255, color.green * scale));
	result.blue = (t_chan) (fmin(255, color.blue * scale));
	result.transparency = color.transparency;
	return (result);
}

/*
PARAMETERS
obj:	Pointer to the object.
deh:	Boolean pointer that is needed by the function that changes the color
		of the objects.

DESCRIPTION
This function gets the color attruibute from an object.

RETURN VALUE
The color of the object. Black if there is any problem.
*/
t_color	get_color_from_object(t_object *obj, bool *deh)
{
	t_obj_type	type;

	type = obj->type;
	if (deh != NULL)
		*deh = TRUE;
	if(type == CYLINDER)
		return (obj->object->cylinder->color);
	else if(type == PLANE)
		return (obj->object->plane->color);
	else if(type == SPHERE)
		return (obj->object->sphere->color);
	return ((t_color) {0, 0, 0, 0});
}
