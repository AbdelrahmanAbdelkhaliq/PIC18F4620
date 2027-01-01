/* 
 * File:   hal_gpio.c
 * Author: GoldeN
 *
 * Created on December 24, 2026, 7:08 AM
 */

#include "hal_gpio.h"

/** Register Arrays **/
volatile uint8 *tris_registers[]  = {&TRISA, &TRISB, &TRISC, &TRISD, &TRISE};   /* Direction Control */
volatile uint8 *lat_registers[]   = {&LATA, &LATB, &LATC, &LATD, &LATE};        /* Output Write */
volatile uint8 *port_registers[]  = {&PORTA, &PORTB, &PORTC, &PORTD, &PORTE};   /* Input Read */


/** Pin Functions Implementation **/
Std_ReturnType  gpio_pin_initialize(const pin_config_t* _pin_config) {
    Std_ReturnType LocalErrorStatus = E_OK;

    if(NULL == _pin_config)
    {
        LocalErrorStatus = E_NULL_PTR;
    }
    else
    {
        LocalErrorStatus &= gpio_pin_direction_initialize(_pin_config);
        LocalErrorStatus &= gpio_pin_write_logic(_pin_config, _pin_config->logic);
    }
    
    return LocalErrorStatus; 
}

Std_ReturnType  gpio_pin_direction_initialize(const pin_config_t* _pin_config) {
    Std_ReturnType LocalErrorStatus = E_OK;
    
    if(NULL == _pin_config)
    {
        LocalErrorStatus = E_NULL_PTR;
    }
    else if( (_pin_config->pin > (PORT_PIN_MAX_NUMBER - 1)) || (_pin_config->port > (PORT_MAX_NUMBER - 1)) )
    {
        LocalErrorStatus = E_NOT_OK;
    }
    else
    {
        switch(_pin_config->direction)
        {
            case GPIO_DIRECTION_OUTPUT: CLR_BIT(*tris_registers[_pin_config->port], _pin_config->pin); break;
            case GPIO_DIRECTION_INPUT:  CLR_BIT(*tris_registers[_pin_config->port], _pin_config->pin); break;
            default:                    LocalErrorStatus = E_NOT_OK; break;
        }
    }
        
    return LocalErrorStatus;
}

Std_ReturnType  gpio_pin_get_direction_status(const pin_config_t* _pin_config, direction_t * const _direction_status) {
    Std_ReturnType LocalErrorStatus = E_OK;
    
    if((NULL == _pin_config) || (NULL == _direction_status))
    {
        LocalErrorStatus = E_NULL_PTR;
    }
    else if( (_pin_config->pin > (PORT_PIN_MAX_NUMBER - 1)) || (_pin_config->port > (PORT_MAX_NUMBER - 1)) )
    {
        LocalErrorStatus = E_NOT_OK;
    }
    else
    {
        *_direction_status = GET_BIT(*tris_registers[_pin_config->port],_pin_config->pin);
    }
    
    return LocalErrorStatus;
}

Std_ReturnType  gpio_pin_write_logic(const pin_config_t* _pin_config, logic_t _logic) {
    Std_ReturnType LocalErrorStatus = E_OK;
    
    if(NULL == _pin_config)
    {
        LocalErrorStatus = E_NULL_PTR;
    }
    else if( (_pin_config->pin > (PORT_PIN_MAX_NUMBER - 1)) || (_pin_config->port > (PORT_MAX_NUMBER - 1)) )
    {
        LocalErrorStatus = E_NOT_OK;
    }
    else
    {
        switch(_logic)
        {
            case GPIO_LOW:  CLR_BIT(*lat_registers[_pin_config->port],_pin_config->pin); break;
            case GPIO_HIGH: SET_BIT(*lat_registers[_pin_config->port],_pin_config->pin); break;
            default:        LocalErrorStatus = E_NOT_OK; break;
        }

    }
    
    return LocalErrorStatus;
}

Std_ReturnType  gpio_pin_read_logic(const pin_config_t* _pin_config, logic_t * const _logic_status){
    Std_ReturnType LocalErrorStatus = E_OK;
    
    if((NULL == _pin_config) || (NULL == _logic_status))
    {
        LocalErrorStatus = E_NULL_PTR;
    }
    else if( (_pin_config->pin > (PORT_PIN_MAX_NUMBER - 1)) || (_pin_config->port > (PORT_MAX_NUMBER - 1)) )
    {
        LocalErrorStatus = E_NOT_OK;
    }
    else
    {
        *_logic_status = GET_BIT(*port_registers[_pin_config->port],_pin_config->pin);
    }
    
    return LocalErrorStatus;
}

Std_ReturnType  gpio_pin_toggle_logic(const pin_config_t* _pin_config){
    Std_ReturnType LocalErrorStatus = E_OK;
    
    if(NULL == _pin_config)
    {
        LocalErrorStatus = E_NULL_PTR;
    }
    else if( (_pin_config->pin > (PORT_PIN_MAX_NUMBER - 1)) || (_pin_config->port > (PORT_MAX_NUMBER - 1)) )
    {
        LocalErrorStatus = E_NOT_OK;
    }
    else
    {
        TOGGLE_BIT(*lat_registers[_pin_config->port],_pin_config->pin);
    }
    
    return LocalErrorStatus;
}

/** Port Functions Implementation **/
Std_ReturnType  gpio_port_direction_initialize(port_index_t _port_index, uint8 _direction){
    Std_ReturnType LocalErrorStatus = E_OK;
    
    if(_port_index > (PORT_MAX_NUMBER - 1))
    {
        LocalErrorStatus = E_NOT_OK;
    }
    else
    {
        *tris_registers[_port_index] = _direction;
    }
        
    return LocalErrorStatus;
}

Std_ReturnType  gpio_port_get_direction_status(port_index_t _port_index, uint8 * const _direction_status){
    Std_ReturnType LocalErrorStatus = E_OK;
    
    if(NULL == _direction_status)
    {
        LocalErrorStatus = E_NULL_PTR;
    }
    else if(_port_index > PORT_MAX_NUMBER - 1)
    {
        LocalErrorStatus = E_NOT_OK;
    }
    else
    {
        *_direction_status = *tris_registers[_port_index];
    }
    
    return LocalErrorStatus;
}

Std_ReturnType  gpio_port_write_logic(port_index_t _port_index, uint8 _logic){
    Std_ReturnType LocalErrorStatus = E_OK;
    
    if(_port_index > PORT_MAX_NUMBER - 1)
    {
        LocalErrorStatus = E_NOT_OK;
    }
    else
    {
        *lat_registers[_port_index] = _logic;
    }
    
    return LocalErrorStatus;
}

Std_ReturnType  gpio_port_read_logic(port_index_t _port_index, uint8 * const _logic_status){
    Std_ReturnType LocalErrorStatus = E_OK;
    
    if(NULL == _logic_status)
    {
        LocalErrorStatus = E_NULL_PTR;
    }
    else if(_port_index > PORT_MAX_NUMBER - 1)
    {
        LocalErrorStatus = E_NOT_OK;
    }
    else
    {
        *_logic_status = *port_registers[_port_index];
    }
    
    return LocalErrorStatus;
}

Std_ReturnType  gpio_port_toggle_logic(port_index_t _port_index){
    Std_ReturnType LocalErrorStatus = E_OK;
    
    if(_port_index > PORT_MAX_NUMBER - 1)
    {
        LocalErrorStatus = E_NOT_OK;
    }
    else
    {
        *lat_registers[_port_index] = ~(*lat_registers[_port_index]);
    }
    
    return LocalErrorStatus;
}
