/*
 * Copyright (c) 2012-2014 Wind River Systems, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <zephyr/kernel.h> 
#include <zephyr/devicetree.h> 
#include <zephyr/drivers/gpio.h>
#include <autoconf.h>
int main(void)
{
 
	printf("Hello World! %s\n", CONFIG_BOARD_TARGET);
    int my_prop = 0 ; 
    my_prop = DT_PROP(DT_NODELABEL(my_label),my_property); 
    printk(" prop %d \r\n",my_prop);
    const struct gpio_dt_spec my_led = GPIO_DT_SPEC_GET(DT_NODELABEL(my_custom_led),gpios); 

    if (!gpio_is_ready_dt(&my_led)){ 
        printk(" error gpio driver is not ready \n") ;
        return -1 ; 
    }
    gpio_pin_configure_dt(&my_led,GPIO_OUTPUT_ACTIVE); 

    const struct gpio_dt_spec my_btn = GPIO_DT_SPEC_GET(DT_NODELABEL(my_custom_btn),gpios); 
     if (!gpio_is_ready_dt(&my_btn)){ 
        printk(" error gpio driver is not ready\n") ;
        return -1 ; 
    }
    gpio_pin_configure_dt(&my_led,GPIO_INPUT); 
    while(1){
        printf("running\n");
        if (gpio_pin_get_dt(&my_btn))
        {
            printk("btn prerssed\n");
        }
        else
        {
            printk("btn not pressed\n");
        }
        gpio_pin_toggle_dt(&my_led);
        k_msleep(1000);
    }

    return 0;
}