/*
 * I2CtestCase.c
 *
 *  Created on: June 4th, 2026
 *      Author: Francesco Abrami
 */

#include "I2CTestCase.h"
#include "I2CMem.h"
#include "main.h"
#include "cmsis_os2.h"

/**
 * INFO:
 *The test cases proposed in this file are not able to test any particualar behavior since 
 implicit casting is done in the C code and the HAL API will avoid
 any of the other possible errors.
 */


 /**
  * @brief Test case 1 for I2C communication over the I2C memory device.
  This test case writes to two specific memory addresses and checks if the data matches the expected values.
  This is the easiest test case to implement and it is meant to check the basic functionality of the I2C communication and the memory device.
  * @return 0 if test passes, -1 if test fails
  */

int testCase0(void) {

    const uint16_t testAddress1 = 0x0001;
    const uint16_t testAddress2 = 0x0002;

    const uint8_t testData1 = 0x00;
    const uint8_t testData2 = 0xFF;

    uint8_t readData1;
    uint8_t readData2;

    memWrite(testAddress1, testData1);
    memWrite(testAddress2, testData2);

    memRead(testAddress1, &readData1);
    memRead(testAddress2, &readData2);

    return readData1 == testData1 && readData2 == testData2 ? 0 : -1;

}

/** @brief Test case 2 for I2C communication over the I2C memory device.
  This test case writes to a specific memory address and checks if the data matches the expected value.
  This test case is meant to check if the memory device can handle multiple writes to the same address
  and if it correctly updates the stored value.
  * @return 0 if test passes, -1 if test fails
  */

int testCase1(void) {

    const uint16_t testAddress1 = 0x0003;

    const uint8_t testData1 = 0xAA;
    const uint8_t testData2 = 0x55;

    uint8_t readData1;

    memWrite(testAddress1, testData1);
    memWrite(testAddress1, testData2);

    memRead(testAddress1, &readData1);

    return readData1 == testData2 ? 0 : -1;

}

/** @brief Test case 3 for I2C communication over the I2C memory device.
  This test case writes to a specific memory address and checks if the data matches the expected value.
  This test case is meant to check what happens when you write to boundary addresses.
  * @return 0 if test passes, -1 if test fails
  */

int testCase2(void) {

    const uint16_t testAddress1 = 0x0000;
    const uint16_t testAddress2 = 0xFFFF;
    const uint16_t testAddress3 = 0x0001;
    const uint32_t badAddress = 0xA0007;  
    const uint16_t addressRollOver = 0x0007;

    const uint8_t testData1 = 0x00;
    const uint8_t testData2 = 0xFF;
    const uint16_t badData = 0xFF00;
    const uint8_t rollOverData = 0x00;

    uint8_t readData1;
    uint8_t readData2;
    uint8_t readData3;
    uint8_t readData4;

    memWrite(testAddress1, testData1); // Writes (0x00) to the lowest valid address (0x0000)
    memWrite(testAddress2, testData2); // Writes (0xFF) to the highest valid address - half of the real memory size

    memWrite(badAddress,   testData1); // Writes (0x00) to an invalid address (0xA0007) - should be rolled over to HAL sends only LSB
    memWrite(testAddress3, badData);  // Writes (0xFF00) 32-bit to a valid address (0x0001) HAL should cut the data to 8-bit LSB

    memRead(testAddress1, &readData1); // Reads from the lowest valid address (0x0000) - should return 0x00
    memRead(testAddress2, &readData2); // Reads from the highest valid address (0xFFFF) - should return 0xFF
    memRead(badAddress,   &readData3); // Reads from the invalid address (0xA0007) - should return 0x00 as it should be rolled over to 0x0007
    memRead(testAddress3, &readData4); // Reads from the valid address (0x0001) - should return 0x00 as the data should be cut to 8-bit LSB

    return readData1 == testData1 && readData2 == testData2 && readData3 == testData1 && readData4 == rollOverData ? 0 : -1;

}

/** @brief Test case 4 for I2C communication over the I2C memory device.
  This test case writes to two valid memory addresses but on different pages.
  Note that the data written is different but the relative position to the page is the same.
  * @return 0 if test passes, -1 if test fails
  */

int testCase3(void) {

    const uint16_t testAddress1 = 0x00FF;
    const uint16_t testAddress2 = 0x0100;

    const uint8_t testData1 = 0x00;
    const uint8_t testData2 = 0xFF;

    uint8_t readData1;
    uint8_t readData2;

    return memWrite(testAddress1, testData1) == 0 && memWrite(testAddress2, testData2) == 0 &&
           memRead(testAddress1, &readData1) == testData1 && memRead(testAddress2, &readData2) == testData2 ? 0 : -1;
}