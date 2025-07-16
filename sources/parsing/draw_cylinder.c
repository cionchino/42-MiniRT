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

/* static int is_valid_point(t_vector3 point , t_cylinder cylinder)
{
	t_vector3 	diff;
	t_vector3 	big_diff;
	t_vector3	lets_see;
	double		rad;
	double height_projection;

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
				
} */


/* static bool circle_contains_point(t_vector3 point, t_vector3 center, \
		t_vector3 normal, double radius)
{	

} */

bool hit_cylinder(t_cylinder *cylinder, t_ray ray, t_hit *record)
{
	// Step 1: Vector setup
	t_vector3 CO = v3_diff(ray.origin, cylinder->center);
	double radius = cylinder->diameter / 2.0;
	
	// Step 2: Perpendicular components
	double DA = v3_dot_prod(ray.dir, cylinder->axis);
	double COA = v3_dot_prod(CO, cylinder->axis);
	
	t_vector3 D_perp = v3_diff(ray.dir, v3_scalar_prod(DA, cylinder->axis));
	t_vector3 CO_perp = v3_diff(CO, v3_scalar_prod(COA, cylinder->axis));
	
	// Step 3: Quadratic equation coefficients
	double a = v3_dot_prod(D_perp, D_perp);
	double b = 2.0 * v3_dot_prod(CO_perp, D_perp);
	double c = v3_dot_prod(CO_perp, CO_perp) - radius * radius;
	
	// Step 4: Solve quadratic
	double discriminant = b * b - 4 * a * c;
	if (discriminant < 0)
		return (FALSE);
	
	double sqrt_disc = sqrt(discriminant);
	double t1 = (-b - sqrt_disc) / (2 * a);
	double t2 = (-b + sqrt_disc) / (2 * a);
	
	// Step 5: Check both solutions
	double t_values[2] = {t1, t2};
	for (int i = 0; i < 2; i++)
	{
		double t = t_values[i];
		if (t > 0.001)
		{
			double height_at_t = COA + t * DA;
			if (height_at_t >= 0 && height_at_t <= cylinder->height)
			{
				record->full = TRUE;
				record->t = t;
				record->point = ray_param_point(ray, t);
				
				// Step 6: Calculate normal
				t_vector3 axis_point = v3_sum(cylinder->center, 
					v3_scalar_prod(height_at_t, cylinder->axis));
				record->normal = v3_unit_vector(v3_diff(record->point, axis_point));
				
				return (TRUE);
			}
			/* else if(circle() == TRUE)
			{

			} */
		}
	}
	return (FALSE);
}
