#include <xc.h>
#include <stdint.h>
#include "application.h"

pin_config_t led_1 = {
    .port       = PORTC_INDEX,
    .pin        = GPIO_PIN0,
    .direction  = GPIO_DIRECTION_OUTPUT,
    .logic      = GPIO_LOW,
};

pin_config_t led_2 = {
    .port       = PORTC_INDEX,
    .pin        = GPIO_PIN1,
    .direction  = GPIO_DIRECTION_OUTPUT,
    .logic      = GPIO_LOW,
};

Std_ReturnType Return = E_NOT_OK;

int main(void) {
    
    Return = Application_Initialize();
    
    while (1) {
        (void)Application_LedControl();
    }

    return (EXIT_SUCCESS);
}

Std_ReturnType Application_Initialize(void) {
    Std_ReturnType LocalStdReturn = E_OK;
    
    LocalStdReturn &= gpio_pin_direction_initialize(&led_1);
    LocalStdReturn &= gpio_pin_direction_initialize(&led_2);

    return LocalStdReturn;
}

Std_ReturnType Application_LedControl(void) {
    Std_ReturnType LocalStdReturn = E_OK;
    
    __delay_ms(500);
    LocalStdReturn &= gpio_pin_toggle_logic(&led_1);
    LocalStdReturn &= gpio_pin_toggle_logic(&led_2);
    __delay_ms(500);
    
    return LocalStdReturn;
}