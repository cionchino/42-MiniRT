#include <miniRT.h>


/* FORMULA
|(P - C) - [ ( P - C) * a ] * a|^2 = r^2

0 <= (P − C) * a <= H

*/

/* static int is_valid_circle(t_vector3 point , t_cylinder cylinder)
{
    t_vector3 diff;
    t_vector3 projection;
    t_vector3 perpendicular;
    double height_projection;
    double rad;
    
    rad = cylinder.diameter / 2;
    diff = v3_diff(point, cylinder.center);
    height_projection = v3_dot_prod(diff, cylinder.axis);
    
    if (ft_are_double_equal(height_projection, 0.0, 0.01) || 
        ft_are_double_equal(height_projection, cylinder.height, 0.01))
    {
        projection = v3_scalar_prod(v3_dot_prod(diff, cylinder.axis), cylinder.axis);
        perpendicular = v3_diff(diff, projection);
        if (v3_dot_prod(perpendicular, perpendicular) <= (rad * rad))
            return (TRUE);
    }
    return (FALSE);
} */

static int is_valid_point(t_vector3 point , t_cylinder cylinder)
{
	t_vector3 	diff;
	t_vector3 	big_diff;
	t_vector3	lets_see;
	double		rad;
	double height_projection;

	/* if(is_valid_circle(point, cylinder) == TRUE)
		return (TRUE); */
	rad = cylinder.diameter / 2;
	diff = v3_diff(point, cylinder.center);
	lets_see = v3_scalar_prod(v3_dot_prod(diff, cylinder.axis), cylinder.axis);
	big_diff = v3_diff(diff, lets_see);
	height_projection = v3_dot_prod(diff, cylinder.axis);
	if (height_projection < 0 || height_projection > cylinder.height)
    	return (FALSE);
	if(ft_are_double_equal(v3_dot_prod(big_diff, big_diff), (rad * rad), 1.0) == TRUE \
		|| v3_dot_prod(big_diff, big_diff) < (rad * rad))
		return (TRUE);
	return (FALSE);
				
}

bool hit_cylinder(t_cylinder *cylinder, t_ray ray,  t_hit *record)
{
	t_vector3 n;


	//n = cylinder->center;
	n = v3_diff(cylinder->center, ray.origin);
	if(is_valid_point(ray.dir, *cylinder) == TRUE)
		return (record->full = TRUE, record->t = 0, \
				record->point = ray_param_point(ray, 0), \
				record->normal = n, TRUE);
	return (FALSE);
}