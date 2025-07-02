
#include <miniRT.h>

void	write_color_ppm(t_color color)
{
	int	red;
	int	blue;
	int green;

	red = (int) (color.red);
	blue = (int) (color.blue);
	green = (int) (color.green);
	printf("%d %d %d\n", red, blue, green);
}
