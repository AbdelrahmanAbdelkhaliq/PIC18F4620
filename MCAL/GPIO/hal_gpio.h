/* 
 * File:   hal_gpio.h
 * Author: GoldeN
 *
 * Created on December 24, 2026, 5:09 AM
 */

#ifndef HAL_GPIO_H
#define	HAL_GPIO_H

/** @section: Includes **/
#include <xc.h>
#include "../Std_Types.h"
#include "../device_config.h"

/** @section: Macro Declarations **/
#define BIT_MASK            ((uint8)1)
#define PORT_PIN_MAX_NUMBER (8U)
#define PORT_MAX_NUMBER     (5U)


/** @section: Macro Functions Declaration **/
#define HWREG8(_x)              (*((volatile uint8*)(_x)))

#define SET_BIT(_reg, _bit)     (_reg |= (BIT_MASK << _bit))
#define CLR_BIT(_reg, _bit)     (_reg &= ~(BIT_MASK << _bit))
#define GET_BIT(_reg, _bit)     (_reg &= ~(BIT_MASK << _bit))
#define TOGGLE_BIT(_reg, _bit)  ((_reg >> _bit) & BIT_MASK)


/** @section: User Defined Data Types Declaration **/
typedef enum{
    GPIO_LOW = 0,
    GPIO_HIGH,
} logic_t;

typedef enum{
    GPIO_DIRECTION_OUTPUT = 0,
    GPIO_DIRECTION_INPUT,
} direction_t;

typedef enum{
    GPIO_PIN0 = 0,
    GPIO_PIN1,
    GPIO_PIN2,
    GPIO_PIN3,
    GPIO_PIN4,
    GPIO_PIN5,
    GPIO_PIN6,
    GPIO_PIN7,
} pins_t;

typedef enum{
    PORTA_INDEX = 0,
    PORTB_INDEX,
    PORTC_INDEX,
    PORTD_INDEX,
    PORTE_INDEX,
} port_index_t;

typedef struct{
    uint8 port      : 3;    /* @ref: port_index_t */
    uint8 pin       : 3;    /* @ref: pins_t */
    uint8 direction : 1;    /* @ref: direction_t */
    uint8 logic     : 1;    /* @ref: logic_t */
} pin_config_t;


/** @section: Function Prototypes **/
Std_ReturnType  gpio_pin_initialize(const pin_config_t* _pin_config);
Std_ReturnType  gpio_pin_direction_initialize(const pin_config_t* _pin_config);
Std_ReturnType  gpio_pin_get_direction_status(const pin_config_t* _pin_config, direction_t * const _direction_status);
Std_ReturnType  gpio_pin_write_logic(const pin_config_t* _pin_config, logic_t _logic);
Std_ReturnType  gpio_pin_read_logic(const pin_config_t* _pin_config, logic_t * const _logic_status);
Std_ReturnType  gpio_pin_toggle_logic(const pin_config_t* _pin_config);


Std_ReturnType  gpio_port_direction_initialize(port_index_t _port_index, uint8 _direction);
Std_ReturnType  gpio_port_get_direction_status(port_index_t _port_index, uint8 * const _direction_status);
Std_ReturnType  gpio_port_write_logic(port_index_t _port_index, uint8 _logic);
Std_ReturnType  gpio_port_read_logic(port_index_t _port_index, uint8 * const _logic_status);
Std_ReturnType  gpio_port_toggle_logic(port_index_t _port_index);

#endif	/* HAL_GPIO_H */

