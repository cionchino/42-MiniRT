
#include <miniRT.h>

t_point3	ray_param_point(t_ray ray, double_t t)
{
	return (v3_sum(ray.origin, v3_scalar_prod(t, ray.dir)));
}
