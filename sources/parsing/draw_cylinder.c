#include <miniRT.h>


/* FORMULA
|(P - C) - [ ( P - C) * a ] * a|^2 = r^2

0 <= (P − C) * a <= H

*/
static int is_valid_point(t_vector3 point , t_cylinder cylinder)
{
	t_vector3 	diff;
	t_vector3 	big_diff;
	t_vector3	lets_see;
	double		rad;

	rad = cylinder.diameter;
	diff = v3_diff(point, cylinder.center);
	lets_see = v3_scalar_prod(v3_dot_prod(cylinder.axis, v3_diff(point, \
			cylinder.center)), cylinder.axis);
	big_diff = v3_diff(diff, lets_see);
	if(v3_dot_prod(big_diff, big_diff) == (rad * rad))
		return (TRUE);
	return (FALSE);
				
} 

static t_ray	cacca(int x, int y, t_data *data)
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
	return (ray);
}


int draw_cilinder(t_data *data)
{
	int height = 720;
	int width = 1440;
	t_cylinder *cylinder = data->scene->objects[2].object->cylinder;
	t_vector3 point;
	double rad;
	t_vector3	ray_dir;
	t_ray ray;

	ray = cacca();
	rad = cylinder->diameter / 2;
	point.y = 0;
	point.z = 0;
	while(point.y < height)
	{
		point.x = 0;
		while(point.x < width)
		{
			if(is_valid_point(point, *cylinder) == TRUE)
				ft_pixel_put(data->mlx->img.image, point.x, point.y, 0xFF0000);
			point.x++;
			
		}
		point.z ++;
		point.y ++;
	}
	mlx_put_image_to_window(data->mlx->mlx_session, data->mlx->mlx_window, data->mlx->img.image, 0, 0);
	return (1);
}
