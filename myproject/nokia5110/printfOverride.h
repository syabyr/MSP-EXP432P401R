/*
 * printfOverride.h
 *
 *  Created on: Nov 4, 2017
 *      Author: mybays
 */

#ifndef PRINTFOVERRIDE_H_
#define PRINTFOVERRIDE_H_

/* Standard Includes */
#include <stdio.h>
#include <string.h>

/* DriverLib Includes */
#include <ti/devices/msp432p4xx/driverlib/driverlib.h>



int _write(int fd, char * str, int len);
void UartInit();
void EUSCIA0_IRQHandler(void);
void TestPrintf();

#endif /* PRINTFOVERRIDE_H_ */
