#include <miniRT.h>

static char	*ft_strerror(int errnmb)
{
	if (errnmb == E2SMALL)
		return (E2SMALL_MSG);
	else if (errnmb == EEMPTYF)
		return (EEMPTYF_MSG);
	else if (errnmb == EINVALF)
		return (EINVALF_MSG);
	else if (errnmb == EINVAFF)
		return (EINVAFF_MSG);
	else
		return (strerror(errnmb));
}

int	ft_err_pri(char *func, char *s, t_data *data)
{
	int	ev;

	ev = data->errnmb;
	ft_dprintf(STDERR_FILENO, "Error\n");
	if (s == NULL)
		ft_dprintf(STDERR_FILENO, "%s: %s\n", func, ft_strerror(ev));
	else
		ft_dprintf(STDERR_FILENO, "%s: %s: %s\n", func, s, ft_strerror(ev));
	return (ev);
}
