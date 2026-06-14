################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../stm32-lcd-lib-main/Src/lcd.c 

OBJS += \
./stm32-lcd-lib-main/Src/lcd.o 

C_DEPS += \
./stm32-lcd-lib-main/Src/lcd.d 


# Each subdirectory must supply rules for building sources it contributes
stm32-lcd-lib-main/Src/%.o stm32-lcd-lib-main/Src/%.su stm32-lcd-lib-main/Src/%.cyclo: ../stm32-lcd-lib-main/Src/%.c stm32-lcd-lib-main/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m0plus -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32G031xx -c -I../Core/Inc -I../stm32-lcd-lib-main/Inc -I../stm32-lcd-lib-main/Src -I../Drivers/STM32G0xx_HAL_Driver/Inc -I../Drivers/STM32G0xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32G0xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-stm32-2d-lcd-2d-lib-2d-main-2f-Src

clean-stm32-2d-lcd-2d-lib-2d-main-2f-Src:
	-$(RM) ./stm32-lcd-lib-main/Src/lcd.cyclo ./stm32-lcd-lib-main/Src/lcd.d ./stm32-lcd-lib-main/Src/lcd.o ./stm32-lcd-lib-main/Src/lcd.su

.PHONY: clean-stm32-2d-lcd-2d-lib-2d-main-2f-Src

