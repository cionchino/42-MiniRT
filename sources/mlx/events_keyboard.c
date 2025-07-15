
#include <miniRT.h>

static void	camera_rotate(int keysym, t_data *data);
static void	camera_translate(void){return ;}
static void	object_rotate(void){return ;}
static void	object_translate(void){return ;}
//static void	object_translate(int keysym, t_data *data);

/*
PARAMETERS
keysym:	keycode of the pressed key on the keyboard
data:	struct which contains all the information about the image to render

DESCRIPTION
This function is called by mlx_hook when a key on the keyboard is pressed.
It handles the keys below:
-	ESC:		it closes the program
-	TO BE ADDED
This function also prints on the STDIN the keycode of the pressed key.
If the pressed key has a purposee, the correspondent function is called and the
image is then re-rendered to see the modifications.

RETURN VALUE
This function returns EXIT_SUCCESS = 0 if the pressed key has a purpose and
re-renders the image, it returns EXIT_FAILURE = 1 if it has no purpose.
*/
int	ft_handle_keys(int keysym, t_data *data)
{
	printf("Pressed key\t0x%04x\n", keysym);
	if (keysym == XK_Escape)
		ft_handle_close(data);
	else if (data->sel_obj == NULL && (keysym == XK_Up || keysym == XK_Down || \
				keysym == XK_Left || keysym == XK_Right))
		camera_rotate(keysym, data);
	else if (data->sel_obj == NULL && \
			(keysym == XK_w || keysym == XK_a || keysym == XK_s || \
			keysym == XK_d || keysym == XK_Shift_L || keysym == XK_space))
		camera_translate();
	else if (data->sel_obj != NULL && (keysym == XK_Up || keysym == XK_Down \
			|| keysym == XK_Left || keysym == XK_Right))
		object_rotate();
	else if (data->sel_obj != NULL && \
			(keysym == XK_w || keysym == XK_a || keysym == XK_s || \
			keysym == XK_d || keysym == XK_Shift_L || keysym == XK_space))
		object_translate();
	
	else
		return (EXIT_FAILURE);
	return (EXIT_SUCCESS);
}

/* static void	object_translate(int keysym, t_data *data)
{
	t_vector3	camera_dir;


	if (keysym == XK_w)
} */

static void	camera_rotate(int keysym, t_data *data)
{
	t_camera	*camera;
	t_cam_sett	*set;

	camera = data->scene->camera;
	set = data->render->camera;
	if (keysym == XK_Left)
		camera->dir = v3_rotate_around_axis(camera->dir, set->v, M_PI / 36.0);
	else if (keysym == XK_Right)
		camera->dir = v3_rotate_around_axis(camera->dir, set->v, -M_PI / 36.0);
	else if (keysym == XK_Up)
		camera->dir = v3_rotate_around_axis(camera->dir, set->u, M_PI / 36.0);
	else if (keysym == XK_Down)
		camera->dir = v3_rotate_around_axis(camera->dir, set->u, -M_PI / 36.0);
	printf("New camera Direction:\t%.2f %.2f %.2f\n", camera->dir.x, \
		camera->dir.y, camera->dir.z);
	ft_clean_render(data->render);
	data->render = ft_init_rendering_options(data->scene);
	if (data->render == NULL)
		return (ft_cleanup(data), exit(errno));
	ft_render(data);
}
