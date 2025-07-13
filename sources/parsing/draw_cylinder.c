#include <miniRT.h>

int draw_cilinder(t_data *data)
{
	int height = 720;
	int width = 1440;
	t_cylinder cylinder = data->scene->objects[2].object->cylinder;
	t_vector3 point;
	double rad;

	rad = cylinder.diameter / 2;
	point.y = 0;
	while(point.y < height)
	{
		point.x = 0;
		while(point.x < width)
		{
			point.z = 0;
			if(v3_dot_prod(v3_diff( v3_diff(cylinder.center, point) , \
				v3_scalar_prod(cylinder.axis, \
				v3_dot_prod(pc_diff, cylinder.axis))), \
				v3_diff( v3_diff(cylinder.center, point) , \
				v3_scalar_prod(cylinder.axis, \
				v3_dot_prod(pc_diff, cylinder.axis))
			)) <= rad * rad)
				ft_pixel_put(data->mlx->img.image, point.x, point.y, 0xFF0000);
			point.x++;
		}
		point.y ++;
	}
}
