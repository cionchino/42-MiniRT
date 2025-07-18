
#include <miniRT.h>

#define LIGHT_DIAMETER	0.2

static t_ligth *single_light(t_scene *scene, t_ray ray, t_hit *rec, t_uint i);

t_ligth	*find_hit_light(t_scene *scene, t_ray ray, t_hit *record)
{
	t_uint	i;
	t_hit	alt_record;
	t_ligth	*closest_light;
	t_ligth	*tmp_light;

	if (record == NULL)
		record = &alt_record;
	closest_light = NULL;
	record->full = FALSE;
	i = 0;
	while (i < scene->num_lights)
	{
		tmp_light = single_light(scene, ray, record, i);
		if (tmp_light != NULL)
			closest_light = tmp_light;
		i++;
	}
	return (closest_light);
}

static t_ligth *single_light(t_scene *scene, t_ray ray, t_hit *rec, t_uint i)
{
	t_ligth	*hit_light;
	t_hit	tmp_record;
	t_ligth	*light;
	bool	ret;

	hit_light = NULL;
	tmp_record.full = FALSE;
	light = &scene->ligths[i];
	ret = hit_sphere(light->point, LIGHT_DIAMETER, ray, &tmp_record);
	if (ret == TRUE && (rec->full == FALSE || tmp_record.t < rec->t))
	{
		copy_hit_record(&tmp_record, rec);
		hit_light = light;
	}
	return (hit_light);
}
