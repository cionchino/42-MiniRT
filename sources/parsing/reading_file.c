#include <miniRT.h>

static int check_format(char *line)
{
	int i;

	i = skip_space(line, 0);
	if(line[i] == 'A')
	{
		return (errno);
	}
	if(line[i] == 'C')
	{
		return (errno);
	}
	if(line[i] == 'L')
	{
		return (errno);
	}
	if(line[i] == 's' && line[i + 1] == 'p')
	{
		return (errno);
	}
	if(line[i] == 'p' && line[i + 1] == 'l')
	{
		return (errno);
	}
	if(line[i] == 'c' && line[i + 1] == 'y')
	{
		return (errno);
	}

}

static char **reading(char *name_file)
{
	int fd;
	char *line;

	all_file = ft_calloc(1, 1);
	fd = open(name_file, 777);
	while(1)
	{
		line = get_next_line(fd);
		if(line == NULL)
			break;
		if(check_format(line))
	}
	return (all_file);
}



int check_file(char *file)
{
	char *ins_file;

	ins_file = reading(file);
	if((ins_file) != SUCCESS)
	{
		ft_print_error(PROG_NAME, file);
		return(errno);
	}
}