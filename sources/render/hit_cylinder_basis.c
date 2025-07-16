
#include <miniRT.h>

bool	hit_cylinder_basis(t_cylinder *cylinder, t_ray ray, t_hit *record)
{
	t_point3	base_center1;
	t_point3	base_center2;
	t_hit		base1_rec;
	t_hit		base2_rec;

	base_center1 = v3_sum(cylinder->center, \
		v3_scalar_prod(-cylinder->height * 0.5, cylinder->axis));
	base_center2 = v3_sum(cylinder->center, \
		v3_scalar_prod(cylinder->height * 0.5, cylinder->axis));
	
	hit_plane(v3_sum(cylinder->center, ))
}

static bool	hit_single_base()
{
	
}