
#ifndef MINIRT_ENUMS_H
# define MINIRT_ENUMS_H

//		Objects types
typedef enum e_obj_type	t_obj_type;
enum e_obj_type
{
	SPHERE,
	PLANE,
	CYLINDER,
};

//		Objects' color palette
typedef enum e_o_palette	t_o_palette;
enum e_o_palette
{
	DEFAULT,
	RED,
	BLUE,
	GREEN,
	YELLOW,
	PURPLE,
	ORANGE,
	PINK,
	TEAL,
	STOP,
};

#endif