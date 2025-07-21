#include <miniRT.h>

static void print_color(t_color color)
{
	printf("RGB(%d,%d,%d)", color.red, color.green, color.blue);
}

static void print_point3(t_point3 point)
{
	printf("(%.2f,%.2f,%.2f)", point.x, point.y, point.z);
}

static void print_vector3(t_vector3 vector)
{
	printf("(%.2f,%.2f,%.2f)", vector.x, vector.y, vector.z);
}

static void print_camera(t_camera *camera)
{
	printf("=== CAMERA ===\n");
	if (camera == NULL)
	{
		printf("  Camera is NULL\n");
		return;
	}
	printf("  Position: ");
	print_point3(camera->point);
	printf("\n  Direction: ");
	print_vector3(camera->dir);
	printf("\n  FOV: %.2f degrees\n", camera->fov);
}

static void print_ambient(t_ambient *ambient)
{
	printf("\n=== AMBIENT LIGHT ===\n");
	if (ambient == NULL)
	{
		printf("  Ambient light is NULL\n");
		return;
	}
	printf("  Lighting ratio: %.2f\n", ambient->ratio);
	printf("  Color: ");
	print_color(ambient->color);
	printf("\n");
}

static void print_lights(t_ligth *lights, unsigned int num_lights)
{
	unsigned int i;

	printf("\n=== LIGHTS ===\n");
	if (lights == NULL)
	{
		printf("  No lights defined\n");
		return;
	}
	
	printf("  Total lights: %u\n", num_lights);
	i = 0;
	while (i < num_lights)
	{
		printf("  Light %u:\n", i + 1);
		printf("    Position: ");
		print_point3(lights[i].point);
		printf("\n    Brightness ratio: %.2f\n", lights[i].ratio);
		printf("    Color: ");
		print_color(lights[i].color);
		printf("\n");
		i++;
	}
	if (num_lights == 0)
		printf("  No lights found\n");
}

static void print_sphere(t_sphere *sphere)
{
	printf("    Center: ");
	print_point3(sphere->center);
	printf("\n    Diameter: %.2f\n", sphere->diameter);
	printf("    Color: ");
	print_color(sphere->color);
	printf("\n");
}

static void print_plane(t_plane *plane)
{
	printf("    Point: ");
	print_point3(plane->point);
	printf("\n    Normal vector: ");
	print_vector3(plane->normal);
	printf("\n    Color: ");
	print_color(plane->color);
	printf("\n");
}

static void print_cylinder(t_cylinder *cylinder)
{
	printf("    Center: ");
	print_point3(cylinder->center);
	printf("\n    Axis: ");
	print_vector3(cylinder->axis);
	printf("\n    Diameter: %.2f\n", cylinder->diameter);
	printf("    Height: %.2f\n", cylinder->height);
	printf("    Color: ");
	print_color(cylinder->color);
	printf("\n");
}

static void print_objects(t_object *objects, unsigned int num_objects)
{
	unsigned int i;

	printf("\n=== OBJECTS ===\n");
	if (objects == NULL || num_objects == 0)
	{
		printf("  No objects defined\n");
		return;
	}
	
	printf("  Total objects: %u\n", num_objects);
	i = 0;
	while (i < num_objects)
	{
		printf("\n  Object %u - ", i + 1);
		if (objects[i].object == NULL)
		{
			printf("ERROR: Object union pointer is NULL\n");
			i++;
			continue;
		}
		
		if (objects[i].type == SPHERE)
		{
			printf("SPHERE:\n");
			if (objects[i].object->sphere == NULL)
				printf("    ERROR: Sphere pointer is NULL\n");
			else
				print_sphere(objects[i].object->sphere);
		}
		else if (objects[i].type == PLANE)
		{
			printf("PLANE:\n");
			if (objects[i].object->plane == NULL)
				printf("    ERROR: Plane pointer is NULL\n");
			else
				print_plane(objects[i].object->plane);
		}
		else if (objects[i].type == CYLINDER)
		{
			printf("CYLINDER:\n");
			if (objects[i].object->cylinder == NULL)
				printf("    ERROR: Cylinder pointer is NULL\n");
			else
				print_cylinder(objects[i].object->cylinder);
		}
		else
		{
			printf("UNKNOWN TYPE (%d)\n", objects[i].type);
		}
		i++;
	}
}

void print_scene_summary(t_scene *scene)
{
	printf("\n");
	printf("=====================================\n");
	printf("         SCENE SUMMARY\n");
	printf("=====================================\n");
	
	if (scene == NULL)
	{
		printf("ERROR: Scene is NULL!\n");
		return;
	}
	
	print_camera(scene->camera);
	print_ambient(scene->ambient);
	print_lights(scene->ligths, scene->num_lights);
	print_objects(scene->objects, scene->num_objects);
	
	printf("\n=====================================\n");
	printf("         END OF SCENE\n");
	printf("=====================================\n\n");
}

void print_scene_debug(t_data *data)
{
	printf("\n");
	printf("=====================================\n");
	printf("         DEBUG INFO\n");
	printf("=====================================\n");
	
	if (data == NULL)
	{
		printf("ERROR: Data is NULL!\n");
		return;
	}
	
	printf("Error number: %d\n", data->errnmb);
	printf("Scene pointer: %p\n", (void*)data->scene);
	printf("MLX pointer: %p\n", (void*)data->mlx);
	printf("Render pointer: %p\n", (void*)data->render);
	
	if (data->scene != NULL)
	{
		printf("Number of objects: %u\n", data->scene->num_objects);
		printf("Number of lights: %u\n", data->scene->num_lights);
		printf("Lights pointer: %p\n", (void*)data->scene->ligths);
		printf("Objects pointer: %p\n", (void*)data->scene->objects);
		printf("Camera pointer: %p\n", (void*)data->scene->camera);
		printf("Ambient pointer: %p\n", (void*)data->scene->ambient);
		print_scene_summary(data->scene);
	}
	else
	{
		printf("Scene is NULL - cannot display scene data\n");
	}
}
