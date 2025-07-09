
#include <miniRT.h>

#define N_OBJ	5

void		ft_clean_objects_until_now(t_object *objs, t_uint fail_i, bool w_sph);
t_object	*ft_init_objects(void);

t_scene		*ft_init_scene(void)
{
	t_scene		*scene;

	scene = (t_scene *) ft_calloc(1, sizeof(t_scene));
	if (scene == NULL)
		return (ft_malloc_error(NULL, NULL), NULL);
	scene->camera = (t_camera *) ft_calloc(1, sizeof(t_camera));
	if (scene->camera == NULL)
		return (free(scene), ft_malloc_error(NULL, NULL), NULL);
	scene->camera->point = (t_point3) {0, 0, 0};
	scene->camera->dir = (t_vector3) {0, 0, 1};
	scene->camera->fov = 90;
	scene->ambient = NULL;
	scene->num_lights = 0;
	scene->ligths = NULL;
	scene->num_objects = N_OBJ;
	scene->objects = ft_init_objects();
	if (scene->objects == NULL)
		return (free(scene->camera), free(scene), NULL);
	return (scene);
}

t_object	*ft_init_objects(void)
{
	t_object	*objects;
	t_uint		i;

	objects = (t_object *) ft_calloc(N_OBJ, sizeof(t_object));
	if (objects == NULL)
		return (ft_malloc_error(NULL, NULL), NULL);
	i = 0;
	while (i < N_OBJ - 2)
	{
		objects[i].type = SPHERE;
		objects[i].object = (t_obj_union *) ft_calloc(1, sizeof(t_obj_union));
		if (objects[i].object == NULL)
			return (ft_malloc_error(NULL, NULL), \
				ft_clean_objects_until_now(objects, i, FALSE), NULL);
		objects[i].object->sphere = (t_sphere *) ft_calloc(1, sizeof(t_sphere));
		if (objects[i].object->sphere == NULL)
			return (ft_malloc_error(NULL, NULL), \
				ft_clean_objects_until_now(objects, i, TRUE), NULL);
		i++;
	}
	objects[0].object->sphere->center = (t_point3) {0, 0, 12};
	objects[0].object->sphere->diameter = 6.0;
	objects[1].object->sphere->center = (t_point3) {1, 1, 2};
	objects[1].object->sphere->diameter = 1.0;
	objects[2].object->sphere->center = (t_point3) {-1, -1, 4};
	objects[2].object->sphere->diameter = 2.0;
	while (i < N_OBJ)
	{
		objects[i].type = PLANE;
		objects[i].object = (t_obj_union *) ft_calloc(1, sizeof(t_obj_union));
		if (objects[i].object == NULL)
			return (ft_malloc_error(NULL, NULL), \
				ft_clean_objects_until_now(objects, i, FALSE), NULL);
		objects[i].object->plane = (t_plane *) ft_calloc(1, sizeof(t_plane));
		if (objects[i].object->plane == NULL)
			return (ft_malloc_error(NULL, NULL), \
				ft_clean_objects_until_now(objects, i, TRUE), NULL);
		i++;
	}
	objects[3].object->plane->point = (t_point3) {-1, -1, 4};
	objects[3].object->plane->normal = (t_vector3) {1, 1, 0};
	objects[4].object->plane->point = (t_point3) {0, -1, 10};
	objects[4].object->plane->normal = (t_vector3) {-1, 1, 0};
	return (objects);
}

void	ft_clean_objects_until_now(t_object *objs, t_uint fail_i, bool w_sph)
{
	t_uint	i;

	i = 0;
	while (i < fail_i)
	{
		free(objs[i].object->sphere);
		free(objs[i].object);
		i++;
	}
	if (w_sph == TRUE)
		free(objs[i].object);
	free(objs);
}
