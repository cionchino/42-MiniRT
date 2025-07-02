
#include <miniRT.h>

static int	check_file_valid(char *file)
{
	char	*str;
	int		fd;
	char	str2[3];

	fd = open(file, O_RDONLY);
	if (fd < 0 || !file)
		return (ft_print_error(PROG_NAME, file));
	if (read(fd, str2, 1) <= 0)
	{
		errno = EEMPTYF;
		return (close(fd), ft_print_error(PROG_NAME, file));
	}
	close(fd);
	str = ft_strrchr(file, '.');
	if (!str)
		return (errno = EINVALF, ft_print_error(PROG_NAME, file));
	if (str[0] == '.' && str[1] == 'r' && str[2] == 't' && str[3] == '\0')
		return (SUCCESS);
	return (errno = EINVALF, ft_print_error(PROG_NAME, file));
}

int	check_num_args(int argc, t_data data)
{
	if (argc < 2)
		data.errnmb = E2SMALL;
	else if (argc > 2)
		errno = E2BIG;
	if (errno != SUCCESS)
		return (ft_print_error(PROG_NAME, NULL), errno);
	return (errno);
}

int	parse_scene(int argc, char **argv, t_data data)
{
	errno = SUCCESS;
	if (check_num_args(argc) != SUCCESS)
		return (errno);
	if(check_file_valid(argv[1]) != SUCCESS)
		return (errno);
	if(read_file(argv[1]) != SUCCESS)
		return (errno);

}