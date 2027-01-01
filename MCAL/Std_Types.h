/* 
 * File:   Std_Types.h
 * Author: GoldeN
 *
 * Created on December 25, 2026, 8:43 AM
 */

#ifndef STD_TYPES_H
#define	STD_TYPES_H

/** @section: Includes **/
#include "compiler.h"
#include "std_libraries.h"

/** @section: Macro Functions Declaration **/


/** @section: User Defined Data Types Declaration **/
typedef unsigned char   uint8;
typedef unsigned short  uint16;
typedef unsigned int    uint32;
typedef signed char     sint8;
typedef signed short    sint16;
typedef signed int      sint32;

typedef uint8           Std_ReturnType;      

/** @section: Macro Declarations **/
#define STD_HIGH        (0x01U)
#define STD_LOW         (0x00U)

#define STD_ON          (0x01U)
#define STD_OFF         (0x00U)

#define STD_ACTIVE      (0x01U)
#define STD_IDLE        (0x00U)

#define CONFIG_ENABLE   (0x01U)
#define CONFIG_DISABLE  (0x0U)

#define E_NULL_PTR      ((Std_ReturnType)0x02)
#define E_OK            ((Std_ReturnType)0x01)
#define E_NOT_OK        ((Std_ReturnType)0x00)

/** @section: Function Prototypes **/

#endif	/* STD_TYPES_H */

