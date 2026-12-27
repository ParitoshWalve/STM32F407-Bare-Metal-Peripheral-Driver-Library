/*
 * stm32f407xx_SPI_drivers.c
 *
 *  Created on: 03-Dec-2026
 *      Author: 91935
 */
#include "stm32f407xx.h"
#include "stm32f407xx_SPI_drivers.h"

/*********************************************************************
 * @SPI_PeriClockControl
 *
 * @This function enables or disables the peripheral clock for the given SPI peripheral.
 *
 * @pSPIx[in]			Base address of the SPI peripheral
 * @EnorDI[in]			ENABLE to enable the clock, DISABLE to disable it
 *
 *
 * @return				none
 *
 * @Note				none
 *
 *********************************************************************/

void SPI_PeriClockControl(SPI_REGDEF * pSPIx, uint32_t EnorDI){

	if(EnorDI==ENABLE){

		if(pSPIx==SPI1)SPI1_PLCK_EN();
		else if(pSPIx==SPI2)SPI2_PLCK_EN();
		else if(pSPIx==SPI3)SPI3_PLCK_EN();


	}
	else{

		if(pSPIx==SPI1)SPI1_PLCK_DI();
		else if(pSPIx==SPI2)SPI2_PLCK_DI();
		else if(pSPIx==SPI3)SPI3_PLCK_DI();

	}

}



/*********************************************************************
 * @SPI_Init
 *
 * @This function initializes the SPI peripheral using the supplied configuration.
 *
 * @pSPIHandle[in]		Pointer to the SPI handle and configuration
 *
 * @return				none
 *
 * @Note				none
 *
 *********************************************************************/
void SPI_Init(SPI_Handle_t * pSPIHandle){

	//Configure CR1 Register
	SPI_PeriClockControl(pSPIHandle->pSPIx,ENABLE);

	 uint32_t temp=0;

	 //1.configure mode
	 temp |= (pSPIHandle->SPI_PinConfig.SPI_DeviceMode)<<SPI_CR1_MSTR;

	 //2.Configure Bus Mode
	 if(pSPIHandle->SPI_PinConfig.SPI_BusConfig==SPI_BUS_CONFIG_FD){
		 //Bidi mode should be cleared
		 temp &=~(1<<SPI_CR1_BIDIMODE);
	 }else if(pSPIHandle->SPI_PinConfig.SPI_BusConfig==SPI_BUS_CONFIG_HD){
		 //Bidi mode should be SET
		 temp |= (1<<SPI_CR1_BIDIMODE);
	 }else if(pSPIHandle->SPI_PinConfig.SPI_BusConfig==SPI_BUS_CONFIG_SIMPLEX_RXONLY){
		 //Bidi  mode should be cleared
		 temp &=~(1<<SPI_CR1_BIDIMODE);
		 //RXOLNY bit should be set
		 temp &=~(1<<SPI_CR1_RXONLY);
	 }

	 //3.DFF
	 temp |= (pSPIHandle->SPI_PinConfig.SPI_DFF)<<SPI_CR1_DFF;

	 //CPOL
	 temp |= (pSPIHandle->SPI_PinConfig.SPI_CPOL)<<SPI_CR1_CPOL;

	 //CPHA
	 temp |= (pSPIHandle->SPI_PinConfig.SPI_CPHA)<<SPI_CR1_CPHA;

	 //SSM
	 temp |= (pSPIHandle->SPI_PinConfig.SPI_SSM)<<SPI_CR1_SSM;

	 //SclkSpeed
	 temp |= (pSPIHandle->SPI_PinConfig.SPI_SclkSpeed)<<SPI_CR1_BR;

	 pSPIHandle->pSPIx->SPI_CR1 = temp;

}


/*********************************************************************
 * @SPI_DeInit
 *
 * @This function resets the registers of the given SPI peripheral.
 *
 * @pSPIx[in]			Base address of the SPI peripheral
 *
 * @return				None
 *
 * @Note				None
 *
 *********************************************************************/
void SPI_DeInit(SPI_REGDEF * pSPIx){

		if (pSPIx == SPI1)SPI1_REG_RESET();
		else if(pSPIx==SPI2)SPI2_REG_RESET();
		else if(pSPIx==SPI3)SPI3_REG_RESET();

}

/*********************************************************************
 * @SPI_GetFlagStatus
 *
 * @This function checks whether the specified SPI status flag is set.
 *
 * @pSPIx[in]			Base address of the SPI peripheral
 * @FlagName[in]		Status flag mask to check
 *
 * @return				FLAG_SET if set, otherwise FLAG_RESET
 *
 * @Note				None
 *
 *********************************************************************/
uint8_t SPI_GetFlagStatus(SPI_REGDEF * pSPIx, uint32_t FlagName){
	if(pSPIx->SPI_SR & FlagName){
		return FLAG_SET;
	}
	return FLAG_RESET;
}

/*********************************************************************
 * @SPI_SendData
 *
 * @This Function sends Data
 *
 * @pSPIx[in]			Base address of the SPI peripheral
 * @pTxBuffer[in]		Buffer containing the bytes to transmit
 * @Len[in]				Number of bytes to transmit
 *
 * @return				none
 *
 * @Note				none
 *
 *Blocking API; waits until all data is transferred.
 *
 *********************************************************************/
void SPI_SendData(SPI_REGDEF * pSPIx, uint8_t *pTxBuffer,uint32_t Len){
	while(Len>0){

		//Wait until TXE is SET
		while(SPI_GetFlagStatus(pSPIx,SPI_TXE_FLAG)==FLAG_RESET);   //Polling Based

		//Check DFF bit
		if(pSPIx->SPI_CR1 & (1<<SPI_CR1_DFF)){
			//16 bit DFF
			pSPIx->SPI_DR= *((uint16_t*)pTxBuffer);  //type casting pointer to 16 bit and then derefrence
			Len--;
			Len--;
			(uint16_t*)pTxBuffer++;
		}else{
			//8 bit DFF
			pSPIx->SPI_DR= *pTxBuffer;
			Len--;
			pTxBuffer++;
		}

	}
}

/*********************************************************************
 * @SPI_PeripheralControl
 *
 * @This function enables or disables the SPI peripheral.
 *
 * @pSPIx[in]			Base address of the SPI peripheral
 * @EnorDi[in]			ENABLE to enable the peripheral, DISABLE to disable it
 *
 * @return				none
 *
 * @Note				none
 *
 *********************************************************************/
void SPI_PeripheralControl(SPI_REGDEF * pSPIx, uint8_t EnorDi){

	if(EnorDi==ENABLE)(pSPIx->SPI_CR1 |=(1<<SPI_CR1_SPE));
	else (pSPIx->SPI_CR1 &=~(1<<SPI_CR1_SPE));
}

/*********************************************************************
 * @SPI_SSIConfig
 *
 * @This function enables or disables the software slave-management internal select.
 *
 * @pSPIx[in]			Base address of the SPI peripheral
 * @EnorDi[in]			ENABLE to set SSI, DISABLE to clear it
 *
 * @return				none
 *
 * @Note				none
 *
 *********************************************************************/
void SPI_SSIConfig(SPI_REGDEF * pSPIx, uint8_t EnorDi){

	if(EnorDi==ENABLE)(pSPIx->SPI_CR1 |=(1<<SPI_CR1_SSI));
	else (pSPIx->SPI_CR1 &=~(1<<SPI_CR1_SSI));
}

/*********************************************************************
 * @SPI_SSOEConfig
 *
 * @This function enables or disables the SS output on the SPI peripheral.
 *
 * @pSPIx[in]			Base address of the SPI peripheral
 * @EnorDi[in]			ENABLE to set SSOE, DISABLE to clear it
 *
 * @return				none
 *
 * @Note				When Enable NSS automatically changes value based on SPE peripheral enable bit  SPI=1 :NSS=0 , SPI=0 : NSS=1
 *
 *********************************************************************/
void SPI_SSOEConfig(SPI_REGDEF * pSPIx, uint8_t EnorDi){

	if(EnorDi==ENABLE)(pSPIx->SPI_CR2 |=(1<<SPI_CR2_SSOE));
	else (pSPIx->SPI_CR2 &=~(1<<SPI_CR2_SSOE));
}

/*********************************************************************
 * @SPI_Receivedata
 *
 * @This function receives data from the SPI peripheral using a blocking transfer.
 *
 * @pSPIx[in]			Base address of the SPI peripheral
 * @pRxBuffer[in]		Buffer to store the received bytes
 * @Len[in]				Number of bytes to receive
 *
 * @return				none
 *
 * @Note				none
 *
 *Blocking API; waits until all data is received.
 *
 *********************************************************************/
void SPI_Receivedata(SPI_REGDEF * pSPIx, uint8_t *pRxBuffer,uint32_t Len){

	while(Len>0){

	   //wait until SPI_SR_RXNE is set
		while(SPI_GetFlagStatus(pSPIx,SPI_RXNE_FLAG)==FLAG_RESET);

		// check DFF Bit
		if(pSPIx->SPI_CR1 & (1<<SPI_CR1_DFF)){
			*((uint16_t*)pRxBuffer)=pSPIx->SPI_DR;
			Len--;
			Len--;
			(uint16_t*)pRxBuffer++;

		}else{
			*pRxBuffer=pSPIx->SPI_DR;
			Len--;
			pRxBuffer++;

		}

	}

}

//SPI IRQ		SPI IRQ			SPI IRQ			SPI IRQ



/*********************************************************************
 * @SPI_IRQInterruptConfig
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
void SPI_IRQInterruptConfig(uint8_t IRQNumber,uint8_t EnorDi){

	if(EnorDi==ENABLE){
		if(IRQNumber<=31) (*NVIC_ISER0 &=~(1<<IRQNumber));
		else if(IRQNumber>31 && IRQNumber<64)(*NVIC_ISER1 &=~(1<<IRQNumber%32));
		else if(IRQNumber>63 && IRQNumber<96)(*NVIC_ISER2 &=~(1<<IRQNumber%64));
	}else{
		if(IRQNumber<=31) (*NVIC_ISER0 &=~(1<<IRQNumber));
		else if(IRQNumber>31 && IRQNumber<64)(*NVIC_ISER1 &=~(1<<IRQNumber%32));
		else if(IRQNumber>63 && IRQNumber<96)(*NVIC_ISER2 &=~(1<<IRQNumber%64));

	}

}
/*********************************************************************
 * @SPI_IRQPriorityConfig
 *
 * @This function sets the priority of the specified IRQ.
 *
 * @IRQNumber[in]		IRQ number to configure
 * @IRQPriority[in]		Priority value to assign to the IRQ
 *
 * @return				None
 *
 * @Note				None
 *
 *********************************************************************/
void SPI_IRQPriorityConfig(uint8_t IRQNumber ,uint32_t IRQPriority){

	//1.lets find out ipr register
	uint8_t iprx=IRQNumber/4;
	uint8_t iprx_section = IRQNumber %4;
	uint8_t shift_amount= (8 * iprx_section)+(8-NO_PR_BITS_IMPLIMENTED);
	*(NVIC_PR_BASEADDR + iprx) |= (IRQPriority << shift_amount);

}




/*********************************************************************
 * @SPI_SendDataIT
 *
 * @This Function sends Data using interrupt
 *
 * @pSPIHandle[in]		Pointer to the SPI handle
 * @pTxBuffer[in]		Buffer containing the bytes to transmit
 * @Len[in]				Number of bytes to transmit
 *
 * @return				Previous transmit state
 *
 * @Note				none
 *
 *Non-Blocking API to send data
 *
 *********************************************************************/
uint8_t SPI_SendDataIT(SPI_Handle_t * pSPIHandle,uint8_t * pTxBuffer, uint32_t Len){

	uint8_t state=pSPIHandle->TxState;
	if(state !=SPI_BUSY_IN_TX){
		//1.Save Tx buffer adress and Len in global variable
		pSPIHandle->pTxBuffer=pTxBuffer;
		pSPIHandle->TxLen=Len;

		//2.Mark SPI State as busy in transmissin
		pSPIHandle->TxState=SPI_BUSY_IN_TX;

		//3.Enable the TXEIE control bit to get interrupt whenever TXE flag is set in SR
		pSPIHandle->pSPIx->SPI_CR2 |= (1<<SPI_CR2_TXEIE);

		//4.Data Transmission will be handle by ISR code
 	}

	return state;
}


/*********************************************************************
 * @SPI_ReceiveDataIT
 *
 * @This Function Receive Data using Interrupt
 *
 * @pSPIHandle[in]		Pointer to the SPI handle
 * @pRxBuffer[in]		Buffer to store the received bytes
 * @Len[in]				Number of bytes to receive
 *
 * @return				Previous receive state
 *
 * @Note				none
 *
 *Non-Blocking API
 *
 *********************************************************************/
uint8_t SPI_ReceiveDataIT(SPI_Handle_t * pSPIHandle,uint8_t * pRxBuffer, uint32_t Len){

	uint8_t state=pSPIHandle->RxState;
	if(state !=SPI_BUSY_IN_RX){
		//1.Save Rx buffer adress and Len in global variable
		pSPIHandle->pRxBuffer=pRxBuffer;
		pSPIHandle->RxLen=Len;

		//2.Mark SPI State as busy in Receive
		pSPIHandle->RxState=SPI_BUSY_IN_RX;

		//3.Enable the RXNEIE control bit to get interrupt whenever RXNE flag is set in SR
		pSPIHandle->pSPIx->SPI_CR2 |= (1<<SPI_CR2_RXNEIE);

		//4.Data Transmission will be handle by ISR code
 	}

	return state;


}

static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pSPIhandle){

	uint8_t temp;
	//Clear OVR FLAG
	if(pSPIhandle->TxState != SPI_BUSY_IN_TX){
		temp= pSPIhandle->pSPIx->SPI_DR;
		temp= pSPIhandle->pSPIx->SPI_SR;

	}
	(void)temp;
	//Inform Application
	SPI_ApplicationEventCallback(pSPIhandle,SPI_EVENT_OVR_ERR);
}


static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIhandle){

	if(pSPIhandle->pSPIx->SPI_CR1 & (1<<SPI_CR1_DFF)){
		pSPIhandle->pSPIx->SPI_DR=*((uint16_t*)pSPIhandle->pTxBuffer);
		pSPIhandle->TxLen--;
		pSPIhandle->TxLen--;
		(uint16_t*)pSPIhandle->pTxBuffer++;

	}else{
		pSPIhandle->pSPIx->SPI_DR=*(pSPIhandle->pTxBuffer);
		pSPIhandle->TxLen--;
		pSPIhandle->pTxBuffer++;
	}

	if(!pSPIhandle->TxLen){
		//close SPI Transmission and inform application
		SPI_CloseTransmission(pSPIhandle);

		SPI_ApplicationEventCallback(pSPIhandle,SPI_EVENT_TX_CMPLT);
	}

}



static void spi_rxe_interrupt_handle(SPI_Handle_t *pSPIhandle){

	if(pSPIhandle->pSPIx->SPI_CR1 & (1<<SPI_CR1_DFF)){
		*((uint16_t*)pSPIhandle->pRxBuffer)=pSPIhandle->pSPIx->SPI_DR;
		pSPIhandle->RxLen--;
		pSPIhandle->RxLen--;
		(uint16_t*)pSPIhandle->pRxBuffer++;

	}else{
		*(pSPIhandle->pRxBuffer)=pSPIhandle->pSPIx->SPI_DR;
		pSPIhandle->RxLen--;
		pSPIhandle->pRxBuffer++;
	}

	if(!pSPIhandle->RxLen){
		//close SPI Transmission and inform application
		SPI_CloseReception(pSPIhandle);
		SPI_ApplicationEventCallback(pSPIhandle,SPI_EVENT_RX_CMPLT);
	}

}


/*********************************************************************
 * @SPI_IRQHandling
 *
 * @This function handles enabled SPI transmit, receive, and error interrupts.
 *
 * @pSPIhandle[in]		Pointer to the SPI handle for the interrupting peripheral
 *
 * @return				None
 *
 * @Note				Call from the corresponding SPI IRQ handler.
 *
 *********************************************************************/
void SPI_IRQHandling(SPI_Handle_t *pSPIhandle){


	uint8_t temp1,temp2;
	//check for TXE
	temp1=pSPIhandle->pSPIx->SPI_SR & (1<<SPI_SR_TXE);
	temp2=pSPIhandle->pSPIx->SPI_CR2 & (1<<SPI_CR2_TXEIE);

	if(temp1 && temp2){

	spi_txe_interrupt_handle(pSPIhandle);

	}


	//check for RXNE
	temp1=pSPIhandle->pSPIx->SPI_SR & (1<<SPI_SR_RXNE);
	temp2=pSPIhandle->pSPIx->SPI_CR2 & (1<<SPI_CR2_RXNEIE);

	if(temp1 && temp2){

		spi_rxe_interrupt_handle(pSPIhandle);

	}


	//check for OVR
	temp1=pSPIhandle->pSPIx->SPI_SR & (1<<SPI_SR_OVR);
	temp2=pSPIhandle->pSPIx->SPI_CR2 & (1<<SPI_CR2_ERRIE);

	if(temp1 && temp2){

	spi_ovr_err_interrupt_handle(pSPIhandle);

	}

}








/*********************************************************************
 * @SPI_ClearOVRFlag
 *
 * @This function clears the SPI overrun flag by reading the data and status registers.
 *
 * @pSPIx[in]			Base address of the SPI peripheral
 *
 * @return				None
 *
 * @Note				None
 *
 *********************************************************************/
void SPI_ClearOVRFlag(SPI_REGDEF * pSPIx){

	uint8_t temp;
	temp = pSPIx->SPI_DR;
	temp = pSPIx->SPI_SR;
	(void)temp;

}



/*********************************************************************
 * @SPI_CloseTransmission
 *
 * @This function disables transmit interrupts and resets the transmit state.
 *
 * @pSPIHandle[in]		Pointer to the SPI handle
 *
 * @return				None
 *
 * @Note				None
 *
 *********************************************************************/
void SPI_CloseTransmission(SPI_Handle_t * pSPIHandle){
	//close SPI Transmission and inform application
	pSPIHandle->pSPIx->SPI_CR2 &=~(1<<SPI_CR2_TXEIE);
	pSPIHandle->pTxBuffer=NULL;
	pSPIHandle->TxLen=0;
	pSPIHandle->TxState=SPI_READY;

}




/*********************************************************************
 * @SPI_CloseReception
 *
 * @This function disables receive interrupts and resets the receive state.
 *
 * @pSPIHandle[in]		Pointer to the SPI handle
 *
 * @return				None
 *
 * @Note				None
 *
 *********************************************************************/
void SPI_CloseReception(SPI_Handle_t * pSPIHandle){
	pSPIHandle->pSPIx->SPI_CR2 &=~(1<<SPI_CR2_RXNEIE);
	pSPIHandle->pRxBuffer=NULL;
	pSPIHandle->RxLen=0;
	pSPIHandle->RxState=SPI_READY;

}



/*********************************************************************
 * @SPI_ApplicationEventCallback
 *
 * @This weak callback is invoked when an SPI transfer event or error occurs.
 *
 * @pSPIhandle[in]		Pointer to the SPI handle associated with the event
 * @AppEv[in]			Application event code
 *
 * @return				None
 *
 * @Note				Override this function in the application as needed.
 *
 *********************************************************************/
__attribute__((weak)) void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIhandle,uint8_t AppEv){

	//This is weak implementation



}
