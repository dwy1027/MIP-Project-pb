/*
 * Copyright (c) 2016, Freescale Semiconductor, Inc.
 * Copyright 2016-2020 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*******************************************************************************
 * Includes
 ******************************************************************************/

#include "fsl_debug_console.h"
#include "board.h"
#include "app.h"
#include "fsl_ctimer.h"
#include <stdio.h>

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Code
 ******************************************************************************/

/*!
 * @brief Main function
 */
int main(void)
{
    ctimer_config_t config;
    ctimer_match_config_t matchConfig;
    ctimer_match_config_t matchConfig2;

    /* Init hardware*/
    BOARD_InitHardware();

    PRINTF("MCUX SDK version: %s\r\n", MCUXSDK_VERSION_FULL_STR);

#if defined(BOARD_HAS_NO_CTIMER_OUTPUT_PIN_CONNECTED_TO_LED)
    LED_RED1_INIT(LOGIC_LED_OFF);
    LED_GREEN1_INIT(LOGIC_LED_OFF);
#endif

    PRINTF("CTimer match example to toggle the output on a match\r\n");
    PRINTF("CTIMER_CLK_FREQ: %u \n", CTIMER_CLK_FREQ);

    CTIMER_GetDefaultConfig(&config);

    CTIMER_Init(CTIMER, &config);

    //matchConfig (Red LED)
    matchConfig.enableCounterReset = true;
    matchConfig.enableCounterStop  = false;
    matchConfig.matchValue         = CTIMER_CLK_FREQ * 2;
    matchConfig.outControl         = kCTIMER_Output_Toggle;
    matchConfig.outPinInitState    = true;
    matchConfig.enableInterrupt    = false;
    CTIMER_SetupMatch(CTIMER, CTIMER_MAT_OUT, &matchConfig);

    //matchConfig2 (Green LED)
    matchConfig2.enableCounterReset = false;
    matchConfig2.enableCounterStop  = false;
    matchConfig2.matchValue         = CTIMER_CLK_FREQ;
    matchConfig2.outControl         = kCTIMER_Output_Toggle;
    matchConfig2.outPinInitState    = true;
    matchConfig2.enableInterrupt    = false;
    CTIMER_SetupMatch(CTIMER, CTIMER_MAT_OUT2, &matchConfig2);

    CTIMER_StartTimer(CTIMER);


    while (1)
    {
#if defined(BOARD_HAS_NO_CTIMER_OUTPUT_PIN_CONNECTED_TO_LED)
        /* No timer match output pin connected to a LED
         * toggle LED manually according to match status
         */

    	//Red LED match
        if (CTIMER_GetOutputMatchStatus(CTIMER, CTIMER_EMT_OUT))
        {
            LED_RED1_ON();
        }
        else
        {
            LED_RED1_OFF();
        }

        //Green LED match
        if (CTIMER_GetOutputMatchStatus(CTIMER, CTIMER_EMT_OUT2))
        {
        	LED_GREEN1_ON();
        }
        else
        {
            LED_GREEN1_OFF();
        }
#endif
    }
}
