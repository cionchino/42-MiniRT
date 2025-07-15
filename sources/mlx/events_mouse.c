
#include <miniRT.h>

static void	set_selected_object(int x, int y, t_data *data);
static void	unset_selected_object(t_data *data);
static void	zoom(t_data *data, double_t zoom_factor);

/*
-	Button1 (left click):			select object
-	Button2 (scroll wheel click):	nothing
-	Button3 (right click):			deselect object
-	Button4 (scroll wheel up):		zoom
-	Button5 (scroll wheel down):	dezoom
*/
int	ft_handle_mouse(int button, int x, int y, t_data *data)
{
	ft_printf("Pressed button\t%d\tat x=%d y=%d\n", button, x, y);
	if (button == Button1)
		set_selected_object(x, y, data);
	else if (button == Button3)
		unset_selected_object(data);
	else if (button == Button5)
		zoom(data, 1.10);
	else if (button == Button4)
		zoom(data, 0.90);
	else
		return (EXIT_FAILURE);
	if (button == Button4 || button == Button5)
	{
		if (data->render != NULL)
			ft_clean_render(data->render);
		data->render = ft_init_rendering_options(data->scene);
		if (data->render == NULL)
			return (ft_cleanup(data), exit(errno), errno);
		ft_render(data);
	}
	return (EXIT_SUCCESS);
}

static void	set_selected_object(int x, int y, t_data *data)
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
	data->sel_obj = find_hit_object(data->scene, ray, NULL);
	ft_printf("Selected object: ");
	if (data->sel_obj != NULL)
	{
		if (data->sel_obj->type == SPHERE)
			ft_printf("sphere\t\t(");
		else if (data->sel_obj->type == PLANE)
			ft_printf("plane\t\t(");
		else if (data->sel_obj->type == CYLINDER)
			ft_printf("cylinder\t(");
		ft_printf("%p)\n", data->sel_obj);
	}
	else
		ft_printf("\t\t%p\n", data->sel_obj);
}

static void	unset_selected_object(t_data *data)
{
	ft_printf("Deselected object: ");
	if (data->sel_obj != NULL)
	{
		if (data->sel_obj->type == SPHERE)
			ft_printf("sphere\t(");
		else if (data->sel_obj->type == PLANE)
			ft_printf("plane\t(");
		else if (data->sel_obj->type == CYLINDER)
			ft_printf("cylinder\t(");
		ft_printf("%p)\n", data->sel_obj);
	}
	else
		ft_printf("\t\t%p\n", data->sel_obj);
	data->sel_obj = NULL;
}

static void	zoom(t_data *data, double_t zoom_factor)
{
	double_t	current_fov;
	double_t	new_fov;
	double_t	tan_half_fov;

	current_fov = data->scene->camera->fov;
	tan_half_fov = tan(deg_to_rad(current_fov / 2.0)) * zoom_factor;
	new_fov = rad_to_deg(2.0 * atan(tan_half_fov));
	if (new_fov <= 1.0)
		new_fov = 1.0;
	else if (new_fov >= 179.0)
		new_fov = 179.0;
	data->scene->camera->fov = new_fov;
	printf("New camera FOV: %.2f\n", new_fov);
}
