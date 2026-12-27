/*
 * stm32f407xx_I2C_drivers.c
 *
 *  Created on: 12-Dec-2026
 *      Author: 91935
 */


#include "stm32f407xx.h"
#include "stm32f407xx_I2C_driver.h"

static 	void I2C_GenerateStartCondition(I2C_REGDEF *pI2Cx);
static 	void I2C_ExecuteAddressPhase(I2C_REGDEF *pI2Cx,uint8_t SlaveAddr,uint8_t ReorWr);
static void I2C_ClearADDRFlag(I2C_Handle_t * pI2CHandle);
static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle);
static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle);



static void I2C_GenerateStartCondition(I2C_REGDEF *pI2Cx){
	pI2Cx->I2C_CR1 |= (1<<I2C_CR1_START);
}

static 	void I2C_ExecuteAddressPhase(I2C_REGDEF *pI2Cx,uint8_t SlaveAddr,uint8_t ReorWr){

	//Shift Slave Address by 1 Bit to add r/w bit
	SlaveAddr = SlaveAddr <<1;

	if(ReorWr==I2C_WRITE_BIT){
		SlaveAddr &=~(1);	// 8 bit =0(w)
		pI2Cx->I2C_DR=SlaveAddr;
	}else{
		SlaveAddr |=(1);	// 8 bit =1(r)
		pI2Cx->I2C_DR=SlaveAddr;
	}
}

static void I2C_ClearADDRFlag(I2C_Handle_t * pI2CHandle){

	if(pI2CHandle->pI2Cx->I2C_SR2 &(1<<I2C_SR2_MSL)){
		//Device is in Master Mode

		if(pI2CHandle->TxRxState==I2C_BUSY_IN_RX){
			if(pI2CHandle->RxSize==1){

				//first disable the ACK
				I2C_ManageAcking(pI2CHandle->pI2Cx,DISABLE);
			}
				//clear the ADDR FLAG
				//Read SR1 and SR2 to clear ADDR FLAG
				uint32_t temp=pI2CHandle->pI2Cx->I2C_SR1;
				temp=pI2CHandle->pI2Cx->I2C_SR2;
				(void)temp;

		}else{

			//Read SR1 and SR2 to clear ADDR FLAG
			uint32_t temp=pI2CHandle->pI2Cx->I2C_SR1;
			temp=pI2CHandle->pI2Cx->I2C_SR2;
			(void)temp;
		}
	}else{
		//Device is in slave mode
		//Read SR1 and SR2 to clear ADDR FLAG
		uint32_t temp=pI2CHandle->pI2Cx->I2C_SR1;
		temp=pI2CHandle->pI2Cx->I2C_SR2;
		(void)temp;
	}
}

/*********************************************************************
 * @I2C_GenerateStopCondition
 *
 * @This function generates a STOP condition on the I2C bus.
 *
 * @pI2Cx[in]			Base address of the I2C peripheral
 *
 * @return				None
 *
 * @Note				None
 *
 *********************************************************************/
void I2C_GenerateStopCondition(I2C_REGDEF *pI2Cx){

	pI2Cx->I2C_CR1 |= (1<<I2C_CR1_STOP);


}

/*********************************************************************
 * @I2C_PeriClockControl
 *
 * @This function enables or disables the peripheral clock for the given I2C peripheral.
 *
 * @pI2Cx[in]			Base address of the I2C peripheral
 * @EnorDi[in]			ENABLE to enable the clock, DISABLE to disable it
 *
 *
 * @return				none
 *
 * @Note				none
 *
 *********************************************************************/
void I2C_PeriClockControl(I2C_REGDEF * pI2Cx, uint32_t EnorDi){

	if(EnorDi==ENABLE) {
		if(pI2Cx==I2C1)I2C1_PLCK_EN();
		else if(pI2Cx==I2C2)I2C2_PLCK_EN();
		else if(pI2Cx==I2C3)I2C3_PLCK_EN();

	}
	else {
		if(pI2Cx==I2C1)I2C1_PLCK_DI();
		else if(pI2Cx==I2C2)I2C2_PLCK_DI();
		else if(pI2Cx==I2C3)I2C3_PLCK_DI();	}
}


/*********************************************************************
 * @I2C_PeripheralControl
 *
 * @This function enables or disables the I2C peripheral.
 *
 * @pI2Cx[in]			Base address of the I2C peripheral
 * @EnorDi[in]			ENABLE to enable the peripheral, DISABLE to disable it
 *
 * @return				None
 *
 * @Note				none
 *
 *********************************************************************/
void I2C_PeripheralControl(I2C_REGDEF *pI2Cx,uint8_t EnorDi){

	if(EnorDi==ENABLE)(pI2Cx->I2C_CR1 |= (1<<I2C_CR1_PE));
	else (pI2Cx->I2C_CR1 &=~ (1<<I2C_CR1_PE));

}

/*********************************************************************
 * @RCC_GetPLLOutputClock
 *
 * @This function returns the PLL output clock frequency.
 *
 * @return				PLL output frequency in Hz
 *
 * @Note				The current implementation returns 0.
 *
 *********************************************************************/
uint32_t RCC_GetPLLOutputClock(){
	return 0;
}

/*********************************************************************
 * @RCC_GetPCK1Value
 *
 * @This function calculates and returns the APB1 peripheral clock frequency.
 *
 * @return				APB1 clock frequency in Hz
 *
 * @Note				None
 *
 *********************************************************************/
uint32_t RCC_GetPCK1Value(void){

	uint32_t pclk1,SystemClk;
	uint32_t clksrc,temp,ahbpc,apb1pc;
	clksrc= ((RCC->CFGR >> 2) & 0x3);

	if(clksrc==0)SystemClk=16000000;
	else if (clksrc==1)SystemClk=8000000;
	else if(clksrc==2)SystemClk=RCC_GetPLLOutputClock();

	temp=((RCC->CFGR >>4) & 0xF);

	if(temp<8)ahbpc=1;
	else if (temp==8)ahbpc=2;
	else if (temp==9)ahbpc=4;
	else if (temp==10)ahbpc=8;
	else if (temp==11)ahbpc=16;
	else if (temp==12)ahbpc=64;
	else if (temp==13)ahbpc=128;
	else if (temp==14)ahbpc=256;
	else if (temp==15)ahbpc=512;

	temp=0;
	temp=((RCC->CFGR >>10) & 0x7);
	if(temp<4)apb1pc=1;
	else if (temp==4)apb1pc=2;
	else if (temp==5)apb1pc=4;
	else if (temp==6)apb1pc=8;
	else if (temp==7)apb1pc=16;

	pclk1=(SystemClk/ahbpc)/apb1pc;

	return pclk1;
}

/**************Ini, DeIni API***************Ini, DeIniClock API*********************/
/*********************************************************************
 * @I2C_Init
 *
 * @This function initializes the I2C peripheral using the supplied configuration.
 *
 * @pI2C_Handle[in]		Pointer to the I2C handle and configuration
 *
 * @return				none
 *
 * @Note				none
 *
 *********************************************************************/

void I2C_Init(I2C_Handle_t * pI2C_Handle){

	//Enable Peripheral Clock
	I2C_PeriClockControl(pI2C_Handle->pI2Cx,ENABLE);

	//Note:Peripheral should be disable while configuring below parameters

	//5.Rise Time(Slew Rate)


	uint32_t temp=0;

	//Enable ACK
	I2C_ManageAcking(pI2C_Handle->pI2Cx,ENABLE);
	//temp |= pI2C_Handle->I2C_Config.I2C_ACKControl << I2C_CR1_ACK;
	//pI2C_Handle->pI2Cx->I2C_CR1 =temp;

	//Configure the FREQ Field of CR2
	temp=0;
	temp= RCC_GetPCK1Value()/1000000U;
	pI2C_Handle->pI2Cx->I2C_CR2 |= (temp & 0x3F);

	//I2C_OAR1 used to store slave adress
	temp=0;
	temp=pI2C_Handle->I2C_Config.I2C_DeviceAddress<<1;
	temp |= (1<<14); // Mentioned in Reference manual to SET this bit as 1
	pI2C_Handle->pI2Cx->I2C_OAR1 |=temp;


	//CCR Calculations
	uint16_t ccr_value=0;
	temp=0;
	if(pI2C_Handle->I2C_Config.I2C_SCLSpeed==I2C_SCL_SPEED_SM){
		//Standard Mode
		ccr_value=RCC_GetPCK1Value()/(2*pI2C_Handle->I2C_Config.I2C_SCLSpeed);
		temp |= (ccr_value & 0xFFF);
	}else{

		//Fast Mode
		temp=0;
		// Configure Mode of CCR Register 15 bit
		temp |= (1<<15);

		//Configure Duty Cycle
		temp |= (pI2C_Handle->I2C_Config.I2C_FMDutyCycle<<14);

		//Calculation of CCR Value
		if(pI2C_Handle->I2C_Config.I2C_FMDutyCycle==I2C_SCL_SPEED_FM2K){
			ccr_value=RCC_GetPCK1Value()/(3*pI2C_Handle->I2C_Config.I2C_SCLSpeed);

		}else{
			ccr_value=RCC_GetPCK1Value()/(25*pI2C_Handle->I2C_Config.I2C_SCLSpeed);

		}

		temp |= (ccr_value & 0xFFF);

	}

	pI2C_Handle->pI2Cx->I2C_CCR |=temp;

	//TRISE Configurations
	if(pI2C_Handle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM){

		//Standard Mode
		temp= (RCC_GetPCK1Value()/1000000U)+1;

	}else{

		temp= (RCC_GetPCK1Value()*300/1000000U)+1;

	}

	pI2C_Handle->pI2Cx->I2C_TRISE = (temp & 0x3F);

}






/*********************************************************************
 * @I2C_DeInit
 *
 * @This function resets the registers of the given I2C peripheral.
 *
 * @pI2Cx[in]			Base address of the I2C peripheral
 *
 * @return				None
 *
 * @Note				None
 *
 *********************************************************************/
void I2C_DeInit(I2C_REGDEF * pI2Cx){

		if (pI2Cx == I2C1)I2C1_REG_RESET();
		else if (pI2Cx == I2C2)I2C2_REG_RESET();
		else if (pI2Cx == I2C3)I2C3_REG_RESET();

}

/*********************************************************************
 * @I2C_GetFlagStatus
 *
 * @This function checks whether the specified I2C status flag is set.
 *
 * @pI2Cx[in]			Base address of the I2C peripheral
 * @FlagName[in]		Status flag mask to check
 *
 * @return				FLAG_SET if set, otherwise FLAG_RESET
 *
 * @Note				None
 *
 *********************************************************************/
uint8_t I2C_GetFlagStatus(I2C_REGDEF * pI2Cx,uint32_t FlagName){

		if(pI2Cx->I2C_SR1 & FlagName){
			return FLAG_SET;
		}
		return FLAG_RESET;

}


/*********************************************************************
 * @I2C_ManageAcking
 *
 * @This function enables or disables ACK generation by the I2C peripheral.
 *
 * @pI2Cx[in]			Base address of the I2C peripheral
 * @EnorDi[in]			I2C_ACK_ENABLE or I2C_ACK_DISABLE
 *
 * @return				None
 *
 * @Note				None
 *
 *********************************************************************/
void I2C_ManageAcking(I2C_REGDEF * pI2Cx,uint8_t EnorDi){

	if(EnorDi==I2C_ACK_ENABLE){
		pI2Cx->I2C_CR1 |= (1<<I2C_CR1_ACK);
	}else{
		pI2Cx->I2C_CR1 &=~ (1<<I2C_CR1_ACK);
	}
}



/**************IRQ API***************IRQ API*********************/

/*********************************************************************
 * @I2C_IRQConfig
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
void I2C_IRQConfig(uint8_t IRQNumber,uint8_t EnorDi){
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
 * @I2C_IRQPriorityConfig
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

void I2C_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority){

	uint8_t iprx=IRQNumber / 4;
	uint8_t iprx_sec = IRQNumber %4;
	uint8_t shiftamount=((8*iprx_sec) + (8-NO_PR_BITS_IMPLIMENTED));
	*(NVIC_PR_BASEADDR + iprx) |= (IRQPriority << (shiftamount));

}

/*********************************************************************
 * @I2C_MasterSendData
 *
 * @This function sends data to an I2C slave using a blocking transfer.
 *
 * @pI2CHandle[in]		Pointer to the I2C handle
 * @pTxBuffer[in]		Buffer containing the bytes to transmit
 * @Len[in]				Number of bytes to transmit
 * @SlaveAddr[in]		7-bit I2C slave address
 * @Sr[in]				Repeated-start control (I2C_ENABLE_SR or I2C_DISABLE_SR)
 *
 * @return				None
 *
 * @Note				none
 *
 *********************************************************************/
void I2C_MasterSendData(I2C_Handle_t * pI2CHandle,uint8_t *pTxBuffer, uint32_t Len,uint8_t SlaveAddr,uint8_t Sr){

	//1.Generate the Start Condition
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	//2.Confirm that start generation is completed by checking the SB Flag in SR1 (Note: Until SB is Cleared CLK will be stretched)
	while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_SB));

	//Note: SB is Reset by Reading SR1 register and writing in DR Register

	//3.Send the address of slave with r/w bit set to 0(w)(total 8 bit)
	I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx,SlaveAddr,I2C_WRITE_BIT);

	//4. Confirm the address is completed buy checking ADDR flag in SR1
	while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_ADDR)){}
	//Clear ADDR FLAG

	//5.Clear ADDR FLAG
	I2C_ClearADDRFlag(pI2CHandle);

		//Send Data until length Len becomes zero
	while(Len>0){

			while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_TXE));
			pI2CHandle->pI2Cx->I2C_DR= *pTxBuffer;
			pTxBuffer++;
			Len--;
		}

		//7. When Len becomes zero wait until TXE=1 and BTF=1 before generating the STOP condition
		//These means both SR and DR are empty and we can close the transmission
		// When BTF =1 SCL will be stretched

		while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_TXE));
		while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_BTF));

		//8.Generate Stop Condition , automatically clears BTF
		if(Sr==I2C_DISABLE_SR){
			I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
		}


}


/*********************************************************************
 * @I2C_ReceiveData
 *
 * @This function receives data from an I2C slave using a blocking transfer.
 *
 * @pI2CHandle[in]		Pointer to the I2C handle
 * @pRxBuffer[in]		Buffer to store the received bytes
 * @Len[in]				Number of bytes to receive
 * @SlaveAddr[in]		7-bit I2C slave address
 * @Sr[in]				Repeated-start control (I2C_ENABLE_SR or I2C_DISABLE_SR)
 *
 * @return				None
 *
 * @Note				None
 *
 *********************************************************************/
void I2C_ReceiveData(I2C_Handle_t * pI2CHandle,uint8_t *pRxBuffer, uint32_t Len,uint8_t SlaveAddr,uint8_t Sr){

	//1.Generate START Condition
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	//2.Confirm that start generation completed by checking the SB flag in SR1
	//Note: Until SB is cleared SCL will be stretched
	while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_SB));

	//3.Send the address with r/w bit set 1(R)
	I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx,SlaveAddr,I2C_READ_BIT);

	//4.Wait until Address phase is completed by checking the ADDR register
	while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_ADDR));

	//Only have to receive 1 byte of data
	if(Len==1){

		//Disable ACK bit
		I2C_ManageAcking(pI2CHandle->pI2Cx,I2C_ACK_DISABLE);


		//clear the ADDR flag
		I2C_ClearADDRFlag(pI2CHandle);

		//wait until RXNE becomes 1
		while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_RXNE));

		//Generate Stop Condition
		if(Sr==I2C_DISABLE_SR)I2C_GenerateStopCondition(pI2CHandle->pI2Cx);


		*pRxBuffer=pI2CHandle->pI2Cx->I2C_DR ;

	}


	//Procedure to read data from slave when Len>0
	if(Len>1){

		//clear the ADDR flag
		I2C_ClearADDRFlag(pI2CHandle);

		//Read data until Len becomes 1
		for(uint32_t i=Len;i>0;i--){

			//Wait Until RXNE Becomes 1
			while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_RXNE));


			//Last two bytes are remaining
			if(i==2){
				//Disable ACK bit
				I2C_ManageAcking(pI2CHandle->pI2Cx,I2C_ACK_DISABLE);

				//Generate Stop Condition
				if(Sr==I2C_DISABLE_SR)I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

			}

			//read data
			*pRxBuffer=pI2CHandle->pI2Cx->I2C_DR ;
			pRxBuffer++;

		}


	}

	//re-enable ACKing
	if(pI2CHandle->I2C_Config.I2C_ACKControl==I2C_ACK_ENABLE){
		I2C_ManageAcking(pI2CHandle->pI2Cx,I2C_ACK_ENABLE);

	}


}

/*********************************************************************
 * @I2C_MasterSendDataIT
 *
 * @This function starts a non-blocking I2C master transmit.
 *
 * @pI2CHandle[in]		Pointer to the I2C handle
 * @pTxBuffer[in]		Buffer containing the bytes to transmit
 * @Len[in]				Number of bytes to transmit
 * @SlaveAddr[in]		7-bit I2C slave address
 * @Sr[in]				Repeated-start control (I2C_ENABLE_SR or I2C_DISABLE_SR)
 *
 * @return				Previous transfer state
 *
 * @Note				Completion is reported through I2C_ApplicationEventCallback.

 */
uint8_t  I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pTxBuffer, uint32_t Len,uint8_t SlaveAddr,uint8_t Sr)
{




	uint8_t busystate = pI2CHandle->TxRxState;

	if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		pI2CHandle->TxBuffer = pTxBuffer;
		pI2CHandle->TxLen = Len;
		pI2CHandle->TxRxState =I2C_BUSY_IN_TX;
		pI2CHandle->DevAddr =SlaveAddr ;
		pI2CHandle->Sr = Sr;

		//Implement code to Generate START Condition
		I2C_GenerateStartCondition(pI2CHandle->pI2Cx);


		//Implement the code to enable ITBUFEN Control Bit
		pI2CHandle->pI2Cx->I2C_CR2 |= ( 1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable ITEVFEN Control Bit
		pI2CHandle->pI2Cx->I2C_CR2 |= ( 1 << I2C_CR2_ITEVTEN);

		//Implement the code to enable ITERREN Control Bit
		pI2CHandle->pI2Cx->I2C_CR2 |= ( 1 << I2C_CR2_ITERREN);

	}

	return busystate;

}

/*********************************************************************
 * @I2C_ReceiveDataIT
 *
 * @This function starts a non-blocking I2C master receive.
 *
 * @pI2CHandle[in]		Pointer to the I2C handle
 * @pRxBuffer[in]		Buffer to store the received bytes
 * @Len[in]				Number of bytes to receive
 * @SlaveAddr[in]		7-bit I2C slave address
 * @Sr[in]				Repeated-start control (I2C_ENABLE_SR or I2C_DISABLE_SR)
 *
 * @return				Previous transfer state
 *
 * @Note				Completion is reported through I2C_ApplicationEventCallback.

 */
uint8_t I2C_ReceiveDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pRxBuffer, uint32_t Len, uint8_t SlaveAddr,uint8_t Sr)
{

	uint8_t busystate = pI2CHandle->TxRxState;

	if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		pI2CHandle->RxBuffer= pRxBuffer;
		pI2CHandle->RxLen =Len ;
		pI2CHandle->TxRxState = I2C_BUSY_IN_RX;
		pI2CHandle->RxSize = Len; //Rxsize is used in the ISR code to manage the data reception
		pI2CHandle->DevAddr = SlaveAddr;
		pI2CHandle->Sr = Sr;

		//Implement code to Generate START Condition
		I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

		//Implement the code to enable ITBUFEN Control Bit
		pI2CHandle->pI2Cx->I2C_CR2 |= ( 1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable ITEVFEN Control Bit
		pI2CHandle->pI2Cx->I2C_CR2 |= ( 1 << I2C_CR2_ITEVTEN);

		//Implement the code to enable ITERREN Control Bit
		pI2CHandle->pI2Cx->I2C_CR2 |= ( 1 << I2C_CR2_ITERREN);
	}

	return busystate;
}


static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle){
	if(pI2CHandle->TxLen>0){

		//1.Load Data in I2C_DR
		pI2CHandle->pI2Cx->I2C_DR=*(pI2CHandle->TxBuffer);
		//2.Decrement the TxLen
		pI2CHandle->TxLen--;

		//3.increment the buffer address
		pI2CHandle->TxBuffer++;

	}
}

/*********************************************************************
 * @I2C_CloseReceiveDate
 *
 * @This function disables receive interrupts and resets the receive state.
 *
 * @pI2CHandle[in]		Pointer to the I2C handle
 *
 * @return				None
 *
 * @Note				None
 *
 *********************************************************************/
void I2C_CloseReceiveDate(I2C_Handle_t * pI2CHandle){
	//Disable ITBUFEN
	pI2CHandle->pI2Cx->I2C_CR2 &=~(1<<I2C_CR2_ITBUFEN);

	//Disable ITEVTEEN
	pI2CHandle->pI2Cx->I2C_CR2 &=~(1<<I2C_CR2_ITEVTEN);

	pI2CHandle->TxRxState=I2C_READY;
	pI2CHandle->RxBuffer=NULL;
	pI2CHandle->RxLen=0;

	pI2CHandle->RxSize=0;
	if(pI2CHandle->I2C_Config.I2C_ACKControl==ENABLE)I2C_ManageAcking(pI2CHandle->pI2Cx,ENABLE);
}

/*********************************************************************
 * @I2C_CloseSendDate
 *
 * @This function disables transmit interrupts and resets the transmit state.
 *
 * @pI2CHandle[in]		Pointer to the I2C handle
 *
 * @return				None
 *
 * @Note				None
 *
 *********************************************************************/
void I2C_CloseSendDate(I2C_Handle_t * pI2CHandle){
	//Disable ITBUFEN
	pI2CHandle->pI2Cx->I2C_CR2 &=~(1<<I2C_CR2_ITBUFEN);

	//Disable ITEVTEEN
	pI2CHandle->pI2Cx->I2C_CR2 &=~(1<<I2C_CR2_ITEVTEN);

	pI2CHandle->TxRxState=I2C_READY;
	pI2CHandle->TxBuffer=NULL;
	pI2CHandle->TxLen=0;
}


static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle){
	//Check for Len=1
	if(pI2CHandle->RxSize==1){

		*pI2CHandle->RxBuffer=pI2CHandle->pI2Cx->I2C_DR;
		pI2CHandle->RxLen--;
	}

	if(pI2CHandle->RxSize>1){
		if(pI2CHandle->RxLen ==2){
			//clear ACK bit
			I2C_ManageAcking(pI2CHandle->pI2Cx,DISABLE);
		}
		//Read DR
		*pI2CHandle->RxBuffer=pI2CHandle->pI2Cx->I2C_DR;
		 pI2CHandle->RxLen--;
		 pI2CHandle->RxBuffer++;

	}

	if(pI2CHandle->RxLen ==0){

		//close the I2C data and notify the application

		//1,Generate stop condition
		if(pI2CHandle->Sr == I2C_DISABLE_SR) I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

		//2.Close I2C Rx
		I2C_CloseReceiveDate(pI2CHandle);

		//3.Notify the application
		I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_RX_CMPLT);
	}
}


/*********************************************************************
 * @I2C_EV_IRQHandling
 *
 * @This function handles I2C event interrupts for the specified peripheral.
 *
 * @pI2CHandle[in]		Pointer to the I2C handle for the interrupting peripheral
 *
 * @return				None
 *
 * @Note				Call from the corresponding I2C event IRQ handler.
 *
 *********************************************************************/
void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle){

	//Interrupt handling for both Master and slave


	uint32_t temp1,temp2,temp3;

	temp1= pI2CHandle->pI2Cx->I2C_CR2 &(1 << I2C_CR2_ITEVTEN);
	temp2= pI2CHandle->pI2Cx->I2C_CR2 &(1 << I2C_CR2_ITBUFEN);
	temp3= pI2CHandle->pI2Cx->I2C_SR1 &(1 << I2C_SR1_SB);

	//1.Handle for interrupt generated by SB event
	//Note:SB Flag is only applicable in Master

	if(temp1 && temp3){

		//SB flag is SET
		//This block will not be executed in slave mode, as SB bit only SET when it is in MASTER Mode
		//In this we will execute address phase
		if(pI2CHandle->TxRxState==I2C_BUSY_IN_TX){

			I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx,pI2CHandle->DevAddr,I2C_WRITE_BIT);

		}else if(pI2CHandle->TxRxState==I2C_BUSY_IN_RX){

			I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx,pI2CHandle->DevAddr,I2C_READ_BIT);
		}

	}


	temp3= pI2CHandle->pI2Cx->I2C_SR1 &(1 << I2C_SR1_ADDR);

	//2.Handle for interrupt generated by ADDR event
	//Master=Address is Sent, Slave =Address is Matched

	if(temp1 && temp3){

		//ADDR Flag is SET

		I2C_ClearADDRFlag(pI2CHandle);


	}


	temp3= pI2CHandle->pI2Cx->I2C_SR1 &(1 << I2C_SR1_BTF);

	//3.Handle for interrupt generated by BTF event
	//Master=Address is Sent, Slave =Address is Matched

	if(temp1 && temp3){

		//BTF Flag is SET
		if(pI2CHandle->TxRxState==I2C_BUSY_IN_TX){

			//make sure TXE is also set
			if(pI2CHandle->pI2Cx->I2C_SR1 &(1<<I2C_SR1_TXE)){

				//BTF and TXE =1

				if(pI2CHandle->TxLen==0){
					//1.Generate Stop Condition
					if(pI2CHandle->Sr == I2C_DISABLE_SR)I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

					//2.reset all members elements of handle structure
					I2C_CloseSendDate(pI2CHandle);

					//3.notify the application about transmission complete
					I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_TX_CMPLT);
				}

			}

		}else if(pI2CHandle->TxRxState==I2C_BUSY_IN_RX){

			;
		}

	}


	temp3= pI2CHandle->pI2Cx->I2C_SR1 &(1 << I2C_SR1_STOPF);

	//4.Handle for interrupt generated by STOPF event
	//Note: We only need to handle on slave side as it set when stop condition is detected by hardware 		        generated by master

	if(temp1 && temp3){

		//STOPF Flag is SET, We need to clear the stop flag
		//To clear STOPF we need to read SR1 and Write to CR1
		//Reading is done while assigning value to temp3 above
		pI2CHandle->pI2Cx->I2C_CR1 |= 0x0000;

		//notify the application about stop is generated by master
		I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_STOP);

	}


	temp3= pI2CHandle->pI2Cx->I2C_SR1 &(1 << I2C_SR1_TXE);

	//5.Handle for interrupt generated by TXE event

	if(temp1 && temp2 && temp3){
		//TXE Flag is SET
		//Check for device mode
		if(pI2CHandle->pI2Cx->I2C_SR2 & (1<<I2C_SR2_MSL)){

			if(pI2CHandle->TxRxState==I2C_BUSY_IN_TX){
				I2C_MasterHandleTXEInterrupt(pI2CHandle);
			}
		}else{

			//Slave
			//Make sure Slave is in Transmission mode (I2C_SR2_TRE == 1 (Transmission Mode))
			if(pI2CHandle->pI2Cx->I2C_SR2 &(1<<I2C_SR2_TRA)){
				I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_REQ);

			}
		}
	}

	temp3= pI2CHandle->pI2Cx->I2C_SR1 &(1 << I2C_SR1_RXNE);

	//6.Handle for interrupt generated by RXNE event

	if(temp1 && temp2 && temp3){

		if(pI2CHandle->pI2Cx->I2C_SR2 &(1<<I2C_SR2_MSL)){
			//RXNE Flag is SET
			//Devive is Master
			if(pI2CHandle->TxRxState==I2C_BUSY_IN_RX){

				I2C_MasterHandleRXNEInterrupt(pI2CHandle);

			}
		}else{
			//Slave
			//Make sure Slave is in Transmission mode (I2C_SR2_TRE == 1 (Transmission Mode))
			if(pI2CHandle->pI2Cx->I2C_SR2 &(1<<I2C_SR2_TRA)){
				I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_RCV);

			}

		}

	}


}



/*********************************************************************
 * @I2C_ER_IRQHandling
 *
 * @This function handles I2C error interrupts and reports errors to the application.
 *
 * @pI2CHandle[in]		Pointer to the I2C handle for the interrupting peripheral
 *
 * @return				None
 *
 * @Note				Call from the corresponding I2C error IRQ handler.
 */

void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle)
{

	uint32_t temp1,temp2;

   	 //Know the status of  ITERREN control bit in the CR2
	temp2 = (pI2CHandle->pI2Cx->I2C_CR2) & ( 1 << I2C_CR2_ITERREN);


	//Checking Bus Error
	temp1 = (pI2CHandle->pI2Cx->I2C_SR1) & ( 1<< I2C_SR1_BERR);
	if(temp1  && temp2 )
	{
		//This is Bus error

		//Implement the code to clear the buss error flag
		pI2CHandle->pI2Cx->I2C_SR1 &= ~( 1 << I2C_SR1_BERR);

		//Implement the code to notify the application about the error
	   I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_BERR);
	}

	//Check for arbitration lost error
	temp1 = (pI2CHandle->pI2Cx->I2C_SR1) & ( 1 << I2C_SR1_ARLO );
	if(temp1  && temp2)
	{
		//This is arbitration lost error

		//Implement the code to clear the arbitration lost error flag
		pI2CHandle->pI2Cx->I2C_SR1 &= ~( 1 << I2C_SR1_ARLO);
		//Implement the code to notify the application about the error
	   	I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_ARLO);
	}

	//Check for ACK failure  error

	temp1 = (pI2CHandle->pI2Cx->I2C_SR1) & ( 1 << I2C_SR1_AF);
	if(temp1  && temp2)
	{
		//This is ACK failure error

	    //Implement the code to clear the ACK failure error flag
		pI2CHandle->pI2Cx->I2C_SR1 &= ~( 1 << I2C_SR1_AF);
		//Implement the code to notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_AF);

	}

	//Check for Overrun/underrun error
	temp1 = (pI2CHandle->pI2Cx->I2C_SR1) & ( 1 << I2C_SR1_OVR);
	if(temp1  && temp2)
	{
		//This is Overrun/underrun

	        //Implement the code to clear the Overrun/underrun error flag
		pI2CHandle->pI2Cx->I2C_SR1 &= ~( 1 << I2C_SR1_OVR);
		//Implement the code to notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_OVR);

	}

	//Check for Time out error
	temp1 = (pI2CHandle->pI2Cx->I2C_SR1) & ( 1 << I2C_SR1_TIMEOUT);
	if(temp1  && temp2)
	{
		//This is Time out error

	    	//Implement the code to clear the Time out error flag
		pI2CHandle->pI2Cx->I2C_SR1 &= ~( 1 << I2C_SR1_TIMEOUT);
		//Implement the code to notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_TIMEOUT);
	}

}

/*********************************************************************
 * @I2C_ApplicationEventCallback
 *
 * @This weak callback is invoked when an I2C transfer event or error occurs.
 *
 * @pI2Chandle[in]		Pointer to the I2C handle associated with the event
 * @AppEv[in]			Application event or error code
 *
 * @return				None
 *
 * @Note				Override this function in the application as needed.
 *
 *********************************************************************/
__attribute__((weak)) void I2C_ApplicationEventCallback(I2C_Handle_t *pI2Chandle,uint8_t AppEv){

	//This is weak implementation



}

