#include <miniRT.h>

static int check_format(char *line)
{

	char **matrix;
	int		error;

	matrix = ft_split(line, ' ');
	if(matrix == NULL)
		return (errno);
	if(ft_strncmp(matrix[0], "A", ft_strlen(matrix[0]) == 0))
		ambient_light(&matrix[1]);
	else if (ft_strncmp(matrix[0], "C", ft_strlen(matrix[0]) == 0))
		Camera(&matrix[1]);
	else if (ft_strncmp(matrix[0], "L", ft_strlen(matrix[0]) == 0))
		Light(&matrix[1]);
	else if (ft_strncmp(matrix[0], "sp", ft_strlen(matrix[0]) == 0))
		Sphere(&matrix[1]);
	else if (ft_strncmp(matrix[0], "pl", ft_strlen(matrix[0]) == 0))
		Plane(&matrix[1]);
	else if (ft_strncmp(matrix[0], "cy", ft_strlen(matrix[0]) == 0))
		Cylinder(&matrix[1]);
	else
		errno == EINVAFF;
	return (free(matrix), errno);
}

static int reading(char *name_file)
{
	int fd;
	char *line;

	fd = open(name_file, 777);
	while(1)
	{
		line = get_next_line(fd);
		if(line == NULL)
			break;
		if(check_format(line) != SUCCESS)

	}
	return (all_file);
}



int check_file(char *file)
{
	//char *ins_file;

	//ins_file = reading(file);
	if((ins_file) != SUCCESS)
	{
		ft_print_error(PROG_NAME, file);
		return(errno);
	}
}