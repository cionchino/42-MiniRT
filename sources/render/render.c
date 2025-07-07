
#include <miniRT.h>

static int		ft_ray_color(t_ray ray);
static int		ft_calc_pixel_color(int x, int y, t_render *render);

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
			ft_pixel_put(&data->mlx->img, x, y, \
				ft_calc_pixel_color(x, y, data->render));
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(data->mlx->mlx_session, data->mlx->mlx_window, \
		data->mlx->img.image, 0, 0);
}

static int		ft_calc_pixel_color(int x, int y, t_render *render)
{
	t_ray		ray;
	t_point3	pixel_center;
	t_vector3	ray_dir;
	t_vector3	tmp;

	tmp = v3_sum(v3_scalar_prod(x, render->viewport->pixel_delta_u), \
		v3_scalar_prod(y, render->viewport->pixel_delta_v));
	pixel_center = v3_sum(render->viewport->pixel_00_location, tmp);
	ray_dir	= v3_diff(pixel_center, render->camera->lookfrom);
	ray = ray_init(render->camera->lookfrom, ray_dir);
	return (ft_ray_color(ray));
}

static int		ft_ray_color(t_ray ray)
{
	t_vector3	unit_dir;
	double_t	a;
	t_chan		red;
	t_chan		blue;
	t_chan		green;

	unit_dir = v3_unit_vector(ray.dir);
	a = 0.5 * (unit_dir.y + 1.0);
	red = (t_chan) ((1.0 - a) * 255 + a * 127.5);
	green = (t_chan) ((1.0 - a) * 255 + a * 178.5);
	blue = (t_chan) ((1.0 - a) * 255 + a * 255);
	return (ft_create_trgb(0, red, green, blue));
}
