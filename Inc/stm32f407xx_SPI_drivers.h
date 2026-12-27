/*
 * stm32f407xx_SPI_drivers.h
 *
 *  Created on: 03-Dec-2026
 *      Author: 91935
 */

#ifndef INC_STM32F407XX_SPI_DRIVERS_H_
#define INC_STM32F407XX_SPI_DRIVERS_H_



/**
 * @brief SPI configuration values applied by SPI_Init.
 */
typedef struct{
	uint32_t SPI_DeviceMode;		 /*!<possible values from @SPI_DeviceMode>*/
	uint32_t SPI_BusConfig;  		 /*!<possible values from @SPI_BusConfig>*/
	uint32_t SPI_SclkSpeed;			 /*!<possible values from @SPI_SclkSpeed>*/
	uint32_t SPI_DFF;				 /*!<possible values from @SPI_DFF>*/
	uint32_t SPI_CPHA;				 /*!<possible values from @SPI_CPHA>*/
	uint32_t SPI_CPOL;				 /*!<possible values from @SPI_CPOL>*/
	uint32_t SPI_SSM;	 			 /*!<possible values from @SPI_SSM>*/


}SPI_PinConfig_t;

/**
 * @brief SPI peripheral and interrupt-transfer state.
 *
 * Holds the peripheral, configuration, active buffers, transfer lengths, and
 * transmit/receive states used by interrupt-driven operations.
 */
typedef struct{
	SPI_REGDEF *pSPIx;
	SPI_PinConfig_t SPI_PinConfig;
	uint8_t *pTxBuffer;			// Active transmit buffer
	uint8_t *pRxBuffer;			// Active receive buffer
	uint8_t TxLen;				// Remaining transmit length
	uint8_t RxLen;				// Remaining receive length
	uint8_t TxState;			// Transmit state
	uint8_t RxState;			// Receive state
}SPI_Handle_t;


/************************************************************************************************************************************************
 *
 * 											API Supported by this driver
 *
 ******************************************************************************************************************************************/



/**
 * @brief Enables or disables the clock for an SPI peripheral.
 * @pSPIx[in]			Base address of the SPI peripheral
 * @EnorDI[in]			ENABLE to enable, DISABLE to disable
 * @return				None
 */
void SPI_PeriClockControl(SPI_REGDEF * pSPIx, uint32_t EnorDI);

/**
 * @brief Initializes an SPI peripheral from the supplied handle configuration.
 * @pSPI_Handle[in]		Pointer to the SPI handle and configuration
 * @return				None
 */
void SPI_Init(SPI_Handle_t * pSPI_Handle);

/**
 * @brief Resets an SPI peripheral's registers.
 * @pSPIx[in]			Base address of the SPI peripheral
 * @return				None
 */
void SPI_DeInit(SPI_REGDEF * pSPIx);


// Blocking transfer APIs (polling)
/**
 * @brief Sends data using a blocking SPI transfer.
 * @pSPIx[in]			Base address of the SPI peripheral
 * @pTxBuffer[in]		Buffer containing the data to transmit
 * @Len[in]				Number of bytes to transmit
 * @return				None
 */
void SPI_SendData(SPI_REGDEF * pSPIx, uint8_t *pTxBuffer,uint32_t Len);

/**
 * @brief Receives data using a blocking SPI transfer.
 * @pSPI_Handle[in]		Pointer to the SPI handle
 * @pRxBuffer[in]		Buffer for received data
 * @Len[in]				Number of bytes to receive
 * @return				None
 */
void SPI_RecieveData(SPI_Handle_t * pSPI_Handle, uint8_t *pRxBuffer,uint32_t Len);


// Interrupt-driven transfer APIs
/**
 * @brief Starts a non-blocking SPI transmit.
 * @pSPIHandle[in]		Pointer to the SPI handle
 * @pTxBuffer[in]		Buffer containing the data to transmit
 * @Len[in]				Number of bytes to transmit
 * @return				Previous transmit state
 */
uint8_t SPI_SendDataIT(SPI_Handle_t * pSPIHandle,uint8_t * pTxBuffer, uint32_t Len);

/**
 * @brief Starts a non-blocking SPI receive.
 * @pSPIHandle[in]		Pointer to the SPI handle
 * @pRxBuffer[in]		Buffer for received data
 * @Len[in]				Number of bytes to receive
 * @return				Previous receive state
 */
uint8_t SPI_ReceiveDataIT(SPI_Handle_t * pSPIHandle,uint8_t * pRxBuffer, uint32_t Len);



//IRQ Handling

/**
 * @brief Enables or disables an IRQ in the NVIC.
 * @IRQNumber[in]		IRQ number to configure
 * @EnorDi[in]			ENABLE to enable, DISABLE to disable
 * @return				None
 */
void SPI_IRQInterruptConfig(uint8_t IRQNumber,uint8_t EnorDi);

/**
 * @brief Sets the priority of an IRQ in the NVIC.
 * @IRQNumber[in]		IRQ number to configure
 * @IRQPriority[in]		Priority value to assign
 * @return				None
 */
void SPI_IRQPriorityConfig(uint8_t IRQNumber ,uint32_t IRQPriority);

/**
 * @brief Handles enabled SPI interrupts for the specified peripheral.
 * @pSPIhandle[in]		Pointer to the SPI handle
 * @return				None
 */
void SPI_IRQHandling(SPI_Handle_t *pSPIhandle);



/*************************
*Application Call Back
*************************/
/**
 * @brief Application callback for SPI transfer events and errors.
 * @pSPIhandle[in]		Pointer to the SPI handle associated with the event
 * @AppEv[in]			Event code
 * @return				None
 */
void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIhandle,uint8_t AppEv);


/***************************
 * Additional SPI API
 */
/**
 * @brief Enables or disables the SPI peripheral.
 * @pSPIx[in]			Base address of the SPI peripheral
 * @EnorDi[in]			ENABLE to enable, DISABLE to disable
 * @return				None
 */
void SPI_PeripheralControl(SPI_REGDEF * pSPIx, uint8_t EnorDi);

/**
 * @brief Checks whether the specified SPI status flag is set.
 * @pSPIx[in]			Base address of the SPI peripheral
 * @FlagName[in]		Status flag mask to check
 * @return				FLAG_SET or FLAG_RESET
 */
uint8_t SPI_GetFlagStatus(SPI_REGDEF * pSPIx, uint32_t FlagName);

/**
 * @brief Sets or clears the SPI SSI bit.
 * @pSPIx[in]			Base address of the SPI peripheral
 * @EnorDi[in]			ENABLE to set SSI, DISABLE to clear it
 * @return				None
 */
void SPI_SSIConfig(SPI_REGDEF * pSPIx, uint8_t EnorDi);

/**
 * @brief Enables or disables the SPI SS output.
 * @pSPIx[in]			Base address of the SPI peripheral
 * @EnorDi[in]			ENABLE to set SSOE, DISABLE to clear it
 * @return				None
 */
void SPI_SSOEConfig(SPI_REGDEF * pSPIx, uint8_t EnorDi);

/**
 * @brief Clears the SPI overrun condition by reading the required registers.
 * @pSPIx[in]			Base address of the SPI peripheral
 * @return				None
 */
void SPI_ClearOVRFlag(SPI_REGDEF * pSPIx);

/**
 * @brief Disables transmit interrupts and resets the transmit state.
 * @pSPIHandle[in]		Pointer to the SPI handle
 * @return				None
 */
void SPI_CloseTransmission(SPI_Handle_t * pSPIHandle);

/**
 * @brief Disables receive interrupts and resets the receive state.
 * @pSPIHandle[in]		Pointer to the SPI handle
 * @return				None
 */
void SPI_CloseReception(SPI_Handle_t * pSPIHandle);



/* SPI configuration, status, state, and event macros. */


/*
*@SPI_DeviceMode
*/
#define SPI_DEVICE_MODE_MASTER 		1
#define SPI_DEVICE_MODE_SLAVE 		0


/*
*@SPI_BusConfig
*/
#define SPI_BUS_CONFIG_FD			1
#define SPI_BUS_CONFIG_HD			2
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY		3



/*
*@SPI_SclkSpeed
*/
#define SPI_SCLK_SPEED_DIV2				0
#define SPI_SCLK_SPEED_DIV4				1
#define SPI_SCLK_SPEED_DIV8				2
#define SPI_SCLK_SPEED_DIV16			3
#define SPI_SCLK_SPEED_DIV32			4
#define SPI_SCLK_SPEED_DIV64			5
#define SPI_SCLK_SPEED_DIV128			6
#define SPI_SCLK_SPEED_DIV256			7


/*
*@SPI_DFF
*/
#define SPI_DFF_8BITS			0
#define SPI_DFF_16BITS			1


/*
*@SPI_CPOL
*/
#define SPI_CPOL_HIGH		1
#define SPI_CPOL_LOW		0


/*
*@SPI_CPHA
*/
#define SPI_CPHA_HIGH		1
#define SPI_CPHA_LOW		0

/*
*@SPI_SSM
*/
#define SPI_SSM_EN		1
#define SPI_SSM_DI		0


// SPI status flag masks

#define SPI_TXE_FLAG  			(1<<SPI_SR_TXE)
#define SPI_RXNE_FLAG  			(1<<SPI_SR_RXNE)
#define SPI_BUSY_FLAG  			(1<<SPI_SR_BSY)


// SPI driver transfer states
#define SPI_READY		0
#define SPI_BUSY_IN_RX		1
#define SPI_BUSY_IN_TX		2


// Event codes passed to SPI_ApplicationEventCallback
#define SPI_EVENT_TX_CMPLT	1
#define SPI_EVENT_RX_CMPLT	2
#define SPI_EVENT_OVR_CMPLT	3
#define SPI_EVENT_OVR_ERR	4

#endif /* INC_STM32F407XX_SPI_DRIVERS_H_ */
