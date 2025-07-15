
#include <miniRT.h>

/*
DESCRIPTION
Ottiene il colore di un oggetto in base al suo tipo.
*/
t_color	get_object_color(t_object *object)
{
	if (object->type == SPHERE)
		return (object->object->sphere->color);
	else if (object->type == PLANE)
		return (object->object->plane->color);
	else if (object->type == CYLINDER)
		return (object->object->cylinder->color);
	
	// Colore di default (bianco) in caso di errore
	return ((t_color){0, 255, 255, 255});
}

/*
DESCRIPTION
Trova l'oggetto che è stato colpito dal raggio.
Restituisce NULL se nessun oggetto è stato trovato.
*/
t_object	*find_hit_object(t_scene *scene, t_ray ray, t_hit *hit_record)
{
	t_uint		i;
	t_object	*obj;
	t_hit		tmp_record;
	t_object	*closest_object;
	bool		ret;

	closest_object = NULL;
	hit_record->full = FALSE;
	tmp_record.full = FALSE;
	i = 0;
	
	while (i < scene->num_objects)
	{
		obj = &scene->objects[i];
		ret = FALSE;
		
		if (obj->type == SPHERE)
			ret = hit_sphere(obj->object->sphere->center, \
				0.5 * obj->object->sphere->diameter, ray, &tmp_record);
		else if (obj->type == PLANE)
			ret = hit_plane(obj->object->plane->point, \
				obj->object->plane->normal, ray, &tmp_record);
		else if (obj->type == CYLINDER)
			ret = hit_cylinder(obj->object->cylinder, ray, &tmp_record);
		if (ret == TRUE && (hit_record->full == FALSE || tmp_record.t < hit_record->t))
		{
			copy_hit_record(&tmp_record, hit_record);
			closest_object = obj;
		}
		i++;
	}
	
	return (closest_object);
}
