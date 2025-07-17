#include <miniRT.h>

typedef enum e_palette
{
	DEFAULT,
	RED,
	BLUE,
	GREEN,
	YELLOW,
	PURPLE,
	ORANGE,
	PINK,
	TEAL,
	STOP,
}				t_palette;

static t_color	get_color_from_object(t_object *obj, bool *deh);
static t_color	return_palette(t_object *obj);




static void cyl(int keysim, t_object *cyl)
{
	if(keysim == XK_1)
			cyl->object->cylinder->diameter++;
	else if(keysim == XK_2)
	{
		if(cyl->object->cylinder->diameter > 1)
			cyl->object->cylinder->diameter--;
	}
	else if(keysim == XK_3)
			cyl->object->cylinder->height++;
	else if(keysim == XK_4)
	{
		if(cyl->object->cylinder->height > 1)
			cyl->object->cylinder->height--;
	}
	else if(keysim == 99)
		cyl->object->cylinder->color =return_palette(cyl);
}

static void pla(int keysim, t_object *pla)
{

	if(keysim == 99)
		pla->object->plane->color =return_palette(pla);
}

static void sph(int keysim, t_object *sph)
{
	if(keysim == XK_1)
			sph->object->sphere->diameter++;
	else if(keysim == XK_2)
	{
		if(sph->object->sphere->diameter > 1)
			sph->object->sphere->diameter--;
	}
	else if(keysim == 99)
		sph->object->sphere->color = return_palette(sph);
}

void change_obj(t_data *data, int keysym)
{
	if(data->sel_obj == NULL)
	{
		printf("object not selected\n");
		return;
	}
	if(data->sel_obj->type == CYLINDER)
		cyl(keysym, data->sel_obj);
	else if(data->sel_obj->type == PLANE)
		pla(keysym, data->sel_obj);
	else if(data->sel_obj->type == SPHERE)
		sph(keysym, data->sel_obj);
	ft_render(data);
	
}

static t_color	return_palette(t_object *obj)
{
	static bool			is_default_full;
	static t_color		default_color;
	static t_palette	num;

	if (is_default_full == FALSE)
		default_color = get_color_from_object(obj, &is_default_full);
	if ((++num) == STOP)
		num = 0;
	else if (num == RED)
		return ((t_color) {0, 255, 50, 50});
	else if (num == BLUE)
		return ((t_color) {0, 30, 144, 255});
	else if (num == GREEN)
		return ((t_color) {0, 34, 139, 34});
	else if (num == YELLOW)
		return ((t_color) {0, 255, 215, 0});
	else if (num == PURPLE)
		return ((t_color) {0, 138, 43, 226});
	else if (num == ORANGE)
		return ((t_color) {0, 255, 140, 0});
	else if (num == PINK)
		return ((t_color) {0, 255, 182, 193});
	else if (num == TEAL)
		return ((t_color) {0, 0, 128, 128});
	return default_color;
}

static t_color	get_color_from_object(t_object *obj, bool *deh)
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
