
#ifndef MINIRT_IMAGES_H
# define MINIRT_IMAGES_H

# include "miniRT_external.h"
# include "miniRT_enums.h"
# include <libft.h>

//	Struct that defines an image
typedef struct s_image
{
	void		*image;			/*	Pointer to image				*/
	char		*addr;			/*	Pointer to a single byte		*/
	int			bpp;			/*	Bits per pixel					*/
	int			line_len;		/*	Length in memory of a line		*/
	int			endian;			/*	Endianess yes or no				*/
}				t_image;

//	Struct to contain the fractal
typedef struct s_mlx
{
	//			Variables related to the image
	char		*name;			/*	Title of the window				*/
	void		*mlx_session;	/*	Session with the X11 server		*/
	void		*mlx_window;	/*	Pointer to the window			*/
	t_image		img;			/*	Actual image of the fractal		*/
}				t_mlx;

//# define ASPECT_RATIO	16.0 / 9.0
# define HEIGHT		720
# define WIDTH		1280

# define WINDOW_TITLE	"Best miniRT ever!"

#endif
