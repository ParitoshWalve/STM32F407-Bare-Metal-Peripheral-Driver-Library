/*
 * stm32f407xx_USART_drivers.h
 *
 *  Created on: 26-Dec-2026
 *      Author: 91935
 */

#ifndef INC_STM32F407XX_USART_DRIVERS_H_
#define INC_STM32F407XX_USART_DRIVERS_H_

#include"stm32f407xx.h"

/**
 * @brief USART/UART configuration and interrupt-transfer state.
 *
 * Configuration fields select the serial framing and flow-control settings.
 * The buffer, length, and state fields track interrupt-driven transfers.
 */
typedef struct{

	uint8_t USART_Mode;
	uint32_t USART_Baud;
	uint8_t USART_NoOfStopBits;
	uint8_t USART_WordLength;
	uint8_t	USART_ParityControl;
	uint8_t USART_HWFlowControl;
	uint32_t TxLen;
	uint8_t *pTxBuffer;
	uint8_t TxState;
	uint32_t RxLen;
	uint8_t *pRxBuffer;
	uint8_t RxState;

}USART_Config_t;

/**
 * @brief USART/UART peripheral handle and configuration.
 */
typedef struct{

	USART_REGDEF * pUSARTx;
	USART_Config_t USART_Config;

}USART_Handle_t;


// Configuration options

/*
*@brief USART transmit/receive mode options.
*/
#define USART_ONLY_TX		0
#define USART_ONLY_RX		1
#define USART_TXRX			2



/*
*@brief Common USART baud-rate values in bits per second.
*/
#define USART_STD_BAUD_1200				1200
#define USART_STD_BAUD_2400				400
#define USART_STD_BAUD_9600				9600
#define USART_STD_BAUD_19200 		    19200
#define USART_STD_BAUD_38400 			38400
#define USART_STD_BAUD_57600 			57600
#define USART_STD_BAUD_115200 			115200
#define USART_STD_BAUD_230400 			230400
#define USART_STD_BAUD_460800 			460800
#define USART_STD_BAUD_921600 			921600
#define USART_STD_BAUD_2M 				2000000
#define SUART_STD_BAUD_3M 				3000000


/*
*@brief USART stop-bit selections.
*/
#define USART_STOPBITS_1    		 0
#define USART_STOPBITS_0_5   		 1
#define USART_STOPBITS_2     		 2
#define USART_STOPBITS_1_5   		 3


/*
*@brief USART word-length selections.
*/
#define USART_WORDLEN_8BITS 		 0
#define USART_WORDLEN_9BITS 		 1


/*
*@brief USART parity selections.
*/
#define USART_PARITY_EN_ODD   		2
#define USART_PARITY_EN_EVEN 		1
#define USART_PARITY_DISABLE  		0


/*
*@brief USART hardware flow-control selections.
*/
#define USART_HW_FLOW_CTRL_NONE    	0
#define USART_HW_FLOW_CTRL_CTS    	1
#define USART_HW_FLOW_CTRL_RTS    	2
#define USART_HW_FLOW_CTRL_CTS_RTS	3



/*
*@brief USART driver transmit states.
*/
#define USART_BUSY_IN_TX	1
#define USART_TX_CMPLT		2
#define USART_READY			0


/*
*@brief USART driver receive states.
*/
#define USART_BUSY_IN_RX	1
#define USART_RX_CMPLT		2



/*
*@brief USART status flag masks.
*/
#define USART_FLAG_PE		(1<<USART_SR_PE)
#define USART_FLAG_FE		(1<<USART_SR_FE)
#define USART_FLAG_NF		(1<<USART_SR_NF)
#define USART_FLAG_ORE		(1<<USART_SR_ORE)
#define USART_FLAG_IDLE		(1<<USART_SR_IDLE)
#define USART_FLAG_RXNE		(1<<USART_SR_RXNE)
#define USART_FLAG_TC		(1<<USART_SR_TC)
#define USART_FLAG_TXE		(1<<USART_SR_TXE)
#define USART_FLAG_LBD		(1<<USART_SR_LBD)
#define USART_FLAG_CTS		(1<<USART_SR_CTS)




/********************************************************************************************
*
*API Provided
*
*********************************************************************************************/

/*
 * Peripheral Clock setup
 */
/**
 * @brief Enables or disables the clock for a USART/UART peripheral.
 * @pUSARTx[in]			Base address of the USART/UART peripheral
 * @EnorDi[in]			ENABLE to enable, DISABLE to disable
 * @return				None
 */
void USART_PeriClockControl(USART_REGDEF *pUSARTx, uint8_t EnorDi);

/*
 * Init and De-init
 */
/**
 * @brief Initializes a USART/UART peripheral from the supplied configuration.
 * @pUSARTHandle[in]	Pointer to the USART handle and configuration
 * @return				None
 */
void USART_Init(USART_Handle_t *pUSARTHandle);

/**
 * @brief Resets a USART/UART peripheral's registers.
 * @pUSARTx[in]			Base address of the USART/UART peripheral
 * @return				None
 */
void USART_DeInit(USART_REGDEF *pUSARTx);


/*
 * Data Send and Receive
 */
/**
 * @brief Sends data using a blocking USART/UART transfer.
 * @pUSARTHandle[in]	Pointer to the USART handle
 * @pTxBuffer[in]		Buffer containing data to transmit
 * @Len[in]				Number of data items to transmit
 * @return				None
 */
void USART_SendData(USART_Handle_t *pUSARTHandle,uint8_t *pTxBuffer, uint32_t Len);

/**
 * @brief Receives data using a blocking USART/UART transfer.
 * @pUSARTHandle[in]	Pointer to the USART handle
 * @pRxBuffer[in]		Buffer for received data
 * @Len[in]				Number of data items to receive
 * @return				None
 */
void USART_ReceiveData(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len);

/**
 * @brief Starts a non-blocking USART/UART transmit.
 * @pUSARTHandle[in]	Pointer to the USART handle
 * @pTxBuffer[in]		Buffer containing data to transmit
 * @Len[in]				Number of data items to transmit
 * @return				Previous transmit state
 */
uint8_t USART_SendDataIT(USART_Handle_t *pUSARTHandle,uint8_t *pTxBuffer, uint32_t Len);

/**
 * @brief Starts a non-blocking USART/UART receive.
 * @pUSARTHandle[in]	Pointer to the USART handle
 * @pRxBuffer[in]		Buffer for received data
 * @Len[in]				Number of data items to receive
 * @return				Previous receive state
 */
uint8_t USART_ReceiveDataIT(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len);

/*
 * IRQ Configuration and ISR handling
 */
/**
 * @brief Enables or disables an IRQ in the NVIC.
 * @IRQNumber[in]		IRQ number to configure
 * @EnorDi[in]			ENABLE to enable, DISABLE to disable
 * @return				None
 */
void USART_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);

/**
 * @brief Sets the priority of an IRQ in the NVIC.
 * @IRQNumber[in]		IRQ number to configure
 * @IRQPriority[in]		Priority value to assign
 * @return				None
 */
void USART_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);

/**
 * @brief Handles enabled USART/UART interrupts for the specified peripheral.
 * @pHandle[in]			Pointer to the USART handle
 * @return				None
 */
void USART_IRQHandling(USART_Handle_t *pHandle);

/*
 * Other Peripheral Control APIs
 */
/**
 * @brief Enables or disables the USART/UART peripheral.
 * @pUSARTx[in]			Base address of the USART/UART peripheral
 * @EnOrDi[in]			ENABLE to enable, DISABLE to disable
 * @return				None
 */
void USART_PeripheralControl(USART_REGDEF *pUSARTx, uint8_t EnOrDi);

/**
 * @brief Checks whether the specified USART status flag is set.
 * @pUSARTx[in]			Base address of the USART/UART peripheral
 * @FlagName[in]		Status flag mask to check
 * @return				FLAG_SET or FLAG_RESET
 */
uint8_t USART_GetFlagStatus(USART_REGDEF *pUSARTx , uint32_t FlagName);

/**
 * @brief Clears the specified USART status flag.
 * @pUSARTx[in]			Base address of the USART/UART peripheral
 * @StatusFlagName[in]	Status flag bit number to clear
 * @return				None
 */
void USART_ClearFlag(USART_REGDEF *pUSARTx, uint16_t StatusFlagName);

/**
 * @brief Configures the baud rate of a USART/UART peripheral.
 * @pUSARTx[in]			Base address of the USART/UART peripheral
 * @BaudRate[in]		Desired baud rate in bits per second
 * @return				None
 */
void USART_SetBaudRate(USART_REGDEF *pUSARTx, uint32_t BaudRate);


/*
 * Application callback
 */
/**
 * @brief Application callback for USART transfer events and errors.
 * @pUSARTHandle[in]	Pointer to the USART handle associated with the event
 * @AppEv[in]			Event or error code
 * @return				None
 */
void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle,uint8_t AppEv);




/*************************
*USART application events
*************************/

/*************************
* Event and error codes passed to USART_ApplicationEventCallback
*************************/

#define USART_EV_TX_COMPLT		1
#define USART_EV_RX_COMPLT		2
#define USART_EV_CTS			3
#define USART_EV_IDLE			4
#define USART_EV_ORE			5
#define USART_ERR_FE			6
#define USART_ERR_NE			7
#define USART_ERR_ORE			8



// Clock-query helpers used to calculate USART baud-rate divisors
/**
 * @brief Returns the PLL output clock frequency.
 * @return				PLL output frequency in Hz
 */
uint32_t USART_RCC_GetPLLOutputClock();

/**
 * @brief Returns the APB1 peripheral clock frequency.
 * @return				APB1 clock frequency in Hz
 */
uint32_t RCC_Get_APB1_PCKValue(void);

/**
 * @brief Returns the APB2 peripheral clock frequency.
 * @return				APB2 clock frequency in Hz
 */
uint32_t RCC_Get_APB2_PCKValue(void);












#endif /* INC_STM32F407XX_USART_DRIVERS_H_ */
