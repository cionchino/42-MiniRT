
#ifndef MINIRT_IMAGES_H
# define MINIRT_IMAGES_H

# include "miniRT_external.h"
# include "miniRT_enums.h"
# include "miniRT_structs.h"
# include <libft.h>

//	Abbreviations
typedef unsigned int		t_uint;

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

//
# define HEIGHT				720
# define WIDTH				1280
# define SAMPLES_PER_PIXELS	10
# define MAX_DEPTH			10

//
# define WIDTH_MAX			15360
# define HEIGHT_MAX			15360

//
# define WINDOW_TITLE	"Best miniRT ever!"

typedef struct s_render		t_render;
typedef struct s_cam_sett	t_cam_sett;
typedef struct s_img_sett	t_img_sett;
typedef struct s_viewport	t_viewport;

struct s_cam_sett
{
	//	Camera center coordinates
	t_point3	lookfrom;
	//	Camera where it is pointing
	t_point3	lookat;
	//	Vertical vector starting from the camera
	t_vector3	vector_up;
	// Camera frame basis vectors
	t_vector3	u;
	t_vector3	v;
	t_vector3	w;
	//	Horizontal field of view
	double_t	hfov;
};

struct s_img_sett
{
	double_t	aspect_ratio;
	t_uint		img_width;
	t_uint		img_height;
	t_uint		samples_per_pixel;
	t_uint		max_depth;
};

struct s_viewport
{
	double_t	width;
	double_t	height;
	t_vector3	u;
	t_vector3	v;
	t_vector3	pixel_delta_u;
	t_vector3	pixel_delta_v;
	t_point3	up_left_corner;
	t_point3	pixel_00_location;
};

struct s_render
{
	t_cam_sett	*camera;
	t_img_sett	*img_settings;
	t_viewport	*viewport;
};


#endif
