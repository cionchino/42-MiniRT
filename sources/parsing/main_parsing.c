#include <miniRT.h>


void setting_mlx(t_mlx **mlx,t_data *data)
{
	*mlx = (t_mlx *) ft_calloc(1, sizeof(t_mlx));
	(*mlx)->mlx_session = mlx_init();
	if (!*mlx)
		return;
	(*mlx)->mlx_window = mlx_new_window((*mlx)->mlx_session, 1440, 720, "Cylinder");
	if (!(*mlx)->mlx_window)
		return;
	mlx_hook((*mlx)->mlx_window, DestroyNotify, StructureNotifyMask, \
		ft_handle_close, data);	
	(*mlx)->img.image = mlx_new_image((*mlx)->mlx_session, 1440, 720);
	if ((*mlx)->img.image)
		(*mlx)->img.addr = mlx_get_data_addr((*mlx)->img.image, &(*mlx)->img.bpp, \
			&(*mlx)->img.line_len, &(*mlx)->img.endian);
}

int main(int argc, char **argv)
{
	t_data *data;
	t_chan	errnmb;

	data = malloc(sizeof(t_data));
	if (data == NULL)
		return (printf("LUIS METTI I CONTROLLI!!!\n"), 1);
	if(parse_scene(argc, argv, data) != SUCCESS)
	{
		ft_err_pri(PROG_NAME, NULL, data, 0);
		errnmb = data->errnmb;
		ft_cleanup(data);
		exit(errnmb);
	}
	setting_mlx(&data->mlx, data);
	print_scene_summary(data->scene);
	// draw_cilinder(data);
	mlx_loop(data->mlx->mlx_session);
	ft_cleanup(data);
	return (0);
}