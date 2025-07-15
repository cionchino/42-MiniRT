
#include <miniRT.h>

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
	ft_printf("Pressed key\t%d\n", keysym);
	if (keysym == XK_Escape)
		ft_handle_close(data);
	else
		return (EXIT_FAILURE);
	return (EXIT_SUCCESS);
}
