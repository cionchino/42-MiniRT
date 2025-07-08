#ifndef MINIRT_CLEANUP_H
# define MINIRT_CLEANUP_H

# include "miniRT_external.h"
# include "miniRT_enums.h"
# include "miniRT_structs.h"

//	Prototypes of functions in file ...
void	free_matrix(char **matrix);
void	ft_cleanup(void *p);
void	ft_clean_scene(void *p, unsigned int i);
void	ft_clean_mlx(void *p);
int		ft_handle_close(t_data *data);
/*-----------------------------------*/
void free_camera(t_camera **camera);
void free_ambient(t_ambient **ambient);
void free_ligths(t_ligth **ligth);
void free_objects(t_object *object, unsigned int i);
/*-----------------------------------*/


#endif