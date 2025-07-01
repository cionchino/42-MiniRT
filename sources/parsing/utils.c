#include <miniRT.h>

// altro numero nessuna
// 1 free la prima
// 2 free la seconda
// 3 free entrambe

char	*ft_safe_strjoin(char *s, char *s2, int frees)
{
	char	*return_string;

	if (s != NULL && s2 != NULL)
		return_string = ft_strjoin(s, s2);
	else
		return_string = NULL;
	if (frees == 1 || frees == 3)
		free(s);
	if (frees == 2 || frees == 3)
		free(s2);
	return (return_string);
}

int	skip_space(char *str, int i)
{
	while (ft_isspace(str[i]) == TRUE)
		i++;
	return (i);
}

char	*ft_add_char(char **str, char c)
{
	char	app[2];

	app[1] = '\0';
	app[0] = c;
	*str = ft_safe_strjoin(*str, app, 1);
	if (*str == NULL)
		return (NULL);
	return ("");
}

