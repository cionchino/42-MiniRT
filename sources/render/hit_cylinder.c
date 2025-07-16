
#include <miniRT.h>

/*

*/
bool hit_cylinder(t_cylinder *cylinder, t_ray ray, t_hit *record)
{
	t_hit	wall_rec;
	//t_hit	base_rec;

	if (hit_cylinder_wall(cylinder, ray, &wall_rec) == FALSE)
		return (FALSE);
	copy_hit_record(&wall_rec, record);
	return (TRUE);
}
