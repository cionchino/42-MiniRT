
#ifndef MINIRT_MATH_H
# define MINIRT_MATH_H

# include "miniRT_external.h"
# include "miniRT_enums.h"
# include "miniRT_structs.h"

typedef struct s_ray	t_ray;

struct s_ray
{
	t_point3	origin;
	t_vector3	dir;
};

#endif