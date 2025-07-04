
#ifndef MINIRT_CLEANUP_H
# define MINIRT_CLEANUP_H

# include "miniRT_external.h"
# include "miniRT_enums.h"
# include "miniRT_structs.h"

//	Prototypes of functions in file ...
void	free_matrix(char **matrix);
/*-----------------------------------*/
void free_camera(t_camera **camera);
void free_ambient(t_ambient **ambient);
void free_ligths(t_ligth **ligth);
void free_objects(t_object **object);
/*-----------------------------------*/


#endif