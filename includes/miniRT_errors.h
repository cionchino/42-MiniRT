
#ifndef MINIRT_ERRORS_H
# define MINIRT_ERRORS_H

//	Unix error codes
# include <errno.h>
# define SUCCESS		0		/*	Suckseed					*/
# define E2SMALL 		41		/*	Argument list too short		*/
# define EEMPTYF		58		/*	Empty file					*/
# define EINVALF		134		/*	Invalid file				*/
# define EINVAFF		135		/*	Invalid Content of the file	*/

# define EMACROS		192		/*	Error in macro settings		*/


//	Error messages
# define E2SMALL_MSG	"Argument list too short"
# define EEMPTYF_MSG	"Input file is empty"
# define EINVALF_MSG	"Invalid input file"
# define EINVAFF_MSG	"Invalid content of the file"
# define EMACROS_MSG	"Error in macro settings"

#endif