
#include <miniRT.h>

static void	ft_init_events(t_mlx *mlx);

/*
PARAMETERS
argv:		argument vector of the program fractol
set_num:	identifier of the fractal
z0:			starting complex value for the iterations

DESCRIPTION
This function initialize the window and image for the fractal, all the value in
the frac struct, the events hooks, the color palette, based on the set_num iden-
tifier and the starting value z0.

RETURN VALUE
None.

EXPLANATION
To show something on the screen using the mlx, I need to initialize 3 things: a
session with the X11 server (mlx_session), a window (mlx_window) and a image to
put into the window (img.image). The session is initialized with the mlx_init
function. The window is initialized with the mlx_new_window function, which
needs the previously opened session, width and heigth of the window, and a title 
(string) to show at the top of the window. The image is initialized using the
mlx_new_image function, which needs the previously opened session and width and 
heigth of the image. The image will contain the fractal and it will be put on
the window after the fractal is rendered. Data about the image is retrieved
using the mlx_get_data_addr function and saved in the img structure: img.addr
is a pointer to the first pixel of the image (an image is just a memory area)
and is returned by the function; img.bpp are the bits per pixel, img.line_len
is the length in bytes of a line (it can be longer than the width of the image
times the number of bytes per pixel because of data alignment and structure
padding), img.endian is set based on the endianess of the machine where the
program is compiled. More information can be found in the links below:
-	mlx: https://harm-smits.github.io/42docs/libs/minilibx/getting_started.html
-	endianess: https://en.wikipedia.org/wiki/Endianness
At the end of the function all the value in the frac struct, the events hooks,
the color palette are initialized by the respective init functions.
*/
t_mlx	*ft_init_mlx(void)
{
	t_mlx	*mlx;

	mlx = ft_calloc(1, sizeof(t_mlx));
	if (mlx == NULL)
		return (ft_malloc_error(NULL, NULL), NULL);
	mlx->name = ft_strdup(WINDOW_TITLE);
	if (mlx->name == NULL)
		return (ft_malloc_error(mlx, free), NULL);
	mlx->mlx_session = mlx_init();
	if (mlx->mlx_session == NULL)
		return (free(mlx->name), ft_malloc_error(mlx, free), NULL);
	mlx->mlx_window = mlx_new_window(mlx->mlx_session, WIDTH, HEIGHT, \
		mlx->name);
	if (mlx->mlx_window == NULL)
		return (ft_malloc_error(mlx, ft_clean_mlx), NULL);
	mlx->img.image = mlx_new_image(mlx->mlx_session, WIDTH, HEIGHT);
	if (mlx->img.image == NULL)
		return (ft_malloc_error(mlx, ft_clean_mlx), NULL);
	mlx->img.addr = mlx_get_data_addr(mlx->img.image, &mlx->img.bpp, \
		&mlx->img.line_len, &mlx->img.endian);
	ft_init_events(mlx);
	return (mlx);
}

/*
PARAMETERS
frac:		struct that contains all the information about the fractal to render
set_num:	identifier of the fractal
z0:			starting complex value for the iterations

DESCRIPTION
This function initialize all the value in the frac struct, based on the set_num
identifier and the starting value z0.

RETURN VALUE
None.
*/
/* void	ft_init_data(t_fractal *frac, int set_num, t_complex z0)
{
	
} */

/*
PARAMETERS
frac:	struct which contains all the information about the fractal to render

DESCRIPTION
This function initialize the events hook of the program.

RETURN VALUE
None.

EXPLANATION
A event hook is something that listens to the events. The function mlx_hook
starts the hook, so the program starts listening to inputs. The input type is
described in the second parameter of mlx_hook: KeyPress listens to keyboard
inputs, ButtonPress listens to mouse input, DestroyNotify listens to the X
button situated at the top right of the window. Each event (input) has an accor-
ding mask: changing the mask gives more control on which inputs to accept or
reject. The masks set here are the default ones for the types of event chosen.
The fourth parameter of mlx_hook is the pointer to the function that will be
called when an event is detected. The fifth parameter of mlx_hook is the para-
meter that will be passed to the function pointed to by the pointer at the
fourth parameter of mlx_hook. The prototype of that function is different based
on the type of event, and it always has a void pointer as the last parameter,
which it will be populated by the fifth parameter of mlx_hook.
More information about the mlx events can be found in the documentation:
https://harm-smits.github.io/42docs/libs/minilibx/events.html
*/
static void	ft_init_events(t_mlx *mlx)
{
	/* mlx_hook(mlx->mlx_window, KeyPress, KeyPressMask, \
		ft_handle_keys, mlx);
	mlx_hook(mlx->mlx_window, ButtonPress, ButtonPressMask, \
		ft_handle_mouse, mlx); */
	mlx_hook(mlx->mlx_window, DestroyNotify, StructureNotifyMask, \
		ft_handle_close, mlx);
}
