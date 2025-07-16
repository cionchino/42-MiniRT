
#ifndef MINIRT_ERRORS_H
# define MINIRT_ERRORS_H

//	Unix error codes
# include <errno.h>
# define SUCCESS		0		/*	Suckseed					*/
# define E2SMALL 		41		/*	Argument list too short		*/
# define EEMPTYF		58		/*	Empty file					*/
# define EINVALF		134		/*	Invalid file				*/

# define ECOLORS		135		/*	Invalid Content of the file	*/  // color
# define EDIAMET		136		/*	Invalid Content of the file	*/	// diameter
# define ECENTER		137		/*	Invalid Content of the file	*/	// center
# define ECOORDI		138		/*	Invalid Content of the file	*/	// coordinates
# define ENORMAL		139		/*	Invalid Content of the file	*/	// not normalized
# define ENOTEXI		140		/*	Invalid Content of the file	*/	// not existing type
# define ERATIO			141		/*	Invalid Content of the file	*/	// ratio
# define EFOV			142		/*	Invalid Content of the file	*/  // fov
# define EBRIGHT		143		/*	Invalid Content of the file	*/  // brightness
# define EINVAFF		144		/*	Invalid Content of the file	*/  // invalid file




# define EMACROS		192		/*	Error in macro settings		*/


//	Error messages
# define E2SMALL_MSG	"Argument list too short"
# define EEMPTYF_MSG	"Input file is empty"
# define EINVALF_MSG	"Invalid input file"
# define EINVAFF_MSG	"Invalid content of the file"
# define EMACROS_MSG	"Error in macro settings"

//--------------------------------------------------

#endif