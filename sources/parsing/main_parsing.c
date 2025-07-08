#include <miniRT.h>

int main(int argc, char **argv)
{
	t_data *data;

	data = malloc(sizeof(data));
	parse_scene(argc, argv, data);
	print_scene_debug(data);
	return (0);
}