
#ifndef MINIRT_ERRORS_H
# define MINIRT_ERRORS_H

//	Unix error codes
# include <errno.h>
# define SUCCESS		0		/*	Suckseed					*/
# define E2SMALL 		41		/*	Argument list too short		*/
# define EEMPTYF		58		/*	Empty file					*/
# define EINVALF		134		/*	Invalid file				*/

# define ECOLORS		135		/*	Invalid Content of the file	*/  //colore
# define EDIAMET		136		/*	Invalid Content of the file	*/	//diametro
# define ECENTER		137		/*	Invalid Content of the file	*/	// centro
# define ECOORDI		138		/*	Invalid Content of the file	*/	// cordinate
# define ENORMAL		139		/*	Invalid Content of the file	*/	//normalizzato
# define ENOTEXI		140		/*	Invalid Content of the file	*/	//tipo inesistente
# define ERATIO			141		/*	Invalid Content of the file	*/	//ration
# define EFOV			142		/*	Invalid Content of the file	*/ // fov
# define EBRIGHT		143		/*	Invalid Content of the file	*/ // brightness
# define EINVAFF		144		/*	Invalid Content of the file	*/ // invalid file




# define EMACROS		192		/*	Error in macro settings		*/


//	Error messages
# define E2SMALL_MSG	"Argument list too short"
# define EEMPTYF_MSG	"Input file is empty"
# define EINVALF_MSG	"Invalid input file"
# define EINVAFF_MSG	"Invalid content of the file"
# define EMACROS_MSG	"Error in macro settings"

//--------------------------------------------------

#endif