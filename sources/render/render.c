
#include <miniRT.h>

static int		ft_ray_color(t_ray ray, t_scene *scene);
static int		ft_calc_pixel(int x, int y, t_data *data);

void	ft_render(t_data *data)
{
	t_uint	x;
	t_uint	y;

	y = 0;
	while (y < data->render->img_settings->img_height)
	{
		x = 0;
		while (x < data->render->img_settings->img_width)
		{
			ft_pixel_put(&data->mlx->img, x, y, ft_calc_pixel(x, y, data));
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(data->mlx->mlx_session, data->mlx->mlx_window, \
		data->mlx->img.image, 0, 0);
}

static int		ft_calc_pixel(int x, int y, t_data *data)
{
	t_ray		ray;
	t_point3	pixel_center;
	t_vector3	ray_dir;
	t_vector3	tmp;

	tmp = v3_sum(v3_scalar_prod(x, data->render->viewport->pixel_delta_u), \
		v3_scalar_prod(y, data->render->viewport->pixel_delta_v));
	pixel_center = v3_sum(data->render->viewport->pixel_00_location, tmp);
	ray_dir	= v3_diff(pixel_center, data->render->camera->lookfrom);
	ray = ray_init(data->render->camera->lookfrom, ray_dir);
	return (ft_ray_color(ray, data->scene));
}


static int		ft_ray_color(t_ray ray, t_scene *scene)
{
	t_color		final_color;
	t_hit		record;
	t_object	*hit_object;

	// Trova l'oggetto più vicino colpito dal raggio
	hit_object = find_hit_object(scene, ray, &record);
	
	if (hit_object != NULL && record.full == TRUE)
	{
		// Ottiene il colore dell'oggetto colpito
		t_color object_color = get_object_color(hit_object);
		
		// Calcola l'illuminazione realistica
		final_color = calculate_lighting(scene, &record, object_color);
	}
	else
	{
		// Colore di sfondo (azzurro cielo sfumato)
		double_t t = 0.5 * (v3_unit_vector(ray.dir).y + 1.0);
		t_color sky_blue = {0, (t_chan)(255 * (1.0 - t) + 100 * t), 
							(t_chan)(255 * (1.0 - t) + 150 * t), 
							(t_chan)(255 * (1.0 - t) + 255 * t)};
		final_color = sky_blue;
	}
	
	return (ft_create_trgb(final_color.transparency, final_color.red, 
						   final_color.green, final_color.blue));
}


/* static int		ft_ray_color(t_ray ray, t_scene *scene)
{
	t_color		color;
	t_hit		record;

	record.full = FALSE;
	// DA CAMBIARE PER FARE L'EFFETTIVO RAY TRACING
	color.transparency = 0;
	if (hit_anything(scene, ray, &record) == TRUE)
	{
		color.red = (t_chan) (127.5 * (record.normal.x + 1.0));
		color.green = (t_chan) (127.5 * (record.normal.y + 1.0));
		color.blue = (t_chan) (127.5 * (record.normal.z + 1.0));
	}
	else
	{
		color.red = scene->ambient->color.red * scene->ambient->ratio;
		color.green = scene->ambient->color.green * scene->ambient->ratio;
		color.blue = scene->ambient->color.blue * scene->ambient->ratio;
	}
	return (ft_create_trgb(0, color.red, color.green, color.blue));
} */
