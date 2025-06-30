
#include <miniRT.h>

int	main(int argc, char **argv)
{
	if (argc < 2)
		errno = E2SMALL;
	else if (argc > 2)
		errno = E2BIG;
	if (errno != SUCCESS)
		return (ft_print_error(PROG_NAME, NULL), errno);

	(void) argv;
	return (0);
}
