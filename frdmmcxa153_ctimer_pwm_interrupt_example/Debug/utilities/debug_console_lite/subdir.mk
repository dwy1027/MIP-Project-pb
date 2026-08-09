################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../utilities/debug_console_lite/fsl_debug_console.c 

C_DEPS += \
./utilities/debug_console_lite/fsl_debug_console.d 

OBJS += \
./utilities/debug_console_lite/fsl_debug_console.o 


# Each subdirectory must supply rules for building sources it contributes
utilities/debug_console_lite/%.o: ../utilities/debug_console_lite/%.c utilities/debug_console_lite/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -std=gnu99 -D__REDLIB__ -DCPU_MCXA153VLH -DCPU_MCXA153VLH_cm33_nodsp -DMCUXPRESSO_SDK -DSDK_DEBUGCONSOLE=1 -DMCUX_META_BUILD -DMCXA153_SERIES -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/source" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/drivers" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/CMSIS" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/CMSIS/m-profile" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/device" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/device/periph" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/utilities" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/utilities/str" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/utilities/debug_console_lite" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/component/uart" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/board" -O0 -fno-common -g3 -gdwarf-4 -mcpu=cortex-m33+nodsp -c -ffunction-sections -fdata-sections -fno-builtin -imacros "/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/source/mcux_config.h" -imacros "/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/source/mcuxsdk_version.h" -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33+nodsp -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-utilities-2f-debug_console_lite

clean-utilities-2f-debug_console_lite:
	-$(RM) ./utilities/debug_console_lite/fsl_debug_console.d ./utilities/debug_console_lite/fsl_debug_console.o

.PHONY: clean-utilities-2f-debug_console_lite

