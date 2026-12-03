################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/ACS712.c \
../Core/Src/Application.c \
../Core/Src/Cluch_Brake_Interface.c \
../Core/Src/ESP_BLE.c \
../Core/Src/Encoder_interface.c \
../Core/Src/HX_711.c \
../Core/Src/Modes.c \
../Core/Src/adc_user.c \
../Core/Src/main.c \
../Core/Src/pid.c \
../Core/Src/stm32f4xx_hal_msp.c \
../Core/Src/stm32f4xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_stm32f4xx.c \
../Core/Src/timer_user.c \
../Core/Src/uart_user.c 

OBJS += \
./Core/Src/ACS712.o \
./Core/Src/Application.o \
./Core/Src/Cluch_Brake_Interface.o \
./Core/Src/ESP_BLE.o \
./Core/Src/Encoder_interface.o \
./Core/Src/HX_711.o \
./Core/Src/Modes.o \
./Core/Src/adc_user.o \
./Core/Src/main.o \
./Core/Src/pid.o \
./Core/Src/stm32f4xx_hal_msp.o \
./Core/Src/stm32f4xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_stm32f4xx.o \
./Core/Src/timer_user.o \
./Core/Src/uart_user.o 

C_DEPS += \
./Core/Src/ACS712.d \
./Core/Src/Application.d \
./Core/Src/Cluch_Brake_Interface.d \
./Core/Src/ESP_BLE.d \
./Core/Src/Encoder_interface.d \
./Core/Src/HX_711.d \
./Core/Src/Modes.d \
./Core/Src/adc_user.d \
./Core/Src/main.d \
./Core/Src/pid.d \
./Core/Src/stm32f4xx_hal_msp.d \
./Core/Src/stm32f4xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_stm32f4xx.d \
./Core/Src/timer_user.d \
./Core/Src/uart_user.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F401xC -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -ftls-model=local-exec -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/ACS712.cyclo ./Core/Src/ACS712.d ./Core/Src/ACS712.o ./Core/Src/ACS712.su ./Core/Src/Application.cyclo ./Core/Src/Application.d ./Core/Src/Application.o ./Core/Src/Application.su ./Core/Src/Cluch_Brake_Interface.cyclo ./Core/Src/Cluch_Brake_Interface.d ./Core/Src/Cluch_Brake_Interface.o ./Core/Src/Cluch_Brake_Interface.su ./Core/Src/ESP_BLE.cyclo ./Core/Src/ESP_BLE.d ./Core/Src/ESP_BLE.o ./Core/Src/ESP_BLE.su ./Core/Src/Encoder_interface.cyclo ./Core/Src/Encoder_interface.d ./Core/Src/Encoder_interface.o ./Core/Src/Encoder_interface.su ./Core/Src/HX_711.cyclo ./Core/Src/HX_711.d ./Core/Src/HX_711.o ./Core/Src/HX_711.su ./Core/Src/Modes.cyclo ./Core/Src/Modes.d ./Core/Src/Modes.o ./Core/Src/Modes.su ./Core/Src/adc_user.cyclo ./Core/Src/adc_user.d ./Core/Src/adc_user.o ./Core/Src/adc_user.su ./Core/Src/main.cyclo ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/pid.cyclo ./Core/Src/pid.d ./Core/Src/pid.o ./Core/Src/pid.su ./Core/Src/stm32f4xx_hal_msp.cyclo ./Core/Src/stm32f4xx_hal_msp.d ./Core/Src/stm32f4xx_hal_msp.o ./Core/Src/stm32f4xx_hal_msp.su ./Core/Src/stm32f4xx_it.cyclo ./Core/Src/stm32f4xx_it.d ./Core/Src/stm32f4xx_it.o ./Core/Src/stm32f4xx_it.su ./Core/Src/syscalls.cyclo ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/sysmem.cyclo ./Core/Src/sysmem.d ./Core/Src/sysmem.o ./Core/Src/sysmem.su ./Core/Src/system_stm32f4xx.cyclo ./Core/Src/system_stm32f4xx.d ./Core/Src/system_stm32f4xx.o ./Core/Src/system_stm32f4xx.su ./Core/Src/timer_user.cyclo ./Core/Src/timer_user.d ./Core/Src/timer_user.o ./Core/Src/timer_user.su ./Core/Src/uart_user.cyclo ./Core/Src/uart_user.d ./Core/Src/uart_user.o ./Core/Src/uart_user.su

.PHONY: clean-Core-2f-Src

