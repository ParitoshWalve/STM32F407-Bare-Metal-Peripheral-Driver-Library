/*
 * stm32f407xx_I2C_driver.h
 *
 *  Created on: 12-Dec-2026
 *      Author: 91935
 */

#ifndef INC_STM32F407XX_I2C_DRIVERS_H_
#define INC_STM32F407XX_I2C_DRIVERS_H_



#include "stm32f407xx.h"

/**
 * @brief I2C peripheral configuration used by I2C_Init.
 *
 * @I2C_SCLSpeed		I2C bus clock speed in Hz
 * @I2C_DeviceAddress	7-bit address assigned to this device in slave mode
 * @I2C_ACKControl		Initial ACK generation setting
 * @I2C_FMDutyCycle		Fast-mode clock duty-cycle selection
 */
typedef struct{
	uint32_t I2C_SCLSpeed;
	uint8_t I2C_DeviceAddress;
	uint8_t I2C_ACKControl;
	uint8_t I2C_FMDutyCycle;

}I2C_Config_t;

/**
 * @brief I2C driver state and transfer context.
 *
 * Holds the peripheral, configuration, transfer buffers, and state used by
 * blocking and interrupt-driven I2C operations.
 */
typedef struct{

	I2C_REGDEF * pI2Cx;
	I2C_Config_t  I2C_Config;
	uint8_t *TxBuffer;
	uint8_t *RxBuffer;
	uint32_t TxLen;
	uint32_t RxLen;
	uint8_t TxRxState;
	uint8_t DevAddr;
	uint32_t RxSize;
	uint8_t Sr;
}I2C_Handle_t;


//Macros for user configuration

/**
*@brief Supported I2C SCL speeds in Hz.
***/
#define I2C_SCL_SPEED_SM	100000
#define I2C_SCL_SPEED_FM4K	400000
#define I2C_SCL_SPEED_FM2K	200000


/**
*@brief ACK generation options used by I2C configuration and control.
***/
#define I2C_ACK_ENABLE			1
#define I2C_ACK_DISABLE			0



/**
*@brief Fast-mode I2C duty-cycle options.
***/
#define I2C_FM_DUTY_2					0
#define I2C_FM_DUTY_16_DIV_9			1

/**
*@brief I2C driver transfer states.
***/
#define I2C_READY						0
#define I2C_BUSY_IN_TX					1
#define I2C_BUSY_IN_RX					2

/**
*@brief Repeated-start options for master transfers.
***/
#define I2C_DISABLE_SR				0
#define I2C_ENABLE_SR				1



/************************************************************************************************************************************************
 *
 * 											API Supported by this driver
 *
 ******************************************************************************************************************************************/



/**
 * @brief Enables or disables the clock for an I2C peripheral.
 * @pI2Cx[in]			Base address of the I2C peripheral
 * @EnorDI[in]			ENABLE to enable, DISABLE to disable
 * @return				None
 */
void I2C_PeriClockControl(I2C_REGDEF * pI2Cx, uint32_t EnorDI);

/**
 * @brief Initializes an I2C peripheral from the supplied handle configuration.
 * @pI2C_Handle[in]		Pointer to the I2C handle and configuration
 * @return				None
 */
void I2C_Init(I2C_Handle_t * pI2C_Handle);

/**
 * @brief Resets an I2C peripheral's registers.
 * @pI2Cx[in]			Base address of the I2C peripheral
 * @return				None
 */
void I2C_DeInit(I2C_REGDEF * pI2Cx);

/**
 * @brief Sends data to an I2C slave using a blocking master transfer.
 * @pI2CHandle[in]		Pointer to the I2C handle
 * @pTxBuffer[in]		Buffer containing bytes to transmit
 * @Len[in]				Number of bytes to transmit
 * @SlaveAddr[in]		7-bit I2C slave address
 * @Sr[in]				Repeated-start selection
 * @return				None
 */
void I2C_MasterSendData(I2C_Handle_t * pI2CHandle,uint8_t *pTxBuffer, uint32_t Len,uint8_t SlaveAddr,uint8_t Sr);

/**
 * @brief Receives data from an I2C slave using a blocking master transfer.
 * @pI2CHandle[in]		Pointer to the I2C handle
 * @pRxBuffer[in]		Buffer for received bytes
 * @Len[in]				Number of bytes to receive
 * @SlaveAddr[in]		7-bit I2C slave address
 * @Sr[in]				Repeated-start selection
 * @return				None
 */
void I2C_ReceiveData(I2C_Handle_t * pI2CHandle,uint8_t *pRxBuffer, uint32_t Len,uint8_t SlaveAddr,uint8_t Sr);

/**
 * @brief Starts a non-blocking I2C master transmit.
 * @pI2CHandle[in]		Pointer to the I2C handle
 * @pTxBuffer[in]		Buffer containing bytes to transmit
 * @Len[in]				Number of bytes to transmit
 * @SlaveAddr[in]		7-bit I2C slave address
 * @Sr[in]				Repeated-start selection
 * @return				Previous transfer state
 */
uint8_t I2C_MasterSendDataIT(I2C_Handle_t * pI2CHandle,uint8_t *pTxBuffer, uint32_t Len,uint8_t SlaveAddr,uint8_t Sr);

/**
 * @brief Starts a non-blocking I2C master receive.
 * @pI2CHandle[in]		Pointer to the I2C handle
 * @pRxBuffer[in]		Buffer for received bytes
 * @Len[in]				Number of bytes to receive
 * @SlaveAddr[in]		7-bit I2C slave address
 * @Sr[in]				Repeated-start selection
 * @return				Previous transfer state
 */
uint8_t I2C_ReceiveDataIT(I2C_Handle_t * pI2CHandle,uint8_t *pRxBuffer, uint32_t Len,uint8_t SlaveAddr,uint8_t Sr);

/**
 * @brief Closes an interrupt-driven receive and resets its handle state.
 * @pI2CHandle[in]		Pointer to the I2C handle
 * @return				None
 */
void I2C_CloseReceiveDate(I2C_Handle_t * pI2CHandle);

/**
 * @brief Closes an interrupt-driven transmit and resets its handle state.
 * @pI2CHandle[in]		Pointer to the I2C handle
 * @return				None
 */
void I2C_CloseSendDate(I2C_Handle_t * pI2CHandle);

/**
 * @brief Generates a STOP condition on the I2C bus.
 * @pI2Cx[in]			Base address of the I2C peripheral
 * @return				None
 */
void I2C_GenerateStopCondition(I2C_REGDEF *pI2Cx);



//IRQ Handling

/**
 * @brief Enables or disables an IRQ in the NVIC.
 * @IRQNumber[in]		IRQ number to configure
 * @EnorDi[in]			ENABLE to enable, DISABLE to disable
 * @return				None
 */
void I2C_IRQConfig(uint8_t IRQNumber,uint8_t EnorDi);

/**
 * @brief Sets the priority of an IRQ in the NVIC.
 * @IRQNumber[in]		IRQ number to configure
 * @IRQPriority[in]		Priority value to assign
 * @return				None
 */
void I2C_IRQPriorityConfig(uint8_t IRQNumber ,uint32_t IRQPriority);

/**
 * @brief Handles I2C event interrupts for the specified peripheral.
 * @pI2CHandle[in]		Pointer to the I2C handle
 * @return				None
 */
void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle);

/**
 * @brief Handles I2C error interrupts for the specified peripheral.
 * @pI2CHandle[in]		Pointer to the I2C handle
 * @return				None
 */
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle);


/*************************
*Application Call Back
*************************/
/**
 * @brief Application callback for I2C transfer events and errors.
 * @pI2Chandle[in]		Pointer to the I2C handle associated with the event
 * @AppEv[in]			Event or error code
 * @return				None
 */
void I2C_ApplicationEventCallback(I2C_Handle_t *pI2Chandle,uint8_t AppEv);




/*************************
*Other APIs
*************************/

/**
 * @brief Enables or disables the I2C peripheral.
 * @pI2Cx[in]			Base address of the I2C peripheral
 * @EnorDi[in]			ENABLE to enable, DISABLE to disable
 * @return				None
 */
void I2C_PeripheralControl(I2C_REGDEF *pI2Cx,uint8_t EnorDi);

/**
 * @brief Checks whether the specified I2C status flag is set.
 * @pI2Cx[in]			Base address of the I2C peripheral
 * @FlagName[in]		Status flag mask to check
 * @return				FLAG_SET or FLAG_RESET
 */
uint8_t I2C_GetFlagStatus(I2C_REGDEF * pI2Cx,uint32_t FlagName);

/**
 * @brief Enables or disables ACK generation.
 * @pI2Cx[in]			Base address of the I2C peripheral
 * @EnorDi[in]			I2C_ACK_ENABLE or I2C_ACK_DISABLE
 * @return				None
 */
void I2C_ManageAcking(I2C_REGDEF * pI2Cx,uint8_t EnorDi);



 /*************************
 * I2C status flags
 *************************/

/**
*@brief I2C status flag masks.
***/
#define I2C_FLAG_TXE		(1<<I2C_SR1_TXE)
#define I2C_FLAG_RXNE		(1<<I2C_SR1_RXNE)
#define I2C_FLAG_SB			(1<<I2C_SR1_SB)
#define I2C_FLAG_ADDR		(1<<I2C_SR1_ADDR)
#define I2C_FLAG_BTF		(1<<I2C_SR1_BTF)
#define I2C_FLAG_STOPF		(1<<I2C_SR1_STOPF)
#define I2C_FLAG_BERR		(1<<I2C_SR1_BERR)
#define I2C_FLAG_ARLO		(1<<I2C_SR1_ARLO)
#define I2C_FLAG_AF			(1<<I2C_SR1_AF)
#define I2C_FLAG_OVR		(1<<I2C_SR1_OVR)
#define I2C_FLAG_TIMEOUT	(1<<I2C_SR1_TIMEOUT)




/*************************
* I2C application events
*************************/

/* Event and error codes passed to I2C_ApplicationEventCallback. */
#define I2C_EV_TX_CMPLT		0
#define I2C_EV_RX_CMPLT		1
#define I2C_EV_STOP			2
#define I2C_ERROR_BERR		3
#define I2C_ERROR_ARLO		4
#define I2C_ERROR_AF		5
#define I2C_ERROR_OVR		6
#define I2C_ERROR_TIMEOUT	7
#define I2C_EV_REQ			8
#define I2C_EV_RCV			9









#endif /* INC_STM32F407XX_I2C_DRIVERS_H_ */
