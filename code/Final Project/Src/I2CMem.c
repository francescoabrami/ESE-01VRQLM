/*
 * I2CMem.c
 *
 *  Created on: June 4th, 2026
 *      Author: Matteo Canestri
 */

/** EXPLANATION OF THE DEVICE ADDRESSING:

Based on page 13, section 4.5, of the manual and on the given instructions
this is how the device addressing must be done. (b7 = MSB, b0 = LSB). Sent from M to L.

b7 = 1
b6 = 0
b5 = 1
b4 = 0
b3 = PIN E2 - In our case is SOLDERED TO Vcc, so logical state 1 (compared for device addressing response)
b2 = PIN E1 - In our case is SOLDERED TO Vcc, so logical state 1 (compared for device addressing response)
b1 = A16 - This is the 17th bit of addressing it is the MSB in the address - split the memory logically in two parts
b0 = R !W - 0 for READ and 1 for WRITE

Note that to safe a 3rd address strobe for just 1 bit they removed (just in the addressing 8 bits of I2C)
one E pin (E0) to use it for this custom addressing way.


The binary is written from b7 to b0 for each one:
The bits b7 to b2 are constant.

Note that by using the HAL library we need to pass the 7-but version of the device address and the shift left to make room for
the RW bit is done by the library itself, so we just need to pass the 7-bit version of the address.

*/

#include <I2CMem.h>
#include "main.h"
#include "cmsis_os2.h"

#define DEV_ADDRESS_7_BIT 0x56                  // 7-bit address without the RW bit         "0101 0110"
#define DEV_ADDRESS (DEV_ADDRESS_7_BIT << 1)	// Shift left to make room for the RW bit   "1010 1100"

extern I2C_HandleTypeDef hi2c3;

HAL_StatusTypeDef I2CmemStatus;

/** @brief  The functions initialize the I2C memory interface
 *  @param  None
 *  @retval 0 on success, -1 on failure
 */

int memInit(void) {
    I2CmemStatus = HAL_I2C_Init(&hi2c3);        // Initialize the I2C3 peripheral
    return (I2CmemStatus == HAL_OK) ? 0 : -1;   // Return 0 on success, -1 on failure
}

/** @brief  Read data from I2C memory in blocking mode
 *  @param  memAddress: Memory address to read from
 *  @param  data: Pointer to the buffer where the read data will be stored
 *  @retval 0 on success, -1 on failure
 */

int memRead(uint16_t memAddress, uint8_t *data) {

    I2CmemStatus = HAL_I2C_Mem_Read(&hi2c3, 
    									DEV_ADDRESS,
                                    	memAddress,
                                    	I2C_MEMADD_SIZE_16BIT,
                                    	data,
                                        1,
                                        HAL_MAX_DELAY);
    osDelay(5);                                   
    return (I2CmemStatus == HAL_OK) ? 0 : -1; // Return 0 on success, -1 on failure
}

/** @brief  Write data to I2C memory using the blocking mode 
 *  @param  memAddress: Memory address to write to
 *  @param  data: Data containing the data to write
 *  @retval 0 on success, -1 on failure
 */

int memWrite(uint16_t memAddress, uint8_t data) {

    I2CmemStatus = HAL_I2C_Mem_Write(&hi2c3, 
                                         DEV_ADDRESS,
                                         memAddress,
                                         I2C_MEMADD_SIZE_16BIT,
                                         &data,
                                         1,
                                         HAL_MAX_DELAY);
    osDelay(5);
    return (I2CmemStatus == HAL_OK) ? 0 : -1; // Return 0 on success, -1 on failure 

}
