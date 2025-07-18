#include "miniRT.h"


static void* copy_cylinder(t_scene *ori, t_scene *copy, int pos)
{
	copy->objects[pos].object = malloc(sizeof(t_obj_union));
	if (copy->objects[pos].object == NULL)
		return (NULL);
	copy->objects[pos].object->cylinder = malloc(sizeof(t_cylinder));
	if (copy->objects[pos].object->cylinder == NULL)
		return (NULL);
	copy->objects[pos].object->cylinder->center = \
	ori->objects[pos].object->cylinder->center;
	copy->objects[pos].object->cylinder->axis = \
	ori->objects[pos].object->cylinder->axis;
	copy->objects[pos].object->cylinder->diameter = \
	ori->objects[pos].object->cylinder->diameter;
	copy->objects[pos].object->cylinder->height = \
	ori->objects[pos].object->cylinder->height;
	copy->objects[pos].object->cylinder->color = \
	ori->objects[pos].object->cylinder->color;
	copy->objects[pos].def_color = ori->objects[pos].def_color;
	copy->objects[pos].type = ori->objects[pos].type;
	return("ok");
}

static void* copy_sphere(t_scene *ori, t_scene *copy, int pos)
{
	copy->objects[pos].object = malloc(sizeof(t_obj_union));
	if (copy->objects[pos].object == NULL)
		return (NULL);
	copy->objects[pos].object->sphere = malloc(sizeof(t_sphere));
	if (copy->objects[pos].object->sphere == NULL)
		return (NULL);
	copy->objects[pos].object->sphere->center = \
	ori->objects[pos].object->sphere->center;
	copy->objects[pos].object->sphere->diameter = \
	ori->objects[pos].object->sphere->diameter;
	copy->objects[pos].object->sphere->color = \
	ori->objects[pos].object->sphere->color;
	copy->objects[pos].def_color = ori->objects[pos].def_color;
	copy->objects[pos].type = ori->objects[pos].type;
	return("ok");
}

static void* copy_plane(t_scene *ori, t_scene *copy, int pos)
{
	copy->objects[pos].object = malloc(sizeof(t_obj_union));
	if (copy->objects[pos].object == NULL)
		return (NULL);
	copy->objects[pos].object->plane = malloc(sizeof(t_plane));
	if (copy->objects[pos].object->plane == NULL)
		return (NULL);
	copy->objects[pos].object->plane->point = \
	ori->objects[pos].object->plane->point;
	copy->objects[pos].object->plane->normal = \
	ori->objects[pos].object->plane->normal;
	copy->objects[pos].object->plane->color = \
	ori->objects[pos].object->plane->color;
	copy->objects[pos].def_color = ori->objects[pos].def_color;
	copy->objects[pos].type = ori->objects[pos].type;
	return("ok");
}

static int add_obj(t_scene *ori, t_scene *copy, int pos)
{	
	if(ori->objects[pos].type == SPHERE)
	{
		copy_sphere(ori, copy, pos);
		if (copy->objects[pos].object == NULL)
			return (4);
	}	
	else if(ori->objects[pos].type == CYLINDER)
	{
		copy_cylinder(ori, copy, pos);
		if (copy->objects[pos].object == NULL)
			return (4);
	}
	else if(ori->objects[pos].type == PLANE)
	{
		copy_plane(ori, copy, pos);
		if (copy->objects[pos].object == NULL)
			return (4);
	}
	return (TRUE);
}

void copy_obj(t_scene original, t_scene *copy)
{
	unsigned int i;

	i = 0;
	copy->objects= malloc(sizeof(t_object)* original.num_objects);
	if(copy->objects == NULL)
		return;
	while(i < original.num_objects)
	{
		if( add_obj(&original, copy, i) == 4)
			return;
		copy->objects[i].def_color = original.objects[i].def_color;
		copy->objects[i].type = original.objects[i].type;
		i++;
	}
	copy->num_objects = i;
}