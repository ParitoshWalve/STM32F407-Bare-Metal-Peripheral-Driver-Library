/*
 * stm32f407xx.h
 *
 *  Created on: 01-Nov-2026
 *      Author: 91935
 */



// STM32F407 MCU register, address, and bit-position definitions





#ifndef INC_STM32F407XX_H_
#define INC_STM32F407XX_H_

#include<stdint.h>
#include<stddef.h>



/***************************************************************************************************************
*
* Cortex-M NVIC register addresses and priority configuration
*
*****************************************************************************************************************/

// NVIC interrupt-set-enable register addresses

#define NVIC_ISER0		((volatile uint32_t*)0xE000E100)
#define NVIC_ISER1		((volatile uint32_t*)0xE000E104)
#define NVIC_ISER2		((volatile uint32_t*)0xE000E108)
#define NVIC_ISER3		((volatile uint32_t*)0xE000E10C)


// NVIC interrupt-clear-enable register addresses

#define NVIC_ICER0		((volatile uint32_t*)0XE000E180)
#define NVIC_ICER1		((volatile uint32_t*)0XE000E184)
#define NVIC_ICER2		((volatile uint32_t*)0XE000E188)
#define NVIC_ICER3		((volatile uint32_t*)0XE000E18C)

// Base address for NVIC interrupt priority registers and implemented priority bits
#define NVIC_PR_BASEADDR		((volatile uint32_t*)0xE000E400)
#define NO_PR_BITS_IMPLIMENTED			4


// Memory region base addresses

#define FLASH_BASEADDR     0x08000000U
#define SRAM1_BASEADDR     0x20000000U
#define SRAM2_BASEADDR     0x2001C000U
#define ROM                0x1FFF0000U
#define SRAM SRAM1_BASEADDR  SRAM1_BASEADDR


// Peripheral bus base addresses
#define PERI_BASE	0x40000000U
#define APB1_PERI   PERI_BASE
#define APB2_PERI   0x40010000U
#define AHB1_PERI	0x40020000U
#define AHB2_PERI	0x50000000U


// GPIO peripheral base addresses on AHB1
#define GPIOA_BASEADDR	0x40020000U
#define GPIOB_BASEADDR	0x40020400U
#define GPIOC_BASEADDR	0x40020800U
#define GPIOD_BASEADDR	0x40020C00U
#define GPIOE_BASEADDR	0x40021000U
#define GPIOF_BASEADDR	0x40021400U
#define GPIOG_BASEADDR	0x40021800U
#define GPIOH_BASEADDR	0x40021C00U
#define GPIOI_BASEADDR	0x40022000U


// I2C, SPI, USART, and UART peripheral base addresses on APB1
#define I2C1_BASEADDR	0X40005400U
#define I2C2_BASEADDR	0X40005800U
#define I2C3_BASEADDR	0X40005C00U
#define SPI2_BASEADDR	0X40003800U
#define SPI3_BASEADDR	0X40003C00U
#define USART2_BASEADDR	0X40004400U
#define USART3_BASEADDR	0X40004800U
#define UART4_BASEADDR	0X40004C00U
#define UART5_BASEADDR	0X40005000U

// SPI, USART, EXTI, and SYSCFG peripheral base addresses on APB2
#define SPI1_BASEADDR	0X40013000U
#define USART1_BASEADDR	0X40013400U
#define USART6_BASEADDR	0X40011000U
#define EXTI_BASEADDR	0X40013C00U
#define SYSCFG_BASEADDR	0X40013800U


#define RCC_BASEADDR 0x40023800U









// Peripheral register-map structures

/**
 * @brief GPIO port register map.
 *
 * Register order and offsets follow the STM32F407 reference manual.
 */
typedef struct{

	volatile uint32_t MODER;       //0X00           GPIO port mode register
	volatile uint32_t OTYPER;		//0X04		    GPIO port output type register
	volatile uint32_t OSPEEDR;		//0X08			GPIO port output speed register
	volatile uint32_t PUPDR;		//0X0C			GPIO port pull-up/pull-down register
	volatile uint32_t IDR;			//0X10			GPIO port input data register
	volatile uint32_t ODR;			//0X14			GPIO port output data register
	volatile uint32_t BSRR;			//0X18			GPIO port bit set/reset register
	volatile uint32_t LCKR;			//0X1C			GPIO port configuration lock register
	volatile uint32_t AFRL[2]; 		//0x20, 0x24: alternate function low and high registers

	}GPIO_REGDEF;

/**
 * @brief Reset and clock control register map.
 *
 * Reserved members preserve the hardware register offsets.
 */
typedef struct{
	volatile uint32_t CR;			//0X00		RCC clock control register
	volatile uint32_t PLLCFGR;		//0X04		RCC PLL configuration register
	volatile uint32_t CFGR;			//0X08		RCC clock configuration register
	volatile uint32_t CIR;			//0X0C		RCC clock interrupt register
	volatile uint32_t AHB1RSTR;		//0X10		RCC AHB1 peripheral reset register
	volatile uint32_t AHB2RSTR;		//0X14		RCC AHB2 peripheral reset register
	volatile uint32_t AHB3RSTR;		//0X18		RCC AHB3 peripheral reset register
	 uint32_t reservrd;				//0X1C
	volatile uint32_t APB1RSTR;		//0X20		RCC APB1 peripheral reset register
	volatile uint32_t APB2RSTR;		//0X24		RCC APB2 peripheral reset register
	 uint32_t reservrd1;			//0X28
	 uint32_t reservrd2;			//0X2C
	volatile uint32_t AHB1ENR;		//0X30		RCC AHB1 peripheral clock register
	volatile uint32_t AHB2ENR;		//0X34		RCC AHB2 peripheral clock enable register
	volatile uint32_t AHB3ENR;	 	//0X38		RCC AHB3 peripheral clock enable register
	uint32_t reservrd3;				//0X3C
	volatile uint32_t APB1ENR;		//0X40		RCC APB1 peripheral clock enable register
	volatile uint32_t APB2ENR;		//0X44		RCC APB2 peripheral clock enable register
	uint32_t reservrd4;				//0X48
	uint32_t reservrd5;				//0X4C
	volatile uint32_t AHB1LPENR;	//0X50		RCC AHB1 peripheral clock enable in low power mode register
	volatile uint32_t AHB2LPENR;	//0X54		RCC AHB2 peripheral clock enable in low power mode register
	volatile uint32_t AHB3LPENR;	//0X58		RCC AHB3 peripheral clock enable in low power mode register
	uint32_t reservrd6;				//0X5C
	volatile uint32_t APB1LPENR;	//0X60		RCC AHB3 peripheral clock enable in low power mode register
	volatile uint32_t APB2LPENR;	//0X64		RCC APB2 peripheral clock enabled in low power mode register
	uint32_t reservrd7;				//0X68
	uint32_t reservrd8;				//0X6C
	volatile uint32_t BDCR;			//0X70		RCC Backup domain control register
	volatile uint32_t CSR;			//0X74		RCC clock control & status register
	uint32_t reservrd9;				//0X78
	uint32_t reservrd10;			//0X7C
	volatile uint32_t SSCGR;		//0X80		RCC spread spectrum clock generation register
	volatile uint32_t PLLI2SCFGR;	//0X84		RCC PLLI2S configuration register
	volatile uint32_t PLLSAICFGR;	//0X88 		RCC PLL configuration register
	volatile uint32_t DCKCFGR;		//0X8C		RCC Dedicated Clock Configuration Register

}RCC_REGDEF;


/**
 * @brief External interrupt/event controller register map.
 */
typedef struct {
	volatile uint32_t EXTI_IMR;			//0x00		EXTI Interrupt mask register
	volatile uint32_t EXTI_EMR;			//0x04		EXTI Event mask register
	volatile uint32_t EXTI_RTSR;		//0x08		EXTI Rising trigger selection register
	volatile uint32_t EXTI_FTSR;		//0x0C		EXTI Falling trigger selection register
	volatile uint32_t EXTI_SWIER;		//0x10		EXTI Software interrupt event register
	volatile uint32_t EXTI_PR;			//0x14		EXTI Pending register
}EXTI_REGDEF;


/**
 * @brief System configuration controller register map.
 */
typedef struct{
	volatile uint32_t SYSCFG_MEMRMP;		//0x00		SYSCFG memory remap register
	volatile uint32_t SYSCFG_PMC;			//0x04		SYSCFG peripheral mode configuration register
	volatile uint32_t SYSCFG_EXTICR[4];		//0x08-0C-10-14		SYSCFG external interrupt configuration register 1
	uint32_t Reserved;						//0x18		RESERVED
	uint32_t Reserved2;						//0x1C		RESERVED
	volatile uint32_t SYSCFG_CMPCR;			//0x20		Compensation cell control register
}SYSCFG_REGDEF;





/**
 * @brief SPI peripheral register map.
 */
typedef struct{
	uint32_t SPI_CR1;
	uint32_t SPI_CR2;
	uint32_t SPI_SR;
	uint32_t SPI_DR;
	uint32_t SPI_CRCPR;
	uint32_t SPI_RXCRCR;
	uint32_t SPI_TXCRCR;
	uint32_t SPI_I2SCFGR;
	uint32_t SPI_I2SPR;

}SPI_REGDEF;


/**
 * @brief I2C peripheral register map.
 */
typedef struct{
	volatile uint32_t I2C_CR1;      //
	volatile uint32_t I2C_CR2;      // 0x04
	volatile uint32_t I2C_OAR1;     // 0x08
	volatile uint32_t I2C_OAR2;     // 0x0C
	volatile uint32_t I2C_DR;       // 0x10
	volatile uint32_t I2C_SR1;      // 0x14
	volatile uint32_t I2C_SR2;      // 0x18
	volatile uint32_t I2C_CCR;      // 0x1C
	volatile uint32_t I2C_TRISE;    // 0x20
	volatile uint32_t I2C_FLTR;     // 0x24
}I2C_REGDEF;



/**
 * @brief USART/UART peripheral register map.
 */
typedef struct {

	uint32_t USART_SR;
	uint32_t USART_DR;
	uint32_t USART_BRR;
	uint32_t USART_CR1;
	uint32_t USART_CR2;
	uint32_t USART_CR3;
	uint32_t USART_GTPR;
}USART_REGDEF;



// Peripheral register access pointers


// GPIO peripheral pointers
#define GPIOA ((GPIO_REGDEF*)GPIOA_BASEADDR)
#define GPIOB ((GPIO_REGDEF*)GPIOB_BASEADDR)
#define GPIOC ((GPIO_REGDEF*)GPIOC_BASEADDR)
#define GPIOD ((GPIO_REGDEF*)GPIOD_BASEADDR)
#define GPIOE ((GPIO_REGDEF*)GPIOE_BASEADDR)
#define GPIOF ((GPIO_REGDEF*)GPIOF_BASEADDR)
#define GPIOG ((GPIO_REGDEF*)GPIOG_BASEADDR)
#define GPIOH ((GPIO_REGDEF*)GPIOH_BASEADDR)
#define GPIOI ((GPIO_REGDEF*)GPIOI_BASEADDR)


// RCC, EXTI, and SYSCFG peripheral pointers

#define RCC ((RCC_REGDEF*)RCC_BASEADDR)

#define EXTI ((EXTI_REGDEF*)EXTI_BASEADDR)

#define SYSCFG ((SYSCFG_REGDEF*)SYSCFG_BASEADDR)

/**
 * @brief Converts a GPIO port pointer to its SYSCFG external-interrupt port code.
 */
#define GPIO_BASEADDR_TO_CODE(x)    ((x==GPIOA)? 0:\
									(x==GPIOB)? 1:\
									(x==GPIOC)? 2:\
									(x==GPIOD)? 3:\
									(x==GPIOE)? 4:\
									(x==GPIOF)? 5:\
									(x==GPIOG)? 6:\
									(x==GPIOH)? 7:\
									(x==GPIOI)? 8 :0)



// SPI peripheral pointers

#define SPI1 ((SPI_REGDEF *)SPI1_BASEADDR)
#define SPI2 ((SPI_REGDEF *)SPI2_BASEADDR)
#define SPI3 ((SPI_REGDEF *)SPI3_BASEADDR)


// I2C peripheral pointers
#define I2C1			((I2C_REGDEF *)I2C1_BASEADDR)
#define I2C2			((I2C_REGDEF *)I2C2_BASEADDR)
#define I2C3			((I2C_REGDEF *)I2C3_BASEADDR)


// USART/UART peripheral pointers
#define USART1			((USART_REGDEF*)USART1_BASEADDR)
#define USART2			((USART_REGDEF*)USART2_BASEADDR)
#define USART3			((USART_REGDEF*)USART3_BASEADDR)
#define UART4			((USART_REGDEF*)UART4_BASEADDR)
#define UART5			((USART_REGDEF*)UART5_BASEADDR)
#define USART6			((USART_REGDEF*)USART6_BASEADDR)

// Peripheral clock control macros


// Enable clocks for GPIO peripherals
#define GPIOA_PCLK_EN()    (RCC->AHB1ENR |=(1<<0))
#define GPIOB_PCLK_EN()    (RCC->AHB1ENR |=(1<<1))
#define GPIOC_PCLK_EN()    (RCC->AHB1ENR |=(1<<2))
#define GPIOD_PCLK_EN()    (RCC->AHB1ENR |=(1<<3))
#define GPIOE_PCLK_EN()    (RCC->AHB1ENR |=(1<<4))
#define GPIOF_PCLK_EN()    (RCC->AHB1ENR |=(1<<5))
#define GPIOG_PCLK_EN()    (RCC->AHB1ENR |=(1<<6))
#define GPIOH_PCLK_EN()    (RCC->AHB1ENR |=(1<<7))
#define GPIOI_PCLK_EN()    (RCC->AHB1ENR |=(1<<8))



// Enable clocks for I2C peripherals
#define I2C1_PLCK_EN()    	(RCC->APB1ENR |=(1<<21))
#define I2C2_PLCK_EN()    	(RCC->APB1ENR |=(1<<22))
#define I2C3_PLCK_EN()    	(RCC->APB1ENR |=(1<<23))



// Enable clocks for SPI peripherals
#define SPI1_PLCK_EN()    	(RCC->APB2ENR |=(1<<12))
#define SPI2_PLCK_EN()    	(RCC->APB1ENR |=(1<<14))
#define SPI3_PLCK_EN()    	(RCC->APB1ENR |=(1<<15))


// Enable clocks for USART/UART peripherals
#define USART1_PLCK_EN()    	(RCC->APB1ENR |=(1<<4))
#define USART2_PLCK_EN()    	(RCC->APB1ENR |=(1<<17))
#define USART3_PLCK_EN()    	(RCC->APB1ENR |=(1<<18))
#define UART4_PLCK_EN()    	(RCC->APB1ENR |=(1<<19))
#define UART5_PLCK_EN()    	(RCC->APB1ENR |=(1<<20))
#define USART6_PLCK_EN()    	(RCC->APB1ENR |=(1<<5))

// Enable the SYSCFG clock
#define SYSCFG_PCLK_EN()		(RCC->APB2ENR |=(1<<14))




// Disable peripheral clocks

// Disable clocks for GPIO peripherals
#define GPIOA_PCLK_DI()    (RCC->AHB1ENR &=~(1<<0))
#define GPIOB_PCLK_DI()    (RCC->AHB1ENR &=~(1<<1))
#define GPIOC_PCLK_DI()    (RCC->AHB1ENR &=~(1<<2))
#define GPIOD_PCLK_DI()    (RCC->AHB1ENR &=~(1<<3))
#define GPIOE_PCLK_DI()    (RCC->AHB1ENR &=~(1<<4))
#define GPIOF_PCLK_DI()    (RCC->AHB1ENR &=~(1<<5))
#define GPIOG_PCLK_DI()    (RCC->AHB1ENR &=~(1<<6))
#define GPIOH_PCLK_DI()    (RCC->AHB1ENR &=~(1<<7))
#define GPIOI_PCLK_DI()    (RCC->AHB1ENR &=~(1<<8))



// Disable clocks for I2C peripherals
#define I2C1_PLCK_DI()    	(RCC->APB1ENR &=~(1<<21))
#define I2C2_PLCK_DI()    	(RCC->APB1ENR &=~(1<<22))
#define I2C3_PLCK_DI()    	(RCC->APB1ENR &=~(1<<23))



// Disable clocks for SPI peripherals
#define SPI1_PLCK_DI()    	(RCC->APB2ENR &=~(1<<12))
#define SPI2_PLCK_DI()    	(RCC->APB1ENR &=~(1<<14))
#define SPI3_PLCK_DI()    	(RCC->APB1ENR &=~(1<<15))


// Disable clocks for USART/UART peripherals
#define USART1_PLCK_DI()    	(RCC->APB1ENR &=~(1<<4))
#define USART2_PLCK_DI()    	(RCC->APB1ENR &=~(1<<17))
#define USART3_PLCK_DI()    	(RCC->APB1ENR &=~(1<<18))
#define UART4_PLCK_DI()    	(RCC->APB1ENR &=~(1<<19))
#define UART5_PLCK_DI()    	(RCC->APB1ENR &=~(1<<20))
#define USART6_PLCK_DI()    	(RCC->APB1ENR &=~(1<<5))

// Disable the SYSCFG clock

#define SYSCFG_PCLK_DI()		(RCC->APB2ENR &=~(1<<14))



// Reset GPIO peripherals

#define GPIOA_REG_RESET()          do{ (RCC->AHB1RSTR |= (1<<0)); (RCC->AHB1RSTR &=~ (1<<0));}while(0)
#define GPIOB_REG_RESET()          do{ (RCC->AHB1RSTR |= (1<<1)); (RCC->AHB1RSTR &=~ (1<<1));}while(0)
#define GPIOC_REG_RESET()          do{ (RCC->AHB1RSTR |= (1<<2)); (RCC->AHB1RSTR &=~ (1<<2));}while(0)
#define GPIOD_REG_RESET()          do{ (RCC->AHB1RSTR |= (1<<3)); (RCC->AHB1RSTR &=~ (1<<3));}while(0)
#define GPIOE_REG_RESET()          do{ (RCC->AHB1RSTR |= (1<<4)); (RCC->AHB1RSTR &=~ (1<<4));}while(0)
#define GPIOF_REG_RESET()          do{ (RCC->AHB1RSTR |= (1<<5)); (RCC->AHB1RSTR &=~ (1<<5));}while(0)
#define GPIOG_REG_RESET()          do{ (RCC->AHB1RSTR |= (1<<6)); (RCC->AHB1RSTR &=~ (1<<6));}while(0)
#define GPIOH_REG_RESET()          do{ (RCC->AHB1RSTR |= (1<<7)); (RCC->AHB1RSTR &=~ (1<<7));}while(0)
#define GPIOI_REG_RESET()          do{ (RCC->AHB1RSTR |= (1<<8)); (RCC->AHB1RSTR &=~ (1<<8));}while(0)




// Generic enable/disable, pin state, and flag values

#define ENABLE 			1
#define DISABLE 		0
#define SET     		ENABLE
#define RESET   		DISABLE
#define GPIO_PIN_SET    SET
#define GPIO_PIN_RESET  RESET
#define FLAG_RESET 		0
#define FLAG_SET		1

// IRQ numbers used by the supported external and serial peripherals

#define IRQ_NO_EXTI0			6
#define IRQ_NO_EXTI1			7
#define IRQ_NO_EXTI2			8
#define IRQ_NO_EXTI3			9
#define IRQ_NO_EXTI4			10
#define IRQ_NO_EXTI9_5			23
#define IRQ_NO_EXTI15_10		40
#define IRQ_NO_SPI1				35
#define IRQ_NO_SPI2				36
#define IRQ_NO_SPI3				51
#define IRQ_NO_I2C1_EV			31
#define IRQ_NO_I2C1_ER			32
#define IRQ_NO_I2C2_EV			33
#define IRQ_NO_I2C2_ER			34
#define IRQ_NO_I2C3_EV			79
#define IRQ_NO_I2C3_ER			80



// NVIC priority values (the STM32F407 implements four priority bits)
#define NVIC_IRQ_PRI0		0
#define NVIC_IRQ_PRI1		1
#define NVIC_IRQ_PRI2		2
#define NVIC_IRQ_PRI3		3
#define NVIC_IRQ_PRI4		4
#define NVIC_IRQ_PRI5		5
#define NVIC_IRQ_PRI6		6
#define NVIC_IRQ_PRI7		7
#define NVIC_IRQ_PRI8		8
#define NVIC_IRQ_PRI9		9
#define NVIC_IRQ_PRI10		10
#define NVIC_IRQ_PRI11		11
#define NVIC_IRQ_PRI12		12
#define NVIC_IRQ_PRI13		13
#define NVIC_IRQ_PRI14		14
#define NVIC_IRQ_PRI15		15





// Reset SPI peripherals

#define SPI1_REG_RESET()          do{ (RCC->APB2RSTR |= (1<<12)); (RCC->APB2RSTR &=~ (1<<12));}while(0)
#define SPI2_REG_RESET()          do{ (RCC->APB1RSTR |= (1<<14)); (RCC->APB1RSTR &=~ (1<<14));}while(0)
#define SPI3_REG_RESET()          do{ (RCC->APB1RSTR |= (1<<15)); (RCC->APB1RSTR &=~ (1<<15));}while(0)



// Reset I2C peripherals

#define I2C1_REG_RESET()          do{ (RCC->APB1RSTR |= (1<<21)); (RCC->APB1RSTR &=~ (1<<21));}while(0)
#define I2C2_REG_RESET()          do{ (RCC->APB1RSTR |= (1<<22)); (RCC->APB1RSTR &=~ (1<<22));}while(0)
#define I2C3_REG_RESET()          do{ (RCC->APB1RSTR |= (1<<23)); (RCC->APB1RSTR &=~ (1<<23));}while(0)

/***********************************************************************************************************************************
 *
 * SPI register bit positions
 *
 * ********************************************************************************************************************************/

// CR1 Reg
#define SPI_CR1_CPHA				0
#define SPI_CR1_CPOL				1
#define SPI_CR1_MSTR				2
#define SPI_CR1_BR					3
#define SPI_CR1_SPE					6
#define SPI_CR1_LSBFirst			7
#define SPI_CR1_SSI					8
#define SPI_CR1_SSM					9
#define SPI_CR1_RXONLY				10
#define SPI_CR1_DFF					11
#define SPI_CR1_CRCNEXT				12
#define SPI_CR1_CRCEN				13
#define SPI_CR1_BIDIOE				14
#define SPI_CR1_BIDIMODE			15


// CR2 Reg
#define SPI_CR2_RXDMAEN				0
#define SPI_CR2_TXDMAEN				1
#define SPI_CR2_SSOE				2
#define SPI_CR2_FRF					4
#define SPI_CR2_ERRIE				5
#define SPI_CR2_RXNEIE				6
#define SPI_CR2_TXEIE				7


//Status Reg
#define SPI_SR_RXNE						0
#define SPI_SR_TXE						1
#define SPI_SR_CHSIDE					2
#define SPI_SR_UDR						3
#define SPI_SR_CRCERR					4
#define SPI_SR_MODF						5
#define SPI_SR_OVR						6
#define SPI_SR_BSY						7
#define SPI_SR_FRE						8



/***********************************************************************************************************************************
 *
 * I2C register bit positions
 *
 * ********************************************************************************************************************************/

//I2C_CR1
#define I2C_CR1_PE		    0
#define I2C_CR1_SMBUS		1
#define I2C_CR1_RES         2
#define I2C_CR1_SMBTYPE		3
#define I2C_CR1_ENARP		4
#define I2C_CR1_ENPEC		5
#define I2C_CR1_ENGC		6
#define I2C_CR1_NOSTRETCH	7
#define I2C_CR1_START		8
#define I2C_CR1_STOP		9
#define I2C_CR1_ACK			10
#define I2C_CR1_POS			11
#define I2C_CR1_PEC			12
#define I2C_CR1_ALERT		13
#define I2C_CR1_RES2		14
#define I2C_CR1_SWRST		15



//I2C_CR2
#define I2C_CR2_FREQ		0
#define I2C_CR2_ITERREN		8
#define I2C_CR2_ITEVTEN		9
#define I2C_CR2_ITBUFEN		10
#define I2C_CR2_DMAEN		11
#define I2C_CR2_LAST		12


//I2C_SR1
#define I2C_SR1_SB			0
#define I2C_SR1_ADDR		1
#define I2C_SR1_BTF			2
#define I2C_SR1_ADD10		3
#define I2C_SR1_STOPF		4
#define I2C_SR1_RXNE		6
#define I2C_SR1_TXE			7
#define I2C_SR1_BERR		8
#define I2C_SR1_ARLO		9
#define I2C_SR1_AF			10
#define I2C_SR1_OVR			11
#define I2C_SR1_PECERR		12
#define I2C_SR1_TIMEOUT		14
#define I2C_SR1_SMBALERT	15



//I2C_SR2

#define I2C_SR2_MSL				0
#define I2C_SR2_BUSY			1
#define I2C_SR2_TRA				2
#define I2C_SR2_GENCALL			4
#define I2C_SR2_SMBDEFAULT		5
#define I2C_SR2_SMBHOST			6
#define I2C_SR2_DUALF			7
#define I2C_SR2_PEC				8


//I2C_CCR
#define I2C_CCR_CCR		0

//I2C_R/W bit configuration
#define I2C_WRITE_BIT	0
#define I2C_READ_BIT	1



/***********************************************************************************************************************************
 *
 * USART/UART register bit positions
 *
 * ********************************************************************************************************************************/

#define USART_SR_PE			0
#define USART_SR_FE			1
#define USART_SR_NF			2
#define USART_SR_ORE		3
#define USART_SR_IDLE		4
#define USART_SR_RXNE		5
#define USART_SR_TC			6
#define USART_SR_TXE		7
#define USART_SR_LBD		8
#define USART_SR_CTS		9


#define USART_DR_DIV_Fraction		0
#define USART_DR_DIV_Mantissa		4


#define USART_CR1_SBK			0
#define USART_CR1_RWU			1
#define USART_CR1_RE			2
#define USART_CR1_TE			3
#define USART_CR1_IDLEIE		4
#define USART_CR1_RXNEIE		5
#define USART_CR1_TCIE			6
#define USART_CR1_TXEIE			7
#define USART_CR1_PEIE			8
#define USART_CR1_PS			9
#define USART_CR1_PCE			10
#define USART_CR1_WAKE			11
#define USART_CR1_M				12
#define USART_CR1_UE			13
#define USART_CR1_Reserved		14
#define USART_CR1_OVER8			15


#define USART_CR2_ADD			0
#define USART_CR2_Res			4
#define USART_CR2_LBDL			5
#define USART_CR2_LBDIE			6
#define USART_CR2_Res2			7
#define USART_CR2_LBCL			8
#define USART_CR2_CPHA			9
#define USART_CR2_CPOL			10
#define USART_CR2_CLKEN			11
#define USART_CR2_STOP			12
#define USART_CR2_LINEN			14


#define USART_CR3_EIE			0
#define USART_CR3_IREN			1
#define USART_CR3_IRLP			2
#define USART_CR3_HDSEL			3
#define USART_CR3_NACK			4
#define USART_CR3_SCEN			5
#define USART_CR3_DMAR			6
#define USART_CR3_DMAT			7
#define USART_CR3_RTSE			8
#define USART_CR3_CTSE			9
#define USART_CR3_CTSIE			10
#define USART_CR3_ONEBIT		11



#define USART_GTPR_PSC			0
#define USART_GTPR_GT			1




#endif /* INC_STM32F407XX_H_ */
