/*
 * I2CMem.h
 *
 *  Created on: Jun 3rd, 2026
 *      Author: Matteo Canestri
 */

#ifndef I2C_MEM_H
#define I2C_MEM_H

#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_i2c.h"

int memInit(void);

int memRead(uint16_t memAddress, uint8_t *data);
int memWrite(uint16_t memAddress, uint8_t data);

#endif

