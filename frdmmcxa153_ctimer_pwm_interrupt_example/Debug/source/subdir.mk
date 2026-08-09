################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../source/semihost_hardfault.c \
../source/simple_pwm_interrupt.c 

C_DEPS += \
./source/semihost_hardfault.d \
./source/simple_pwm_interrupt.d 

OBJS += \
./source/semihost_hardfault.o \
./source/simple_pwm_interrupt.o 


# Each subdirectory must supply rules for building sources it contributes
source/%.o: ../source/%.c source/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -std=gnu99 -D__REDLIB__ -DCPU_MCXA153VLH -DCPU_MCXA153VLH_cm33_nodsp -DMCUXPRESSO_SDK -DSDK_DEBUGCONSOLE=1 -DMCUX_META_BUILD -DMCXA153_SERIES -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/source" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/drivers" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/CMSIS" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/CMSIS/m-profile" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/device" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/device/periph" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/utilities" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/utilities/str" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/utilities/debug_console_lite" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/component/uart" -I"/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/board" -O0 -fno-common -g3 -gdwarf-4 -mcpu=cortex-m33+nodsp -c -ffunction-sections -fdata-sections -fno-builtin -imacros "/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/source/mcux_config.h" -imacros "/home/eusrig/Documents/MCUXpresso_25.6.136/workspace/frdmmcxa153_ctimer_pwm_interrupt_example/source/mcuxsdk_version.h" -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33+nodsp -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-source

clean-source:
	-$(RM) ./source/semihost_hardfault.d ./source/semihost_hardfault.o ./source/simple_pwm_interrupt.d ./source/simple_pwm_interrupt.o

.PHONY: clean-source

