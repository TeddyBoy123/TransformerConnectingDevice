#ifndef INC_LCD_CONFIG_H_
#define INC_LCD_CONFIG_H_


#include "main.h"



/* All LCD pins are on GPIOA */
#define GPIO_PORT GPIOA

/* Control pins */
#define E_Pin EN_Pin
#define RS_Pin RK_Pin
/* Data pins expected by lcd.c */
#define DATA5_Pin D4_Pin    // LCD D4
#define DATA6_Pin D5_Pin    // LCD D5
#define DATA7_Pin D6_Pin    // LCD D6
#define DATA8_Pin D7_Pin    // LCD D7

#endif /* INC_LCD_CONFIG_H_ */
