################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/stm32-lcd-lib-main/Src/lcd.c 

OBJS += \
./Core/stm32-lcd-lib-main/Src/lcd.o 

C_DEPS += \
./Core/stm32-lcd-lib-main/Src/lcd.d 


# Each subdirectory must supply rules for building sources it contributes
Core/stm32-lcd-lib-main/Src/%.o Core/stm32-lcd-lib-main/Src/%.su Core/stm32-lcd-lib-main/Src/%.cyclo: ../Core/stm32-lcd-lib-main/Src/%.c Core/stm32-lcd-lib-main/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m0plus -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32G031xx -c -I../Core/Inc -I../stm32-lcd-lib-main/Inc -I../stm32-lcd-lib-main/Src -I../Drivers/STM32G0xx_HAL_Driver/Inc -I../Drivers/STM32G0xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32G0xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-stm32-2d-lcd-2d-lib-2d-main-2f-Src

clean-Core-2f-stm32-2d-lcd-2d-lib-2d-main-2f-Src:
	-$(RM) ./Core/stm32-lcd-lib-main/Src/lcd.cyclo ./Core/stm32-lcd-lib-main/Src/lcd.d ./Core/stm32-lcd-lib-main/Src/lcd.o ./Core/stm32-lcd-lib-main/Src/lcd.su

.PHONY: clean-Core-2f-stm32-2d-lcd-2d-lib-2d-main-2f-Src

