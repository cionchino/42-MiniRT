#include "miniRT.h"

static void copy_light(t_scene original, t_scene *copy)
{
	copy->ligths = malloc(sizeof(t_ligth));
	if (copy->ligths == NULL)
		return;
	copy->ligths->color = original.ligths->color;
	copy->ligths->def_color = original.ligths->def_color;
	copy->ligths->point = original.ligths->point;
	copy->ligths->ratio = original.ligths->ratio;
	copy->num_lights = original.num_lights;
}
static void copy_ambient_light(t_scene original, t_scene *copy)
{
	copy->ambient = malloc(sizeof(t_ambient));
	if (copy->ambient == NULL)
		return;
	copy->ambient->color = original.ambient->color;
	copy->ambient->ratio = original.ambient->ratio;
	copy->ambient->def_color = original.ambient->def_color;
}

static void copy_camera(t_scene original, t_scene *copy)
{
	copy->camera = malloc(sizeof(t_camera));
	if (copy->ambient == NULL)
		return;
	copy->camera->dir = original.camera->dir;
	copy->camera->fov = original.camera->fov;
	copy->camera->point = original.camera->point;
}

static void set_all_nill(t_scene *copy)
{
	copy->ambient = NULL;
	copy->camera = NULL;
	copy->ligths = NULL;
	copy->num_lights = 0;
	copy->num_objects = 0;
	copy->objects = NULL;
}

t_scene *ft_copy_scene(t_scene *scene)
{
	t_scene *copy;

	if (!scene)
		return (NULL);
	copy = malloc(sizeof(t_scene));
	if (!copy)
		return (NULL);
	set_all_nill(copy);
	copy->num_lights = scene->num_lights;
	errno = 0;
	copy_light(*scene, copy);
	if(errno != 0)
		return (NULL);
	copy_ambient_light(*scene, copy);
	if(errno != 0)
		return (NULL);
	copy_camera(*scene, copy);
	if(errno != 0)
		return (NULL);
	copy_obj(*scene, copy);
	if(errno != 0)
		return (NULL);
	return (copy);
}


