/*
 * Copyright 2016-2026 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file    MCXA153_Project.c
 * @brief   HC-SR04 distance measurement on FRDM-MCXA153.
 */
#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
#include "fsl_clock.h"
#include "fsl_ctimer.h"
#include "fsl_gpio.h"

#define CTIMER          CTIMER1         /* Timer 1 */
#define CTIMER_MAT_OUT  kCTIMER_Match_2 /* Match output 2 */
#define CTIMER_CLK_FREQ CLOCK_GetCTimerClkFreq(1U)

#define HCSR04_TRIGGER_GPIO BOARD_BOARD_HCSR04_TRIGGER_GPIO
#define HCSR04_TRIGGER_PIN  BOARD_BOARD_HCSR04_TRIGGER_PIN
#define HCSR04_ECHO_GPIO    BOARD_BOARD_HCSR04_ECHO_GPIO
#define HCSR04_ECHO_PIN     BOARD_BOARD_HCSR04_ECHO_PIN

/* HC-SR04: echo timeout is about 38 ms when no object is in range. */
#define HCSR04_TIMEOUT_US 38000U
/* HC-SR04 needs at least 60 ms between trigger pulses. */
#define HCSR04_CYCLE_MS   60U
/* Speed of sound used for the conversion, in cm/s. */
#define SOUND_SPEED_CM_PER_S 34300.0f

static volatile bool running_ping = false;
static volatile bool echo_rising_seen = false;
static volatile bool measurement_done = false;
static volatile uint32_t start_ticks = 0U;
static volatile uint32_t end_ticks = 0U;
static volatile float distance = -1.0f; /* Distance object <-> HC-SR04, cm; < 0 means invalid */

/* Delay Functions */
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

static uint32_t us_to_timer_ticks(uint32_t us)
{
    uint32_t freq = CTIMER_CLK_FREQ;

    if (freq == 0U)
    {
        return us;
    }

    return (uint32_t)(((uint64_t)freq * (uint64_t)us) / 1000000ULL);
}

static float ticks_to_distance_cm(uint32_t ticks)
{
    uint32_t freq = CTIMER_CLK_FREQ;
    float pulse_s;

    if (freq == 0U)
    {
        return -1.0f;
    }

    pulse_s = (float)ticks / (float)freq;
    /* Sound travels to the object and back, so divide by 2. */
    return (pulse_s * SOUND_SPEED_CM_PER_S) / 2.0f;
}

/*
 * @brief   Triggering a ping.
 */
static void HCSR04_SendTrigger(void)
{
    GPIO_PinWrite(HCSR04_TRIGGER_GPIO, HCSR04_TRIGGER_PIN, 0U);
    delay_us(2U);

    GPIO_PinWrite(HCSR04_TRIGGER_GPIO, HCSR04_TRIGGER_PIN, 1U);
    delay_us(10U);

    GPIO_PinWrite(HCSR04_TRIGGER_GPIO, HCSR04_TRIGGER_PIN, 0U);

    echo_rising_seen = false;
    measurement_done = false;
    running_ping = true;

    CTIMER_Reset(CTIMER);
    CTIMER_StartTimer(CTIMER);
}

/*
 * @brief   GPIO2 interrupt: measure the HC-SR04 echo pulse width.
 */
void BOARD_HCSR04_IRQ_HANDLER(void)
{
    uint32_t now = CTIMER_GetTimerCountValue(CTIMER);

    GPIO_GpioClearInterruptFlags(BOARD_BOARD_HCSR04_ECHO_GPIO, 1U << BOARD_BOARD_HCSR04_ECHO_PIN);

    if (GPIO_PinRead(HCSR04_ECHO_GPIO, HCSR04_ECHO_PIN) != 0U)
    {
        start_ticks = now;
        echo_rising_seen = true;
    }
    else if (echo_rising_seen)
    {
        end_ticks = now;
        running_ping = false;
        measurement_done = true;
        echo_rising_seen = false;
    }

    SDK_ISR_EXIT_BARRIER;
}

/*
 * @brief   Application entry point.
 */
int main(void)
{
    ctimer_config_t config;
    ctimer_match_config_t matchConfig;
    float threshold = 15.0f;
    uint32_t timeout_ticks;
    uint32_t pulse_ticks;

    /* Init board hardware. */
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    /* Generated boot-clock hook is empty; apply the 12 MHz FRO configuration. */
    BOARD_BootClockFRO12M();
    BOARD_InitBootPeripherals();
#ifndef BOARD_INIT_DEBUG_CONSOLE_PERIPHERAL
    /* Init FSL debug console. */
    BOARD_InitDebugConsole();
#endif

    /* CTIMER1 functional clock is not attached by the generated clock config. */
    CLOCK_SetClockDiv(kCLOCK_DivCTIMER1, 1U);
    CLOCK_AttachClk(kFRO12M_to_CTIMER1);

    /* Pulse-width measurement needs both edges. pin_mux currently enables rising only. */
    GPIO_SetPinInterruptConfig(HCSR04_ECHO_GPIO, HCSR04_ECHO_PIN, kGPIO_InterruptEitherEdge);
    (void)EnableIRQ(BOARD_HCSR04_IRQ);

    CTIMER_GetDefaultConfig(&config);
    CTIMER_Init(CTIMER, &config);

    timeout_ticks = us_to_timer_ticks(HCSR04_TIMEOUT_US);
    matchConfig.enableCounterReset = false;
    matchConfig.enableCounterStop  = false;
    matchConfig.matchValue         = timeout_ticks;
    matchConfig.outControl         = kCTIMER_Output_NoAction;
    matchConfig.outPinInitState    = false;
    matchConfig.enableInterrupt    = false;
    CTIMER_SetupMatch(CTIMER, CTIMER_MAT_OUT, &matchConfig);

    CTIMER_StartTimer(CTIMER);

    /* Enter an infinite loop */
    while (1)
    {
        if (!running_ping)
        {
            if (measurement_done)
            {
                pulse_ticks = (end_ticks >= start_ticks) ? (end_ticks - start_ticks) : 0U;
                distance = ticks_to_distance_cm(pulse_ticks);
                measurement_done = false;
            }

            if (distance < 0.0f)
            {
                printf("Distance: timeout\r\n");
            }
            else
            {
                /* Integer print: the MCUXpresso project is configured with PRINTF_FLOAT_ENABLE=0. */
                printf("Distance: %d cm\r\n", (int)(distance + 0.5f));
            }

            if ((distance >= 0.0f) && (distance < threshold))
            {
                /*
                 * Unfinished lid routine from the original sketch:
                 * 1) Open the bin
                 * 2) Wait until distance > threshold
                 * 3) Close the bin
                 * No lid actuator pin is configured in this project.
                 */
            }

            delay_ms(HCSR04_CYCLE_MS);
            HCSR04_SendTrigger();
        }
        else if (CTIMER_GetTimerCountValue(CTIMER) > timeout_ticks)
        {
            running_ping = false;
            measurement_done = false;
            echo_rising_seen = false;
            distance = -1.0f;
        }
    }

    return 0;
}
