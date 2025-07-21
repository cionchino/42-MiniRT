
#ifndef MINIRT_PARSING_H
# define MINIRT_PARSING_H

# include "miniRT_external.h"
# include "miniRT_enums.h"
# include "miniRT_structs.h"

# define FAIL 3

//	Prototypes of functions in file ...

void	free_matrix(char **matrix);

char	*ft_safe_strjoin(char *s, char *s2, int frees);
char	*ft_add_char(char **str, char c);
int		skip_space(char *str, int i);
char *remove_newline(char *str);

/*--------------------------------*/

int ft_is_num(char *num, int skip);
int ft_is_double(char *num);
int ft_is_num_sign(char *num, int skip);
int num_args(char **args, int num);
int	ft_err_pri(char *func, char *s, t_data *data, int line);
int check_file(char *file, t_data *data);
int check_value_norm_to_one(char **matrix, int skip);


/*--------------------------------*/

t_ambient 	*ambient_light(char **coordinate, t_data *data);
t_camera 	*camera(char **coordinate, t_data *data);
t_ligth	 	*light(char **coordinate, t_data *data);
t_sphere	*sphere(char **coordinate, t_data *data);
t_plane		*plane(char **coordinate, t_data *data, char **matr);
t_cylinder	*cylinder(char **coordinate, t_data *data,\
			char	**m, t_cylinder	*cy);


/*--------------------------------*/
int	parse_scene(int argc, char **argv, t_data *data);
t_ligth	*add_light(t_ligth *light, t_data *data);
int	add_object(void *object, t_data *data, int typea);


#endif