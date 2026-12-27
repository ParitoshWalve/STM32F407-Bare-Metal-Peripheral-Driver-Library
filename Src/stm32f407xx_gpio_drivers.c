




/*
 * stm32f407xx_gpio_drivers.c
 *
 *  Created on: 02-Nov-2026
 *      Author: Paritosh Walve
 */


/**********************************************************************
*                    APIs Supported by this drivers
*
**********************************************************************/


#include "stm32f407xx.h"
#include "stm32f407xx_gpio_drivers.h"





/**************Clock API***************Clock API*********************/


/*********************************************************************
 * @GPIO_PeriClockControl
 *
 * @This function enables or disables the peripheral clock for the given GPIO port.
 *
 * @pGPIOx[in]			Base address of the GPIO peripheral
 * @EnorDi[in]			ENABLE to enable the clock, DISABLE to disable it
 *
 *
 * @return				none
 *
 * @Note				none
 *
 *********************************************************************/

void GPIO_PeriClockControl(GPIO_REGDEF *pGPIOx,uint32_t EnorDi)
{
	if(EnorDi == ENABLE){

		if (pGPIOx == GPIOA)GPIOA_PCLK_EN();
		else if(pGPIOx==GPIOB)GPIOB_PCLK_EN();
		else if(pGPIOx==GPIOC)GPIOC_PCLK_EN();
		else if(pGPIOx==GPIOD)GPIOD_PCLK_EN();
		else if(pGPIOx==GPIOE)GPIOE_PCLK_EN();
		else if(pGPIOx==GPIOF)GPIOF_PCLK_EN();
		else if(pGPIOx==GPIOG)GPIOG_PCLK_EN();
		else if(pGPIOx==GPIOH)GPIOH_PCLK_EN();
		else if(pGPIOx==GPIOI)GPIOI_PCLK_EN();

	}
	else
	{

		if (pGPIOx == GPIOA)GPIOA_PCLK_DI();
		else if(pGPIOx==GPIOB)GPIOB_PCLK_DI();
		else if(pGPIOx==GPIOC)GPIOC_PCLK_DI();
		else if(pGPIOx==GPIOD)GPIOD_PCLK_DI();
		else if(pGPIOx==GPIOE)GPIOE_PCLK_DI();
		else if(pGPIOx==GPIOF)GPIOF_PCLK_DI();
		else if(pGPIOx==GPIOG)GPIOG_PCLK_DI();
		else if(pGPIOx==GPIOH)GPIOH_PCLK_DI();
		else if(pGPIOx==GPIOI)GPIOI_PCLK_DI();	}
}





/**************Ini, DeIni API***************Ini, DeIniClock API*********************/
/*********************************************************************
 * @GPIO_Init
 *
 * @This function configures the selected GPIO pin.
 *
 * @pGPIOHandle[in]		Pointer to the GPIO handle containing the port and pin configuration
 *
 * @return				none
 *
 * @Note				none
 *
 *********************************************************************/
void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
{
	uint32_t temp=0;
	GPIO_PeriClockControl(pGPIOHandle->pGPIOx,ENABLE);

	//Configuration mode
	if( pGPIOHandle->GPIO_PinConfig.GPIO_PinMode <=GPIO_MODE_ANALOG){
		temp=( pGPIOHandle->GPIO_PinConfig.GPIO_PinMode << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
		pGPIOHandle->pGPIOx->MODER &=~(0x3 << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
		pGPIOHandle->pGPIOx->MODER |=temp;

	}else{

		//1.Configure Edge Trigger

		if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode ==GPIO_MODE_IT_FT){
			//enable Falling edge trigger(based on pin no)Pin 1= Trig 1
			EXTI->EXTI_FTSR |= (1<<(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

			//disable Rising edge trigger (based in pin No)
			EXTI->EXTI_RTSR &=~(1<<(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

		}else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode==GPIO_MODE_IT_RT){

			//enable Rising edge trigger(based on pin no)Pin 1= Trig 1
			EXTI->EXTI_RTSR |= (1<<(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

			//disable Falling edge trigger (based in pin No)
			EXTI->EXTI_FTSR &=~(1<<(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

		}else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode==GPIO_MODE_IT_RFT){

			//enable Falling edge trigger(based on pin no)Pin 1= Trig 1
			EXTI->EXTI_FTSR |= (1<<(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

			//enable Rising edge trigger(based on pin no)Pin 1= Trig 1
			EXTI->EXTI_RTSR |= (1<<(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

		}



		//2.Configure GPIO Port selection from in SYSCFG_EXTICR

		uint8_t temp1= pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber /4;
		uint8_t temp2= pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber %4;

		uint8_t portcode= GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);
		SYSCFG_PCLK_EN();
		SYSCFG->SYSCFG_EXTICR[temp1] |= portcode << (4*temp2);


		//3.Enable the exti interrupt delivery using IMR
		EXTI->EXTI_IMR |= (1<<(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

	}

	temp=0;

	//Configuration Speed

	temp=(pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed << (2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR &=~ (0x3 << (2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR |=temp;
	temp=0;

	//Configure PUPD
	temp=(pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl << (2* pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->PUPDR &=~ (0x3 <<(2* pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->PUPDR |=temp;
	temp=0;

	//Configure output type
	temp=(pGPIOHandle->GPIO_PinConfig.GPIO_PinOtype <<(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OTYPER &=~(0x1 <<(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber) );
	pGPIOHandle->pGPIOx->OTYPER |=temp;

	temp=0;

	//Configure Alternate Function only if mode is ALT Function
	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode==GPIO_MODE_ALTFN){
		uint8_t temp1,temp2;
		temp1=pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber/8;
		temp2=pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber%8;
		pGPIOHandle->pGPIOx->AFRL[temp1] &=~ (0xF<< (4*temp2)) ;
		pGPIOHandle->pGPIOx->AFRL[temp1] |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode <<(4*temp2));

	}
}



/*********************************************************************
 * @GPIO_DeInit
 *
 * @This function resets the registers of the given GPIO port.
 *
 * @pGPIOx[in]			Base address of the GPIO peripheral
 *
 * @return				None
 *
 * @Note				None
 *
 *********************************************************************/
void GPIO_DeInit(GPIO_REGDEF *pGPIOx){
	if (pGPIOx == GPIOA)GPIOA_REG_RESET();
	else if(pGPIOx==GPIOB)GPIOB_REG_RESET();
	else if(pGPIOx==GPIOC)GPIOC_REG_RESET();
	else if(pGPIOx==GPIOD)GPIOD_REG_RESET();
	else if(pGPIOx==GPIOE)GPIOE_REG_RESET();
	else if(pGPIOx==GPIOF)GPIOF_REG_RESET();
	else if(pGPIOx==GPIOG)GPIOG_REG_RESET();
	else if(pGPIOx==GPIOH)GPIOH_REG_RESET();
	else if(pGPIOx==GPIOI)GPIOI_REG_RESET();
}





/**************I/O API***************I/O API*********************/
/**************I/O API***************I/O API*********************/
/**************I/O API***************I/O API*********************/


/*********************************************************************
 * @GPIO_ReadFromInputPin
 *
 * @This function reads the input value of the specified GPIO pin.
 *
 * @pGPIOx[in]			Base address of the GPIO peripheral
 * @PinNumber[in]		GPIO pin number to read
 *
 *
 * @return				The pin value (0 or 1)
 *
 * @Note				none
 *
 *********************************************************************/
uint8_t GPIO_ReadFromInputPin(GPIO_REGDEF *pGPIOx, uint8_t PinNumber){
	uint8_t val;
	val= (uint8_t)((pGPIOx->IDR >> PinNumber) & 0x00000001);
	return val;
}



/*********************************************************************
 * @GPIO_ReadFromInputPort
 *
 * @This function reads the input value of the specified GPIO port.
 *
 * @pGPIOx[in]			Base address of the GPIO peripheral
 *
 *
 * @return				The 16-bit input port value
 *
 * @Note				none
 *
 *********************************************************************/
uint16_t GPIO_ReadFromInputPort(GPIO_REGDEF *pGPIOx){
	uint16_t val;
	val= (uint16_t)(pGPIOx->IDR);
	return val;
}




/*********************************************************************
 * @GPIO_WriteToOutputPin
 *
 * @This function writes a value to the specified GPIO pin.
 *
 * @pGPIOx[in]			Base address of the GPIO peripheral
 * @PinNumber[in]		GPIO pin number to write
 * @Value[in]			GPIO_PIN_SET or GPIO_PIN_RESET
 *
 * @return				None
 *
 * @Note				none
 *
 *********************************************************************/
void GPIO_WriteToOutputPin(GPIO_REGDEF *pGPIOx,uint8_t PinNumber,uint8_t Value){
	if(Value==GPIO_PIN_SET)(pGPIOx->ODR |= (1<<PinNumber));
	else (pGPIOx->ODR &=~(1<<PinNumber));
}



/*********************************************************************
 * @GPIO_WriteToOutputPort
 *
 * @This function writes a value to the specified GPIO port.
 *
 * @pGPIOx[in]			Base address of the GPIO peripheral
 * @Value[in]			16-bit value to write to the port
 *
 * @return				None
 *
 * @Note				none
 *
 *********************************************************************/
void GPIO_WriteToOutputPort(GPIO_REGDEF *pGPIOx,uint16_t Value){
	pGPIOx->ODR= Value;
}


 /*********************************************************************
 * @GPIO_ToggleOutputPin
 *
 * @This function toggles the output value of the specified GPIO pin.
 *
 * @pGPIOx[in]			Base address of the GPIO peripheral
 * @PinNumber[in]		GPIO pin number to toggle
 *
 * @return				None
 *
 * @Note				None
 *
 *********************************************************************/
void GPIO_ToggleOutputPin(GPIO_REGDEF *pGPIOx,uint8_t PinNumber){
	pGPIOx->ODR ^=(1<<PinNumber);
}



/**************IRQ API***************IRQ API*********************/

/*********************************************************************
 * @GPIO_IRQConfig
 *
 * @This function enables or disables the specified IRQ in the NVIC.
 *
 * @IRQNumber[in]		IRQ number to configure
 * @EnorDi[in]			ENABLE to enable the IRQ, DISABLE to disable it
 *
 * @return				None
 *
 * @Note				none
 *
 *********************************************************************/
void GPIO_IRQConfig(uint8_t IRQNumber,uint8_t EnorDi){
	if(EnorDi==ENABLE){
		if(IRQNumber <=31){

			*NVIC_ISER0 |= (1<<IRQNumber);


		}else if(IRQNumber>31 || IRQNumber<64){

			*NVIC_ISER1 |= (1<< (IRQNumber % 32));

		}else if(IRQNumber >=64 || IRQNumber<95){

			*NVIC_ISER2 |= (1<< (IRQNumber % 64));
		}
	}else{
		if(IRQNumber <=31){
			*NVIC_ICER0 |= (1<<IRQNumber);


		}else if(IRQNumber>31 || IRQNumber<64){

			*NVIC_ICER1 |= (1<< (IRQNumber % 32));

		}else if(IRQNumber >=64 || IRQNumber<95){

			*NVIC_ICER2 |= (1<< (IRQNumber % 64));


		}
	}
}

/*********************************************************************
 * @GPIO_IRQPriorityConfig
 *
 * @This function sets the priority of the specified IRQ.
 *
 * @IRQNumber[in]		IRQ number to configure
 * @IRQPriority[in]		Priority value to assign to the IRQ
 *
 * @return				None
 *
 * @Note				none
 *
 *********************************************************************/

void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority){

	uint8_t iprx=IRQNumber / 4;
	uint8_t iprx_sec = IRQNumber %4;
	uint8_t shiftamount=((8*iprx_sec) + (8-NO_PR_BITS_IMPLIMENTED));
	*(NVIC_PR_BASEADDR + iprx) |= (IRQPriority << (shiftamount));

}






 /*********************************************************************
 * @GPIO_IRQHandling
 *
 * @This function clears the pending EXTI interrupt for the specified pin.
 *
 * @PinNumber[in]		GPIO pin number whose pending interrupt is handled
 *
 * @return				None
 *
 * @Note				Call this function from the corresponding IRQ handler.
 *
 *********************************************************************/
void GPIO_IRQHandling(uint8_t PinNumber){
	if(EXTI->EXTI_PR & (1<<PinNumber)){
		EXTI->EXTI_PR |= (1<<PinNumber);
	}
}
