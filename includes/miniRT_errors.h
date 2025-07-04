
#ifndef MINIRT_ERRORS_H
# define MINIRT_ERRORS_H

//	Unix error codes
# include <errno.h>
# define SUCCESS		0		/*	Suckseed					*/
# define E2SMALL 		41		/*	Argument list too short		*/

# define EMACROS		192		/*	Error in macro settings		*/

//	Error messages
# define E2SMALL_MSG	"Argument list too short"

# define EMACROS_MSG	"Error in macro settings"

#endif