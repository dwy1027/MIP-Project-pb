/*
 * Copyright 2016-2026 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file    MCXA153_Project.c
 * @brief   Application entry point.
 */
#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
#include "fsl_ctimer.h"
/* TODO: insert other include files here. */

/* TODO: insert other definitions and declarations here. */
#define CTIMER          CTIMER1         /* Timer 1 */
#define CTIMER_MAT_OUT  kCTIMER_Match_2 /* Match output 2 */
#define CTIMER_CLK_FREQ CLOCK_GetCTimerClkFreq(1U)


#define HCSR04_TRIGGER_GPIO BOARD_BOARD_HCSR04_TRIGGER_GPIO
#define HCSR04_TRIGGER_PIN BOARD_BOARD_HCSR04_TRIGGER_PIN
#define HCSR04_ECHO_GPIO BOARD_BOARD_HCSR04_ECHO_GPIO
#define HCSR04_ECHO_PIN BOARD_BOARD_HCSR04_ECHO_PIN

volatile static bool runing_ping = false;
volatile static float start_t = 0 ;	//HC-SR04 echo start time
volatile static float end_t = 0 ;	//HC-SR04 echo end time
volatile static float distance = 0;	//Distance OBJECT <--> HC-SR04
volatile static float timeout = 0;	//Ping timeout

/*Delay Functions*/
static void delay_us(uint32_t us)
{
    SDK_DelayAtLeastUs(us, CLOCK_GetCoreSysClkFreq());
}

static void delay_ms(uint32_t ms)
{
    while (ms--)
    {
        delay_us(1000U);
    }
}

/*
 * @brief   Triggering a ping.
 */
static void HCSR04_SendTrigger(void)
{
    GPIO_PinWrite(HCSR04_TRIGGER_GPIO, HCSR04_TRIGGER_PIN, 0U);
    delay_us(2U);

    GPIO_PinWrite( HCSR04_TRIGGER_GPIO, HCSR04_TRIGGER_PIN, 1U);
    delay_us(10U);

    GPIO_PinWrite( HCSR04_TRIGGER_GPIO, HCSR04_TRIGGER_PIN, 0U);

    runing_ping = true;
}


/*
 * @brief   Interruption handler for echo response.
 */
void HCSR04_IRQ_HANDLER(void) //Interrupción del Echo para medir la distancia
{
#if (defined(FSL_FEATURE_PORT_HAS_NO_INTERRUPT) && FSL_FEATURE_PORT_HAS_NO_INTERRUPT) || \
    (!defined(FSL_FEATURE_SOC_PORT_COUNT))
    /* Clear external interrupt flag. */
    GPIO_GpioClearInterruptFlags(BOARD_BOARD_HCSR04_ECHO_GPIO, 1U << BOARD_BOARD_HCSR04_ECHO_PIN);
#else
    /* Clear external interrupt flag. */
    GPIO_PortClearInterruptFlags(BOARD_BOARD_HCSR04_ECHO_GPIO, 1U << BOARD_BOARD_HCSR04_ECHO_PIN);
#endif
    /* Change state of button. */
    end_t = CTIMER_GetTimerCountValue(CTIMER);
    runing_ping = false;
    SDK_ISR_EXIT_BARRIER;
}


/*
 * @brief   Application entry point.
 */
int main(void) {

	/* Variables for Timer*/
	ctimer_config_t config;
	ctimer_match_config_t matchConfig;

    /* Init board hardware. */
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();
#ifndef BOARD_INIT_DEBUG_CONSOLE_PERIPHERAL
    /* Init FSL debug console. */
    BOARD_InitDebugConsole();
#endif
    //Timer init

    /* TODO: add code for timer config */
    CTIMER_GetDefaultConfig(&config);

    CTIMER_Init(CTIMER, &config);
    matchConfig.enableCounterReset = true;
    matchConfig.enableCounterStop  = false;
    matchConfig.matchValue         = timeout;
    matchConfig.outControl         = kCTIMER_Output_Toggle;
    matchConfig.outPinInitState    = true;
    matchConfig.enableInterrupt    = false;
    CTIMER_SetupMatch(CTIMER, CTIMER_MAT_OUT, &matchConfig);


    float threshold = 15;
    /* Enter an infinite loop*/
    while(1) {
        //Ping check state
          if(!runing_ping){
        	/* TODO: add code to ping*/
        	  HCSR04_SendTrigger();
          }
          printf("Distance: %d \n", distance);
          if(distance < threshold){
          	/*Enter the routine
          	 * 1) Open the bin
          	 * 2) Wait until distance > threshold (professor sugestion)
          	 * 3) Close the bin
        	 */

        	 /* TODO: code for routine */
          }
          delay_ms(1);
    }
    return 0 ;
}
