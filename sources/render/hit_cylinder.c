
#include <miniRT.h>



/*

*/
bool hit_cylinder(t_cylinder *cylinder, t_ray ray, t_hit *record)
{
	return (hit_cylinder_wall(cylinder, ray, record));
}


