
#include <miniRT.h>

int	parse_scene(int argc, char **argv)
{
	if (check_num_args(argc) != SUCCESS)
		return (errno);
}

int	check_num_args(int argc)
{
	errno = SUCCESS;
	if (argc < 2)
		errno = E2SMALL;
	else if (argc > 2)
		errno = E2BIG;
	if (errno != SUCCESS)
		return (ft_print_error(PROG_NAME, NULL), errno);
	return (errno);
}