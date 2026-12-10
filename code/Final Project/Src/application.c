/*
 * application.c
 *
 *  Created on: Oct 20, 2020
 *      Author: max
 */

#include <I2CMem.h>
#include <I2CTestCase.h>
#include "main.h"
#include "cmsis_os2.h"
#include "io.h"

void StartDefaultTask( void *argument ) {
	while( 1 ) {
		if( getSwitch0() ) { // Blink LEDs for StartDefaultTask correct entry point
			while( getSwitch0() ) {

				led0( OFF );
				led1( ON );
				led2( OFF );
				led3( ON );
				osDelay( 500 );
				led0( ON );
				led1( OFF );
				led2( ON );
				led3( OFF );
				osDelay( 500 );

			}

		 } else if( getSwitch1() ) { // Start the test sequence with the defined test functions

			while( getSwitch1() ) {

				memInit();
				led0( OFF );
				led1( OFF );
				led2( OFF );
				led3( OFF );

				if ( testCase0() )
					led0( ON );
				osDelay( 1000 );

				if ( testCase1() )
					led1( ON );
				osDelay( 1000 );

				if ( testCase2() )
					led2( ON );
				osDelay( 1000 );

				if ( testCase3() )
					led3( ON );
				osDelay( 1000 );

			}
		}
	}
}

