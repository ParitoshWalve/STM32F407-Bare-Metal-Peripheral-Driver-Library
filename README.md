# STM32F407 Bare-Metal Peripheral Driver Library

A small register-level C driver library for common peripherals on the
STM32F407. It provides peripheral register definitions and driver APIs for
GPIO, I2C, SPI, and USART/UART.

## Features

- **GPIO:** pin configuration, input/output access, and EXTI interrupt handling.
- **I2C:** peripheral setup, blocking master transfers, interrupt-driven
  transfers, and event/error callbacks.
- **SPI:** peripheral setup, blocking and interrupt-driven transfers, status
  checks, and application callbacks.
- **USART/UART:** framing and baud-rate configuration, blocking and
  interrupt-driven transfers, and event/error callbacks.
- **MCU definitions:** STM32F407 register maps, peripheral addresses, clock and
  reset macros, IRQ numbers, and register bit positions.

## Project layout

```text
Inc/
  stm32f407xx.h
  stm32f407xx_gpio_drivers.h
  stm32f407xx_I2C_driver.h
  stm32f407xx_SPI_drivers.h
  stm32f407xx_USART_drivers.h
Src/
  stm32f407xx_gpio_drivers.c
  stm32f407xx_I2C_drivers.c
  stm32f407xx_SPI_drivers.c
  stm32f407xx_USART_drivers.c
```

## Integration

This repository contains the driver sources and headers; it does not currently
include a build system, startup code, linker script, board application, or test
suite.

1. Use an STM32F407 toolchain and provide the device startup and linker
   configuration for your board.
2. Add `Inc/` to the compiler's include search paths.
3. Compile the required driver `.c` files from `Src/` into your application.
4. Configure the system and APB clocks in your board/application startup before
   using peripherals that depend on those clocks.
5. For interrupt-driven APIs, enable the relevant NVIC interrupts, call the
   driver's IRQ handling function from the corresponding ISR, and provide
   application callback implementations where needed.

## GPIO example

This example configures PA5 as a push-pull output and sets it high:

```c
#include "stm32f407xx_gpio_drivers.h"

int main(void)
{
    GPIO_Handle_t gpio = {0};

    gpio.pGPIOx = GPIOA;
    gpio.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_5;
    gpio.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
    gpio.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_LOW;
    gpio.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    gpio.GPIO_PinConfig.GPIO_PinOtype = GPIO_OP_TYPE_PP;
    gpio.GPIO_PinConfig.GPIO_PinAltFunMode = 0;

    GPIO_Init(&gpio);
    GPIO_WriteToOutputPin(GPIOA, GPIO_PIN_NO_5, GPIO_PIN_SET);

    while (1) {
    }
}
```

## Current integration notes

- The SPI receive declaration in `stm32f407xx_SPI_drivers.h` does not match the
  function name and parameter type implemented in
  `stm32f407xx_SPI_drivers.c`. Resolve that interface mismatch before using the
  blocking SPI receive API.
- The USART header declares `USART_DeInit` and `USART_IRQInterruptConfig`, but
  the source does not provide definitions with those names; it defines
  `USART_IRQConfig` instead.
- The I2C and USART PLL-output clock helper functions currently return `0`.
  PLL-based peripheral clock calculations therefore need a working PLL clock
  implementation before relying on them.
