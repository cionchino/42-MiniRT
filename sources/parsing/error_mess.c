#include <miniRT.h>

static char *type_of_error(int ev)
{
	if (ev == 135)
		return ("Invalid color value");
	else if (ev == 136)
		return ("Invalid diameter value");
	else if (ev == 137)
		return ("Invalid center coordinates");
	else if (ev == 138)
		return ("Invalid coordinates");
	else if (ev == 139)
		return ("Not normalized vector");
	else if (ev == 140)
		return ("Non-existent type");
	else if (ev == 141)
		return ("Invalid ratio value");
	else if (ev == 142)
		return ("Invalid field of view (FOV) value");
	else if (ev == 143)
		return ("Invalid brightness value");
	else if (ev == 144)
		return ("to many/few arguments or general invalid file content");
	else
		return ("Unknown error");
}

static char	*ft_strerror(int errnmb)
{
	if (errnmb == E2SMALL)
		return (E2SMALL_MSG);
	else if (errnmb == EEMPTYF)
		return (EEMPTYF_MSG);
	else if (errnmb == EINVALF)
		return (EINVALF_MSG);
	else if (errnmb >= 135 || errnmb <= 144)
		return (EINVAFF_MSG);
	else
		return (strerror(errnmb));
}

int	ft_err_pri(char *func, char *s, t_data *data, int line)
{
	int	ev;

	ev = data->errnmb;
	ft_dprintf(STDERR_FILENO, "Error\n");
	if (s == NULL)
		ft_dprintf(STDERR_FILENO, "%s: %s\n", func, ft_strerror(ev));
	else if (ev > 134 && ev < 145)
	{
		ft_dprintf(STDERR_FILENO, "%s: on line %d: %s\n",\
		func, line, type_of_error(ev));
		ev = 144;
	}
	else
		ft_dprintf(STDERR_FILENO, "%s: %s: %s\n", func, s, ft_strerror(ev));
	return (ev);
}
