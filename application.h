/* 
 * File:   application.h
 * Author: GoldeN
 *
 * Created on December 25, 2026, 8:54 AM
 */

#ifndef APPLICATION_H
#define	APPLICATION_H

/** @section: Includes **/
#include "ECU/LED/ecu_led.h"


/** @section: Macro Declarations **/
#define _XTAL_FREQ      8000000UL

/** @section: Macro Functions Declaration **/


/** @section: User Defined Data Types Declaration **/


/** @section: Function Prototypes **/
Std_ReturnType Application_Initialize(void);

Std_ReturnType Application_LedControl(void);

#endif	/* APPLICATION_H */

