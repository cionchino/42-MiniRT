
#include <miniRT.h>

static t_color	calculate_ambient_light(t_ambient *ambient, t_color object_color);
static t_color	calculate_diffuse_light(t_ligth *light, t_hit *hit, t_color object_color);
static bool		is_in_shadow(t_scene *scene, t_point3 hit_point, t_point3 light_pos);
//static t_color	color_multiply(t_color c1, t_color c2);
static t_color	color_add(t_color c1, t_color c2);
//static t_color	color_scale(t_color color, double_t scale);

/*
DESCRIPTION
Calcola l'illuminazione completa per un punto colpito da un raggio.
Implementa il modello di illuminazione di Phong con:
- Luce ambientale diffusa
- Luce diffusa con ombre
*/
t_color	calculate_lighting(t_scene *scene, t_hit *hit, t_color object_color)
{
	t_color	final_color;
	t_color	ambient_contrib;
	t_color	diffuse_contrib;
	t_uint	i;

	// Inizializza il colore finale a nero
	final_color = (t_color){0, 0, 0, 0};

	// Calcola contributo luce ambientale
	ambient_contrib = calculate_ambient_light(scene->ambient, object_color);
	final_color = color_add(final_color, ambient_contrib);

	// Calcola contributo delle luci puntuali
	i = 0;
	while (i < scene->num_lights)
	{
		// Verifica se il punto è in ombra rispetto a questa luce
		if (!is_in_shadow(scene, hit->point, scene->ligths[i].point))
		{
			diffuse_contrib = calculate_diffuse_light(&scene->ligths[i], hit, object_color);
			final_color = color_add(final_color, diffuse_contrib);
		}
		i++;
	}

	return (final_color);
}

/*
DESCRIPTION
Calcola il contributo della luce ambientale.
La luce ambientale è uniforme e arriva da tutte le direzioni.
*/
static t_color	calculate_ambient_light(t_ambient *ambient, t_color object_color)
{
	t_color	result;

	// Moltiplica il colore dell'oggetto per il colore ambientale e l'intensità
	result.red = (t_chan)(object_color.red * (ambient->color.red / 255.0) * ambient->ratio);
	result.green = (t_chan)(object_color.green * (ambient->color.green / 255.0) * ambient->ratio);
	result.blue = (t_chan)(object_color.blue * (ambient->color.blue / 255.0) * ambient->ratio);
	result.transparency = object_color.transparency;

	return (result);
}

/*
DESCRIPTION
Calcola il contributo della luce diffusa usando la legge di Lambert.
L'intensità è proporzionale al coseno dell'angolo tra normale e direzione luce.
*/
static t_color	calculate_diffuse_light(t_ligth *light, t_hit *hit, t_color object_color)
{
	t_vector3	light_dir;
	double_t	distance;
	double_t	attenuation;
	double_t	dot_product;
	double_t	diffuse_intensity;
	t_color		result;

	// Calcola direzione dalla superficie alla luce
	light_dir = v3_diff(light->point, hit->point);
	distance = v3_module(light_dir);
	light_dir = v3_unit_vector(light_dir);

	// Calcola attenuazione basata sulla distanza (opzionale)
	// Per semplicità, usiamo attenuazione quadratica
	attenuation = 1.0 / (1.0 + 0.1 * distance + 0.01 * distance * distance);

	// Calcola l'intensità diffusa usando la legge di Lambert
	dot_product = v3_dot_prod(hit->normal, light_dir);
	if (dot_product < 0.0)
		dot_product = 0.0; // Non illuminare il lato opposto

	diffuse_intensity = dot_product * light->ratio * attenuation;

	// Applica l'intensità al colore dell'oggetto
	result.red = (t_chan)(object_color.red * (light->color.red / 255.0) * diffuse_intensity);
	result.green = (t_chan)(object_color.green * (light->color.green / 255.0) * diffuse_intensity);
	result.blue = (t_chan)(object_color.blue * (light->color.blue / 255.0) * diffuse_intensity);
	result.transparency = object_color.transparency;

	return (result);
}

/*
DESCRIPTION
Verifica se un punto è in ombra rispetto ad una sorgente luminosa.
Lancia un raggio dal punto verso la luce e controlla se colpisce un oggetto.
*/
static bool	is_in_shadow(t_scene *scene, t_point3 hit_point, t_point3 light_pos)
{
	t_ray	shadow_ray;
	t_hit	shadow_hit;
	t_vector3 light_dir;
	double_t light_distance;
	const double_t SHADOW_BIAS = 0.001; // Evita self-shadowing

	// Calcola direzione e distanza alla luce
	light_dir = v3_diff(light_pos, hit_point);
	light_distance = v3_module(light_dir);
	light_dir = v3_unit_vector(light_dir);

	// Crea shadow ray con piccolo offset per evitare self-shadowing
	shadow_ray.origin = v3_sum(hit_point, v3_scalar_prod(SHADOW_BIAS, light_dir));
	shadow_ray.dir = light_dir;

	shadow_hit.full = FALSE;

	// Se colpisce qualcosa prima di raggiungere la luce, è in ombra
	if (hit_anything(scene, shadow_ray, &shadow_hit))
	{
		if (shadow_hit.t < light_distance - SHADOW_BIAS)
			return (TRUE);
	}

	return (FALSE);
}

/*
DESCRIPTION
Utility functions per operazioni sui colori
*/
/* static t_color	color_multiply(t_color c1, t_color c2)
{
	t_color result;

	result.red = (t_chan)((c1.red * c2.red) / 255);
	result.green = (t_chan)((c1.green * c2.green) / 255);
	result.blue = (t_chan)((c1.blue * c2.blue) / 255);
	result.transparency = c1.transparency;

	return (result);
} */

static t_color	color_add(t_color c1, t_color c2)
{
	t_color result;

	result.red = (t_chan)(fmin(255, c1.red + c2.red));
	result.green = (t_chan)(fmin(255, c1.green + c2.green));
	result.blue = (t_chan)(fmin(255, c1.blue + c2.blue));
	result.transparency = c1.transparency;

	return (result);
}

/* static t_color	color_scale(t_color color, double_t scale)
{
	t_color result;

	result.red = (t_chan)(fmin(255, color.red * scale));
	result.green = (t_chan)(fmin(255, color.green * scale));
	result.blue = (t_chan)(fmin(255, color.blue * scale));
	result.transparency = color.transparency;

	return (result);
} */
