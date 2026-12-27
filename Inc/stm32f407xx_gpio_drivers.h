/*
 * stm32f407xx_gpio_drivers.h
 *
 *  Created on: 02-Nov-2026
 *      Author: 91935
 */


//Peripheral Driver Specific Header File           Peripheral Driver Specific Header File


#ifndef INC_STM32F407XX_GPIO_DRIVERS_H_
#define INC_STM32F407XX_GPIO_DRIVERS_H_

#include "stm32f407xx.h"


/**
 * @brief Configuration settings for a GPIO pin.
 */
typedef struct{
	uint32_t GPIO_PinNumber;		 /*!<GPIO_PIN_NO_0 through GPIO_PIN_NO_15*/
	uint32_t GPIO_PinMode;  		 /*!<GPIO_MODE_* selection*/
	uint32_t GPIO_PinSpeed;			 /*!<GPIO_SPEED_* selection*/
	uint32_t GPIO_PinPuPdControl;	 /*!<GPIO_NO_PUPD, GPIO_PIN_PU, or GPIO_PIN_PD*/
	uint32_t GPIO_PinOtype;			 /*!<GPIO_OP_TYPE_PP or GPIO_OP_TYPE_OD*/
	uint32_t GPIO_PinAltFunMode;	 /*!<Alternate function number AF0 through AF15*/

}GPIO_PinConfig_t;

/**
 * @brief GPIO peripheral handle and selected pin configuration.
 */
typedef struct{
	GPIO_REGDEF *pGPIOx;
	GPIO_PinConfig_t GPIO_PinConfig;
}GPIO_Handle_t;


/*
 * @brief GPIO pin numbers.
 */
#define GPIO_PIN_NO_0			0
#define GPIO_PIN_NO_1			1
#define GPIO_PIN_NO_2			2
#define GPIO_PIN_NO_3			3
#define GPIO_PIN_NO_4			4
#define GPIO_PIN_NO_5			5
#define GPIO_PIN_NO_6			6
#define GPIO_PIN_NO_7			7
#define GPIO_PIN_NO_8			8
#define GPIO_PIN_NO_9			9
#define GPIO_PIN_NO_10			10
#define GPIO_PIN_NO_11			11
#define GPIO_PIN_NO_12			12
#define GPIO_PIN_NO_13			13
#define GPIO_PIN_NO_14			14
#define GPIO_PIN_NO_15			15


/*
 * @brief GPIO pin operating modes, including external-interrupt trigger modes.
 */
// GPIO MODE Register  (INITILIZE)
#define GPIO_MODE_IN  			0
#define GPIO_MODE_OUT  			1
#define GPIO_MODE_ALTFN  		2
#define GPIO_MODE_ANALOG 		3
#define GPIO_MODE_IT_FT 		4				//INPUT Falling Edge
#define GPIO_MODE_IT_RT			5				//Input Rising Edge
#define GPIO_MODE_IT_RFT		6				//INput Rising Falling edge


/*
 * @brief GPIO output driver types.
 */
//GPIO PORT OUTPUT TYPES
#define GPIO_OP_TYPE_PP  	0
#define GPIO_OP_TYPE_OD     1


/*
 * @brief GPIO output speed selections.
 */
//GPIO POSSIBALE OUTPUT SPEED
#define GPIO_SPEED_LOW		0
#define GPIO_SPEED_MEDIUM	1
#define GPIO_SPEED_FAST		2
#define GPIO_SPEED_HIGH		3

/*
 *
 *
 *
 *
 * @brief GPIO pull-up/pull-down selections.
 */
//GPIO PIN pull up pull down configuration
#define GPIO_NO_PUPD 		0
#define GPIO_PIN_PU			1
#define GPIO_PIN_PD			2










/**********************************************************************
*                    APIs Supported by this drivers
*
**********************************************************************/



/**************Clock API***************Clock API*********************/

/**
 * @brief Enables or disables the clock for a GPIO port.
 * @pGPIOx[in]			Base address of the GPIO peripheral
 * @EnorDi[in]			ENABLE to enable, DISABLE to disable
 * @return				None
 */
void GPIO_PeriClockControl(GPIO_REGDEF *pGPIOx,uint32_t EnorDi);






/**************Ini, DeIni API***************Ini, DeIniClock API*********************/

/**
 * @brief Configures the selected GPIO pin using the handle settings.
 * @pGPIOHandle[in]		Pointer to the GPIO handle and pin configuration
 * @return				None
 */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);

/**
 * @brief Resets a GPIO port's registers.
 * @pGPIOx[in]			Base address of the GPIO peripheral
 * @return				None
 */
void GPIO_DeInit(GPIO_REGDEF *pGPIOx);





/**************I/O API***************I/O API*********************/
/**
 * @brief Reads the input value of a GPIO pin.
 * @pGPIOx[in]			Base address of the GPIO peripheral
 * @PinNumber[in]		GPIO pin number to read
 * @return				Pin value (0 or 1)
 */
uint8_t GPIO_ReadFromInputPin(GPIO_REGDEF *pGPIOx, uint8_t PinNumber);

/**
 * @brief Reads the input value of a GPIO port.
 * @pGPIOx[in]			Base address of the GPIO peripheral
 * @return				16-bit input port value
 */
uint16_t GPIO_ReadFromInputPort(GPIO_REGDEF *pGPIOx);

/**
 * @brief Writes a value to a GPIO pin.
 * @pGPIOx[in]			Base address of the GPIO peripheral
 * @PinNumber[in]		GPIO pin number to write
 * @Value[in]			GPIO_PIN_SET or GPIO_PIN_RESET
 * @return				None
 */
void GPIO_WriteToOutputPin(GPIO_REGDEF *pGPIOx,uint8_t PinNumber,uint8_t Value);

/**
 * @brief Writes a value to a GPIO port.
 * @pGPIOx[in]			Base address of the GPIO peripheral
 * @Value[in]			16-bit value to write to the port
 * @return				None
 */
void GPIO_WriteToOutputPort(GPIO_REGDEF *pGPIOx,uint16_t Value);

/**
 * @brief Toggles the output value of a GPIO pin.
 * @pGPIOx[in]			Base address of the GPIO peripheral
 * @PinNumber[in]		GPIO pin number to toggle
 * @return				None
 */
void GPIO_ToggleOutputPin(GPIO_REGDEF *pGPIOx,uint8_t PinNumber);



/**************IRQ API***************IRQ API*********************/

/**
 * @brief Enables or disables an IRQ in the NVIC.
 * @IRQNumber[in]		IRQ number to configure
 * @EnorDi[in]			ENABLE to enable, DISABLE to disable
 * @return				None
 */
void GPIO_IRQConfig(uint8_t IRQNumber,uint8_t EnorDi);

/**
 * @brief Sets the priority of an IRQ in the NVIC.
 * @IRQNumber[in]		IRQ number to configure
 * @IRQPriority[in]		Priority value to assign
 * @return				None
 */
void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);

/**
 * @brief Clears a pending EXTI interrupt for a GPIO pin.
 * @PinNumber[in]		GPIO pin number whose interrupt is handled
 * @return				None
 */
void GPIO_IRQHandling(uint8_t PinNumber);


#endif /* INC_STM32F407XX_GPIO_DRIVERS_H_ */
