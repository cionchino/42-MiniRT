
#include <miniRT.h>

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
	scene->ligths = NULL;
	scene->objects = NULL;
	return (scene);
}
