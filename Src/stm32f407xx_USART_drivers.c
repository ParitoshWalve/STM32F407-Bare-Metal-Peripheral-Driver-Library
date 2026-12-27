/*
 * stm32f407xx_USART_drivers.c
 *
 *  Created on: 26-Dec-2026
 *      Author: 91935
 */

#include"stm32f407xx.h"
#include"stm32f407xx_USART_drivers.h"


/*********************************************************************
 * @USART_PeriClockControl
 *
 * @This function enables or disables the peripheral clock for the given USART/UART peripheral.
 *
 * @pUSARTx[in]			Base address of the USART/UART peripheral
 * @EnorDi[in]			ENABLE to enable the clock, DISABLE to disable it
 *
 *
 * @return				none
 *
 * @Note				none
 *
 *********************************************************************/
void USART_PeriClockControl(USART_REGDEF * pUSARTx, uint8_t EnorDi){

	if(EnorDi==ENABLE) {
		if(pUSARTx==USART1)USART1_PLCK_EN();
		else if(pUSARTx==USART2)USART2_PLCK_EN();
		else if(pUSARTx==USART3)USART3_PLCK_EN();
		else if(pUSARTx==UART4)UART4_PLCK_EN();
		else if(pUSARTx==UART5)UART5_PLCK_EN();
		else if(pUSARTx==USART6)USART6_PLCK_EN();

	}
	else {
		if(pUSARTx==USART1)USART1_PLCK_DI();
		else if(pUSARTx==USART2)USART2_PLCK_DI();
		else if(pUSARTx==USART3)USART3_PLCK_DI();
		else if(pUSARTx==UART4)UART4_PLCK_DI();
		else if(pUSARTx==UART5)UART5_PLCK_DI();
		else if(pUSARTx==USART6)USART6_PLCK_DI();
	}
}

/*********************************************************************
 * @USART_PeripheralControl
 *
 * @This function enables or disables the USART/UART peripheral.
 *
 * @pUSARTx[in]			Base address of the USART/UART peripheral
 * @EnorDi[in]			ENABLE to enable the peripheral, DISABLE to disable it
 *
 * @return				None
 *
 * @Note				none
 *
 *********************************************************************/
void USART_PeripheralControl(USART_REGDEF *pUSARTx,uint8_t EnorDi){

	if(EnorDi==ENABLE)(pUSARTx->USART_CR1 |= (1<<USART_CR1_UE));
	else (pUSARTx->USART_CR1 &=~ (1<<USART_CR1_UE));

}


/*********************************************************************
 * @USART_GetFlagStatus
 *
 * @This function checks whether the specified USART status flag is set.
 *
 * @pUSARTx[in]			Base address of the USART/UART peripheral
 * @FlagName[in]		Status flag mask to check
 *
 * @return				FLAG_SET if set, otherwise FLAG_RESET
 *
 * @Note				None
 *
 *********************************************************************/
uint8_t USART_GetFlagStatus(USART_REGDEF * pUSARTx,uint32_t FlagName){

		if(pUSARTx->USART_SR & FlagName){
			return FLAG_SET;
		}
		return FLAG_RESET;

}

/*********************************************************************
 * @USART_ClearFlag
 *
 * @This function clears the specified USART status flag.
 *
 * @pUSARTx[in]			Base address of the USART/UART peripheral
 * @StatusFlagName[in]	Status flag bit number to clear
 *
 * @return				None
 *
 * @Note				Some USART flags require a specific hardware read sequence.
 *
 *********************************************************************/
void USART_ClearFlag(USART_REGDEF *pUSARTx, uint16_t StatusFlagName){
	pUSARTx->USART_SR &=~(1<<StatusFlagName);
}



/*********************************************************************
 * @USART_IRQConfig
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
void USART_IRQConfig(uint8_t IRQNumber,uint8_t EnorDi){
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
 * @USART_IRQPriorityConfig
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

void USART_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority){

	uint8_t iprx=IRQNumber / 4;
	uint8_t iprx_sec = IRQNumber %4;
	uint8_t shiftamount=((8*iprx_sec) + (8-NO_PR_BITS_IMPLIMENTED));
	*(NVIC_PR_BASEADDR + iprx) |= (IRQPriority << (shiftamount));

}


/*********************************************************************
 * @USART_Init
 *
 * @This function initializes the USART/UART peripheral using the supplied configuration.
 *
 * @pUSARTHandle[in]	Pointer to the USART handle and configuration
 *
 * @return				None
 *
 * @Note				None
 *
 *********************************************************************/
void USART_Init(USART_Handle_t *pUSARTHandle)
{

	//Temporary variable
	uint32_t tempreg=0;

/******************************** Configuration of CR1******************************************/

	//Clock Enable
	 USART_PeriClockControl(pUSARTHandle->pUSARTx,ENABLE);

	//Enable USART Tx and Rx engines
	if ( pUSARTHandle->USART_Config.USART_Mode == USART_ONLY_RX)
	{
		//ENABLE Rx
		tempreg|= (1 << USART_CR1_RE);
	}else if (pUSARTHandle->USART_Config.USART_Mode == USART_ONLY_TX)
	{
		//ENABLE Tx
		tempreg |= ( 1 << USART_CR1_TE );

	}else if (pUSARTHandle->USART_Config.USART_Mode == USART_TXRX)
	{
		//Implement the code to enable the both Transmitter and Receiver bit fields
		tempreg |= ( ( 1 << USART_CR1_TE) | ( 1 << USART_CR1_RE) );
	}

    //configure the Word length
	tempreg |= pUSARTHandle->USART_Config.USART_WordLength << USART_CR1_M ;


    //Configuration of parity control bit fields
	if ( pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_EN_EVEN)
	{
		// enable the parity control
		tempreg |= ( 1 << USART_CR1_PCE);

		//default EVEN parity will be selected

	}else if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_EN_ODD )
	{
		//Implement the code to enable the parity control
	    tempreg |= ( 1 << USART_CR1_PCE);

	    //Implement the code to enable ODD parity
	    tempreg |= ( 1 << USART_CR1_PS);

	}

   //Program the CR1 register
	pUSARTHandle->pUSARTx->USART_CR1 = tempreg;

/******************************** Configuration of CR2******************************************/

	tempreg=0;

	// configure the number of stop bits inserted during USART frame transmission
	tempreg |= pUSARTHandle->USART_Config.USART_NoOfStopBits << USART_CR2_STOP;

	//Program the CR2 register
	pUSARTHandle->pUSARTx->USART_CR2 = tempreg;

/******************************** Configuration of CR3******************************************/

	tempreg=0;

	//Configuration of USART hardware flow control
	if ( pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS)
	{
		//Implement the code to enable CTS flow control
		tempreg |= ( 1 << USART_CR3_CTSE);


	}else if (pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_RTS)
	{
		//Implement the code to enable RTS flow control
		tempreg |= (1<<USART_CR3_RTSE);

	}else if (pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS_RTS)
	{
		// enable both CTS and RTS Flow control
		tempreg |= ((1<<USART_CR3_RTSE)|( 1 << USART_CR3_CTSE));
	}


	pUSARTHandle->pUSARTx->USART_CR3 = tempreg;

/******************************** Configuration of BRR(Baudrate register)******************************************/

	//Implement the code to configure the baud rate
	USART_SetBaudRate( pUSARTHandle->pUSARTx, pUSARTHandle->USART_Config.USART_Baud);

}




/*********************************************************************
 * @USART_SendData
 *
 * @This function sends data using a blocking USART/UART transfer.
 *
 * @pUSARTHandle[in]	Pointer to the USART handle
 * @pTxBuffer[in]		Buffer containing the bytes to transmit
 * @Len[in]				Number of data items to transmit
 *
 * @return				None
 *
 * @Note				Waits for transmit-ready and transfer-complete flags.
 *
 *********************************************************************/
void USART_SendData(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len)
{

	uint16_t *pdata;
   //Loop over until "Len" number of bytes are transferred
	for(uint32_t i = 0 ; i < Len; i++)
	{
		// wait until TXE flag is set in the SR
		while(! USART_GetFlagStatus(pUSARTHandle->pUSARTx,USART_FLAG_TXE));

         //Check the USART_WordLength item for 9BIT or 8BIT in a frame
		if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
		{
			//if 9BIT, load the DR with 2bytes masking the bits other than first 9 bits
			pdata = (uint16_t*) pTxBuffer;
			pUSARTHandle->pUSARTx->USART_DR = (*pdata & (uint16_t)0x01FF);

			//check for USART_ParityControl
			if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
			{
				//No parity is used in this transfer. so, 9bits of user data will be sent
				//Implement the code to increment pTxBuffer twice
				pTxBuffer++;
				pTxBuffer++;
			}
			else
			{
				//Parity bit is used in this transfer . so , 8bits of user data will be sent
				//The 9th bit will be replaced by parity bit by the hardware
				pTxBuffer++;
			}
		}
		else
		{
			//This is 8bit data transfer
			pUSARTHandle->pUSARTx->USART_DR = (*pTxBuffer  & (uint8_t)0xFF);

			//Implement the code to increment the buffer address
			pTxBuffer++;
		}
	}

	// code to wait till TC flag is set in the SR
	while( ! USART_GetFlagStatus(pUSARTHandle->pUSARTx,USART_FLAG_TC));
}


/*********************************************************************
 * @USART_ReceiveData
 *
 * @This function receives data using a blocking USART/UART transfer.
 *
 * @pUSARTHandle[in]	Pointer to the USART handle
 * @pRxBuffer[in]		Buffer to store the received data items
 * @Len[in]				Number of data items to receive
 *
 * @return				None
 *
 * @Note				Waits for the receive-ready flag for each data item.
 *
 *********************************************************************/

void USART_ReceiveData(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len)
{
   //Loop over until "Len" number of bytes are transferred
	for(uint32_t i = 0 ; i < Len; i++)
	{
		//Implement the code to wait until RXNE flag is set in the SR
		while(! USART_GetFlagStatus(pUSARTHandle->pUSARTx,USART_FLAG_RXNE));

		//Check the USART_WordLength to decide whether we are going to receive 9bit of data in a frame or 8 bit
		if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
		{
			//We are going to receive 9bit data in a frame

			//check are we using USART_ParityControl control or not
			if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
			{
				//No parity is used. so, all 9bits will be of user data

				//read only first 9 bits. so, mask the DR with 0x01FF
				*((uint16_t*) pRxBuffer) = (pUSARTHandle->pUSARTx->USART_DR  & (uint16_t)0x01FF);

				//Now increment the pRxBuffer two times
				pRxBuffer++;
				pRxBuffer++;

			}
			else
			{
				//Parity is used, so, 8bits will be of user data and 1 bit is parity
				 *pRxBuffer = (pUSARTHandle->pUSARTx->USART_DR  & (uint8_t)0xFF);

				 //Increment the pRxBuffer
				pRxBuffer++;
			}
		}
		else
		{
			//We are going to receive 8bit data in a frame

			//check are we using USART_ParityControl control or not
			if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
			{
				//No parity is used , so all 8bits will be of user data

				//read 8 bits from DR
				 *pRxBuffer = (pUSARTHandle->pUSARTx->USART_DR  & (uint8_t)0xFF);
			}

			else
			{
				//Parity is used, so , 7 bits will be of user data and 1 bit is parity

				//read only 7 bits , hence mask the DR with 0X7F
				 *pRxBuffer = (pUSARTHandle->pUSARTx->USART_DR  & (uint8_t)0X7F);


			}

			//increment the pRxBuffer
			pRxBuffer++;
		}
	}

}

/*********************************************************************
 * @USART_SendDataIT
 *
 * @This function starts a non-blocking USART/UART transmit.
 *
 * @pUSARTHandle[in]	Pointer to the USART handle
 * @pTxBuffer[in]		Buffer containing the data to transmit
 * @Len[in]				Number of data items to transmit
 *
 * @return				Previous transmit state
 *
 * @Note				Completion is reported through USART_ApplicationEventCallback.
 *
 *********************************************************************/
uint8_t USART_SendDataIT(USART_Handle_t *pUSARTHandle,uint8_t *pTxBuffer, uint32_t Len)
{
	uint8_t txstate = pUSARTHandle->USART_Config.TxState;

	if(txstate != USART_BUSY_IN_TX)
	{
		pUSARTHandle->USART_Config.TxLen = Len;
		pUSARTHandle->USART_Config.pTxBuffer = pTxBuffer;
		pUSARTHandle->USART_Config.TxState = USART_BUSY_IN_TX;

		//code to enable interrupt for TXE
		pUSARTHandle->pUSARTx->USART_CR1 |= (1<<USART_CR1_TXEIE);


		//code to enable interrupt for TC
		pUSARTHandle->pUSARTx->USART_CR1 |= (1<<USART_CR1_TCIE);


	}

	return txstate;

}


/*********************************************************************
 * @USART_ReceiveDataIT
 *
 * @This function starts a non-blocking USART/UART receive.
 *
 * @pUSARTHandle[in]	Pointer to the USART handle
 * @pRxBuffer[in]		Buffer to store the received data items
 * @Len[in]				Number of data items to receive
 *
 * @return				Previous receive state
 *
 * @Note				Completion is reported through USART_ApplicationEventCallback.
 *
 *********************************************************************/
uint8_t USART_ReceiveDataIT(USART_Handle_t *pUSARTHandle,uint8_t *pRxBuffer, uint32_t Len)
{
	uint8_t rxstate = pUSARTHandle->USART_Config.RxState;

	if(rxstate != USART_BUSY_IN_RX)
	{
		pUSARTHandle->USART_Config.RxLen = Len;
		pUSARTHandle->USART_Config.pRxBuffer = pRxBuffer;
		pUSARTHandle->USART_Config.RxState = USART_BUSY_IN_RX;

		//code to enable interrupt for RXNE
		pUSARTHandle->pUSARTx->USART_CR1 |= (1<<USART_CR1_RXNEIE);

	}

	return rxstate;

}

/*********************************************************************
 * @USART_RCC_GetPLLOutputClock
 *
 * @This function returns the PLL output clock frequency.
 *
 * @return				PLL output frequency in Hz
 *
 * @Note				The current implementation returns 0.
 *
 *********************************************************************/
uint32_t USART_RCC_GetPLLOutputClock(){
	return 0;
}

/*********************************************************************
 * @RCC_Get_APB1_PCKValue
 *
 * @This function calculates and returns the APB1 peripheral clock frequency.
 *
 * @return				APB1 clock frequency in Hz
 *
 * @Note				None
 *
 *********************************************************************/
uint32_t RCC_Get_APB1_PCKValue(void){

	uint32_t pclk1,SystemClk;
	uint32_t clksrc,temp,ahbpc,apb1pc;
	clksrc= ((RCC->CFGR >> 2) & 0x3);

	if(clksrc==0)SystemClk=16000000;
	else if (clksrc==1)SystemClk=8000000;
	else if(clksrc==2)SystemClk=USART_RCC_GetPLLOutputClock();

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


/*********************************************************************
 * @RCC_Get_APB2_PCKValue
 *
 * @This function calculates and returns the APB2 peripheral clock frequency.
 *
 * @return				APB2 clock frequency in Hz
 *
 * @Note				None
 *
 *********************************************************************/
uint32_t RCC_Get_APB2_PCKValue(void){

	uint32_t pclk2,SystemClk;
	uint32_t clksrc,temp,ahbpc,apb2pc;
	clksrc= ((RCC->CFGR >> 2) & 0x3);

	if(clksrc==0)SystemClk=16000000;
	else if (clksrc==1)SystemClk=8000000;
	else if(clksrc==2)SystemClk=USART_RCC_GetPLLOutputClock();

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
	temp=((RCC->CFGR >>13) & 0x7);
	if(temp<4)apb2pc=1;
	else if (temp==4)apb2pc=2;
	else if (temp==5)apb2pc=4;
	else if (temp==6)apb2pc=8;
	else if (temp==7)apb2pc=16;

	pclk2=(SystemClk/ahbpc)/apb2pc;

	return pclk2;


}




/*********************************************************************
 * @USART_SetBaudRate
 *
 * @This function configures the baud rate for the specified USART/UART peripheral.
 *
 * @pUSARTx[in]		Base address of the USART/UART peripheral
 * @BaudRate[in]	Desired baud rate in bits per second
 *
 * @return			None
 *
 * @Note			Uses the peripheral's APB clock and oversampling setting.

 */
void USART_SetBaudRate(USART_REGDEF *pUSARTx, uint32_t BaudRate)
{

	//Variable to hold the APB clock
	uint32_t PCLKx;

	uint32_t usartdiv;

	//variables to hold Mantissa and Fraction values
	uint32_t M_part,F_part;

  uint32_t tempreg=0;

  //Get the value of APB bus clock in to the variable PCLKx
  if(pUSARTx == USART1 || pUSARTx == USART6)
  {
	   //USART1 and USART6 are hanging on APB2 bus
	   PCLKx = RCC_Get_APB2_PCKValue();
  }else
  {
	   PCLKx = RCC_Get_APB1_PCKValue();
  }

  //Check for OVER8 configuration bit
  if(pUSARTx->USART_CR1 & (1 << USART_CR1_OVER8))
  {
	   //OVER8 = 1 , over sampling by 8
	   usartdiv = ((25 * PCLKx) / (2 *BaudRate));
  }else
  {
	   //over sampling by 16
	   usartdiv = ((25 * PCLKx) / (4 *BaudRate));
  }

  //Calculate the Mantissa part
  M_part = usartdiv/100;


  tempreg |= M_part << 4;

  //Extract the fraction part
  F_part = (usartdiv - (M_part * 100));

  //Calculate the final fractional
  if(pUSARTx->USART_CR1 & ( 1 << USART_CR1_OVER8))
   {
	  //OVER8 = 1 , over sampling by 8
	  F_part = ((( F_part * 8)+ 50) / 100)& ((uint8_t)0x07);

   }else
   {
	   //over sampling by 16
	   F_part = ((( F_part * 16)+ 50) / 100) & ((uint8_t)0x0F);

   }

  //Place the fractional part in appropriate bit position . refer USART_BRR
  tempreg |= F_part;

  //copy the value of tempreg in to BRR register
  pUSARTx->USART_BRR = tempreg;
}


/*********************************************************************
 * @USART_IRQHandling
 *
 * @This function handles enabled USART transmit, receive, and status interrupts.
 *
 * @pUSARTHandle[in]	Pointer to the USART handle for the interrupting peripheral
 *
 * @return				None
 *
 * @Note				Call from the corresponding USART/UART IRQ handler.

 */
void USART_IRQHandling(USART_Handle_t *pUSARTHandle)
{

	uint32_t temp1 , temp2, temp3;
	uint16_t *pdata;

/*************************Check for TC flag ********************************************/

    //Implement the code to check the state of TC bit in the SR
	temp1 = pUSARTHandle->pUSARTx->USART_SR & ( 1 << USART_SR_TC);

	 //Implement the code to check the state of TCIE bit
	temp2 = pUSARTHandle->pUSARTx->USART_CR1 & ( 1 << USART_CR1_TCIE);

	if(temp1 && temp2 )
	{
		//this interrupt is because of TC

		//close transmission and call application callback if TxLen is zero
		if ( pUSARTHandle->USART_Config.TxState == USART_BUSY_IN_TX)
		{
			//Check the TxLen . If it is zero then close the data transmission
			if(! pUSARTHandle->USART_Config.TxLen )
			{
				//Implement the code to clear the TC flag
				pUSARTHandle->pUSARTx->USART_SR &= ~( 1 << USART_SR_TC);

				//Implement the code to clear the TCIE control bit
				pUSARTHandle->pUSARTx->USART_CR1 &=~(1<<USART_CR1_TCIE);

				//Reset the application state
				pUSARTHandle->USART_Config.TxState = USART_READY;

				//Reset Buffer address to NULL
				pUSARTHandle->USART_Config.pTxBuffer=NULL;

				//Reset the length to zero
				pUSARTHandle->USART_Config.TxLen=0;

				//Call the applicaton call back with event USART_EVENT_TX_CMPLT
				USART_ApplicationEventCallback(pUSARTHandle,USART_EV_TX_COMPLT);
			}
		}
	}

/*************************Check for TXE flag ********************************************/

	//Implement the code to check the state of TXE bit in the SR
	temp1 = pUSARTHandle->pUSARTx->USART_SR & ( 1 << USART_SR_TXE);

	//Implement the code to check the state of TXEIE bit in CR1
	temp2 = pUSARTHandle->pUSARTx->USART_CR1 & ( 1 << USART_CR1_TXEIE);


	if(temp1 && temp2 )
	{
		//this interrupt is because of TXE

		if(pUSARTHandle->USART_Config.TxState == USART_BUSY_IN_TX)
		{
			//Keep sending data until Txlen reaches to zero
			if(pUSARTHandle->USART_Config.TxLen > 0)
			{
				//Check the USART_WordLength item for 9BIT or 8BIT in a frame
				if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
				{
					//if 9BIT , load the DR with 2bytes masking the bits other than first 9 bits
					pdata= (uint16_t*) pUSARTHandle->USART_Config.pTxBuffer;

					//loading only first 9 bits , so we have to mask with the value 0x01FF
					pUSARTHandle->pUSARTx->USART_DR = (*pdata & (uint16_t)0x01FF);

					//check for USART_ParityControl
					if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
					{
						//No parity is used in this transfer , so, 9bits of user data will be sent
						//Implement the code to increment pTxBuffer twice
						pUSARTHandle->USART_Config.pTxBuffer++;
						pUSARTHandle->USART_Config.pTxBuffer++;

						//Implement the code to decrement the length
						pUSARTHandle->USART_Config.TxLen--;
					}
					else
					{
						//Parity bit is used in this transfer . so , 8bits of user data will be sent
						//The 9th bit will be replaced by parity bit by the hardware
						pUSARTHandle->USART_Config.pTxBuffer++;

						//Implement the code to decrement the length
						pUSARTHandle->USART_Config.TxLen--;

					}
				}
				else
				{
					//This is 8bit data transfer
					pUSARTHandle->pUSARTx->USART_DR = (*pUSARTHandle->USART_Config.pTxBuffer  & (uint8_t)0xFF);

					//Implement the code to increment the buffer address
					pUSARTHandle->USART_Config.pTxBuffer++;

					//Implement the code to decrement the length
					pUSARTHandle->USART_Config.TxLen--;

				}

			}
			if (pUSARTHandle->USART_Config.TxLen == 0 )
			{
				//TxLen is zero
				//Implement the code to clear the TXEIE bit (disable interrupt for TXE flag )
				pUSARTHandle->pUSARTx->USART_CR1 &=~(1<<USART_CR1_TXEIE);
			}
		}
	}

/*************************Check for RXNE flag ********************************************/

	temp1 = pUSARTHandle->pUSARTx->USART_SR & ( 1 << USART_SR_RXNE);
	temp2 = pUSARTHandle->pUSARTx->USART_CR1 & ( 1 << USART_CR1_RXNEIE);


	if(temp1 && temp2 )
	{
		//this interrupt is because of rxne
		//this interrupt is because of rxneie
		if(pUSARTHandle->USART_Config.RxState == USART_BUSY_IN_RX)
		{
			//RXNE is ready to receive data
			if(pUSARTHandle->USART_Config.RxLen > 0)
			{
				//Check the USART_WordLength to decide whether we are going to receive 9bit of data in a frame or 8 bit
				if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
				{
					//We are going to receive 9bit data in a frame

					//Now, check are we using USART_ParityControl control or not
					if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
					{
						//No parity is used. so, all 9bits will be of user data

						//read only first 9 bits so mask the DR with 0x01FF
						*((uint16_t*) pUSARTHandle->USART_Config.pRxBuffer) = (pUSARTHandle->pUSARTx->USART_DR  & (uint16_t)0x01FF);

						//Now increment the pRxBuffer two times
						pUSARTHandle->USART_Config.pRxBuffer++;
						pUSARTHandle->USART_Config.pRxBuffer++;

						//Implement the code to decrement the length
						pUSARTHandle->USART_Config.RxLen--;
					}
					else
					{
						//Parity is used. so, 8bits will be of user data and 1 bit is parity
						 *pUSARTHandle->USART_Config.pRxBuffer = (pUSARTHandle->pUSARTx->USART_DR  & (uint8_t)0xFF);

						 //Now increment the pRxBuffer
						 pUSARTHandle->USART_Config.pRxBuffer++;

						 //Implement the code to decrement the length
						 pUSARTHandle->USART_Config.RxLen--;
					}
				}
				else
				{
					//We are going to receive 8bit data in a frame

					//Now, check are we using USART_ParityControl control or not
					if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
					{
						//No parity is used , so all 8bits will be of user data

						//read 8 bits from DR
						 *pUSARTHandle->USART_Config.pRxBuffer = (uint8_t) (pUSARTHandle->pUSARTx->USART_DR  & (uint8_t)0xFF);
					}

					else
					{
						//Parity is used, so , 7 bits will be of user data and 1 bit is parity

						//read only 7 bits , hence mask the DR with 0X7F
						 *pUSARTHandle->USART_Config.pRxBuffer = (uint8_t) (pUSARTHandle->pUSARTx->USART_DR  & (uint8_t)0x7F);

					}

					//Now , increment the pRxBuffer
					pUSARTHandle->USART_Config.pRxBuffer++;

					//Implement the code to decrement the length
					pUSARTHandle->USART_Config.RxLen--;
				}


			}//if of >0

			if(! pUSARTHandle->USART_Config.RxLen)
			{
				//disable the rxne
				pUSARTHandle->pUSARTx->USART_CR1 &= ~( 1 << USART_CR1_RXNEIE );
				pUSARTHandle->USART_Config.RxState = USART_READY;
				USART_ApplicationEventCallback(pUSARTHandle,USART_EV_RX_COMPLT);
			}
		}
	}


/*************************Check for CTS flag ********************************************/
//Note : CTS feature is not applicable for UART4 and UART5

	//Implement the code to check the status of CTS bit in the SR
	temp1=pUSARTHandle->pUSARTx->USART_SR &(1<<USART_SR_CTS);

	//Implement the code to check the state of CTSE bit in CR1
	temp2 = pUSARTHandle->pUSARTx->USART_CR3 & ( 1 << USART_CR3_CTSE);

	//Implement the code to check the state of CTSIE bit in CR3 (This bit is not available for UART4 & UART5.)
	temp3 = pUSARTHandle->pUSARTx->USART_CR3 & ( 1 << USART_CR3_CTSIE);


	if(temp1  && temp2 )
	{
		//Implement the code to clear the CTS flag in SR
		pUSARTHandle->pUSARTx->USART_SR &=~ (1<<USART_SR_CTS);


		//this interrupt is because of cts
		USART_ApplicationEventCallback(pUSARTHandle,USART_EV_CTS);
	}

/*************************Check for IDLE detection flag ********************************************/

	//Implement the code to check the status of IDLE flag bit in the SR
	temp1=pUSARTHandle->pUSARTx->USART_SR &(1<<USART_SR_IDLE);


	//Implement the code to check the state of IDLEIE bit in CR1
	temp2 = pUSARTHandle->pUSARTx->USART_CR3 & ( 1 << USART_CR3_CTSE);


	if(temp1 && temp2)
	{
		//Implement the code to clear the IDLE flag.Read to USART_SR fillowed by read to USART_DR
		temp1=pUSARTHandle->pUSARTx->USART_SR;
		temp1=pUSARTHandle->pUSARTx->USART_DR;

		//this interrupt is because of idle
		USART_ApplicationEventCallback(pUSARTHandle,USART_EV_IDLE);
	}

/*************************Check for Overrun detection flag ********************************************/

	//Implement the code to check the status of ORE flag  in the SR
	temp1 = pUSARTHandle->pUSARTx->USART_SR & (1<<USART_SR_ORE);

	//Implement the code to check the status of RXNEIE  bit in the CR1
	temp2 = pUSARTHandle->pUSARTx->USART_CR1 & (1<<USART_CR1_RXNEIE);


	if(temp1  && temp2 )
	{
		//Need to be cleared by user

		//this interrupt is because of Overrun error
		USART_ApplicationEventCallback(pUSARTHandle,USART_EV_ORE);
	}



/*************************Check for Error Flag ********************************************/

//Noise Flag, Overrun error and Framing Error in multibuffer communication


	temp2 =  pUSARTHandle->pUSARTx->USART_CR3 & ( 1 << USART_CR3_EIE) ;

		if(temp2 )
		{
			temp1 = pUSARTHandle->pUSARTx->USART_SR;
			if(temp1 & ( 1 << USART_SR_FE))
			{
				/*
					This bit is set by hardware when a de-synchronization, excessive noise or a break character
					is detected. It is cleared by a software sequence (an read to the USART_SR register
					followed by a read to the USART_DR register).
				*/
				USART_ApplicationEventCallback(pUSARTHandle,USART_ERR_FE);
			}

			if(temp1 & ( 1 << USART_SR_NF) )
			{
				/*
					This bit is set by hardware when noise is detected on a received frame. It is cleared by a
					software sequence (an read to the USART_SR register followed by a read to the
					USART_DR register).
				*/
				USART_ApplicationEventCallback(pUSARTHandle,USART_ERR_NE);
			}

			if(temp1 & ( 1 << USART_SR_ORE) )
			{
				USART_ApplicationEventCallback(pUSARTHandle,USART_ERR_ORE);
			}
		}

		(void)temp1 ;
		(void)temp2 ;
		(void)temp3 ;



}


/*********************************************************************
 * @USART_ApplicationEventCallback
 *
 * @This weak callback is invoked when a USART transfer event or error occurs.
 *
 * @pUSARThandle[in]	Pointer to the USART handle associated with the event
 * @AppEv[in]			Application event or error code
 *
 * @return				None
 *
 * @Note				Override this function in the application as needed.
 *
 *********************************************************************/
__attribute__((weak)) void USART_ApplicationEventCallback(USART_Handle_t *pUSARThandle,uint8_t AppEv){

	//This is weak implementation

}




