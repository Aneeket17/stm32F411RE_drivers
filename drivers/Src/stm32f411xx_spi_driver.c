/*
 * stm32f411xx_spi_driver.c
 *
 *  Created on: Mar 4, 2026
 *      Author: joshi
 */

#include "stm32f411xx_spi_driver.h"

static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pSPIHandle);

/*********************************************************************
 * @fn      		  - SPI_PeriClkControl
 *
 * @brief             - This function enables or disables peripheral clock to SPI peripheral
 *
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
void SPI_PeriClkControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi){
	if(EnorDi == ENABLE)
		{
			if(pSPIx == SPI1)
			{
				SPI1_PCLK_EN();
			}else if(pSPIx == SPI2)
			{
				SPI2_PCLK_EN();
			}else if(pSPIx == SPI3)
			{
				SPI3_PCLK_EN();
			}else if(pSPIx == SPI4)
			{
				SPI4_PCLK_EN();
			}
		}else
		{
			if(pSPIx == SPI1)
			{
				SPI1_PCLK_DI();
			}else if(pSPIx == SPI2)
			{
				SPI2_PCLK_DI();
			}else if(pSPIx == SPI3)
			{
				SPI3_PCLK_DI();
			}else if(pSPIx == SPI4)
			{
				SPI4_PCLK_DI();
			}
		}
}


/*********************************************************************
 * @fn      		  - SPI_Init
 *
 * @brief             - This function initializes SPI peripheral
 *
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
void SPI_Init(SPI_Handle_t *pSPI_Handle){

	SPI_PeriClkControl(pSPI_Handle->pSPIx, ENABLE);
	// configure CR1 reg
	uint32_t temp_reg =0;

	// 1. Configure device mode
	temp_reg |= pSPI_Handle->SPI_Config.DeviceMode << SPI_CR1_MSTR;
	// 2. configure bus config
	if(pSPI_Handle->SPI_Config.BusConfig == SPI_BUS_CONFIG_FD)
	{
		// 1 line bi-di mode to be cleared
		temp_reg &= ~(1 << SPI_CR1_BIDIMODE);
	}else if(pSPI_Handle->SPI_Config.BusConfig == SPI_BUS_CONFIG_HD)
	{
		// Set 1 line bi-di mode
		temp_reg |= (1 << SPI_CR1_BIDIMODE);
	}else if(pSPI_Handle->SPI_Config.BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY)
	{
		// // 1. 1 line bi-di mode to be cleared
		temp_reg &= ~(1 << SPI_CR1_BIDIMODE);
		// // 2.RXONLY bit to be set
		temp_reg |= (1 << SPI_CR1_RXONLY);
	}
	// 3.configure serial clk speed (baud rate)
	temp_reg |= (pSPI_Handle->SPI_Config.SclkSpeed << SPI_CR1_BR);

	// 4.configure Data Frame Format
	temp_reg |= (pSPI_Handle->SPI_Config.DFF << SPI_CR1_DFF);

	// 5.configure Clock polarity
	temp_reg |= (pSPI_Handle->SPI_Config.CPOL << SPI_CR1_CPOL);

	// 6. configure clock phase
	temp_reg |= (pSPI_Handle->SPI_Config.CPHA << SPI_CR1_CPHA);

	// 7. configure ssm
	temp_reg |= (pSPI_Handle->SPI_Config.SSM << SPI_CR1_SSM);

	pSPI_Handle->pSPIx->CR1 = temp_reg;
}


/*********************************************************************
 * @fn      		  - SPI_DeInit
 *
 * @brief             - This function de-initializes SPI peripheral
 *
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
void SPI_DeInit(SPI_RegDef_t *pSPIx){
	if(pSPIx == SPI1)
	{
		SPI1_REG_RESET();
	}else if(pSPIx == SPI2)
	{
		SPI2_REG_RESET();
	}else if(pSPIx == SPI3)
	{
		SPI3_REG_RESET();
	}else if(pSPIx == SPI4)
	{
		SPI4_REG_RESET();
	}
}


uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t Flag)
{
	if(pSPIx->SR & Flag)
	{
		return SET;
	}

	return RESET;
}

/*********************************************************************
 * @fn      		  - SPI_SendData
 *
 * @brief             - This function sends data using SPI peripheral
 *
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  A polling/blocking function

 */
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len)
{
	while(Len>0)
	{
		//1. wait until TXE is set
		while(SPI_GetFlagStatus(pSPIx, (1 << SPI_SR_TXE)) == RESET);

		//2. check the dff bit in CR1
		if(pSPIx->CR1 & (1 << SPI_CR1_DFF))
		{
			// 16 bit  Data-frame
			pSPIx->DR = *((uint16_t*)pTxBuffer);
			Len--;
			Len--;
			(uint16_t *)pTxBuffer++;
		}else
		{
			// 8 bit data-frame
			pSPIx->DR = *pTxBuffer;
			Len--;
			pTxBuffer++;
		}
	}
}

/*********************************************************************
 * @fn      		  - SPI_SendDataIT
 *
 * @brief             - This function sends data using SPI peripheral
 *
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  An interrupt based function

 */
uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle,uint8_t *pTxBuffer, uint32_t Len)
{
	uint8_t state = pSPIHandle->TxState;

	if(state != SPI_BUSY_IN_TX)
	{
		//1 . Save the Tx buffer address and Len information in some global variables
		pSPIHandle->pTxBuffer = pTxBuffer;
		pSPIHandle->TxLen = Len;
		//2.  Mark the SPI state as busy in transmission so that
		//    no other code can take over same SPI peripheral until transmission is over
		pSPIHandle->TxState = SPI_BUSY_IN_TX;

		//3. Enable the TXEIE control bit to get interrupt whenever TXE flag is set in SR
		pSPIHandle->pSPIx->CR2 |= ( 1 << SPI_CR2_TXEIE );

	}


	return state;
}

/*********************************************************************
 * @fn      		  - SPI_ReceiveData
 *
 * @brief             - This function receives data using SPI peripheral
 *
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len)
{
	while(Len>0)
	{
		//1. wait until RXNE is set
		while(SPI_GetFlagStatus(pSPIx, (1 << SPI_SR_RXNE)) == RESET);

		//2. check the dff bit in CR1
		if(pSPIx->CR1 & (1 << SPI_CR1_DFF))
		{
			// 16 bit  Data-frame
			// load data from DR to RxBuffer address
			*((uint16_t*)pRxBuffer) = pSPIx->DR;
			Len--;
			Len--;
			(uint16_t *)pRxBuffer++;
		}else
		{
			// 8 bit data-frame
			*pRxBuffer = pSPIx->DR;
			Len--;
			pRxBuffer++;
		}
	}
}

/*********************************************************************
 * @fn      		  - SPI_ReceiveDataIT
 *
 * @brief             - This function receives data using SPI peripheral
 *
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuffer, uint32_t Len)
{
	uint8_t state = pSPIHandle->RxState;

	if(state != SPI_BUSY_IN_RX)
	{
		//1 . Save the Rx buffer address and Len information in some global variables
		pSPIHandle->pRxBuffer = pRxBuffer;
		pSPIHandle->RxLen = Len;
		//2.  Mark the SPI state as busy in reception so that
		//    no other code can take over same SPI peripheral until reception is over
		pSPIHandle->RxState = SPI_BUSY_IN_RX;

		//3. Enable the RXNEIE control bit to get interrupt whenever RXNEIE flag is set in SR
		pSPIHandle->pSPIx->CR2 |= ( 1 << SPI_CR2_RXNEIE );

	}


	return state;

}


/*
 * IRQ Configuration and ISR handling
 */

/*********************************************************************
 * @fn      		  - SPI_IRQConfig
 *
 * @brief             -
 *
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
void SPI_IRQConfig(uint8_t IRQNum, uint8_t IRQPriority, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(IRQNum <= 31)
		{
			// program ISER0 register
			*NVIC_ISER0 |= (1 << IRQNum);

		}else if(IRQNum >=32 && IRQNum <=63) // 32 to 63
		{
			// program ISER1 register
			*NVIC_ISER1 |= (1 << (IRQNum%32));

		}else if(IRQNum >= 64 && IRQNum <= 95) // 64 to 95
		{
			// program ISER2 register
			*NVIC_ISER1 |= (1 << (IRQNum%64));

		}
	}else
	{
		if(IRQNum <= 31)
		{
			// program ICER0 register
			*NVIC_ICER0 |= (1 << IRQNum);

		}else if(IRQNum >=32 && IRQNum <=63) // 32 to 63
		{
			// program ICER1 register
			*NVIC_ICER1 |= (1 << (IRQNum%32));

		}else if(IRQNum >= 64 && IRQNum <= 95) // 64 to 95
		{
			// program ICER2 register
			*NVIC_ICER1 |= (1 << (IRQNum%32));

		}
	}

	// set priority
	GPIO_IRQPriorityConfig(IRQNum, IRQPriority);
}

/*********************************************************************
 * @fn      		  - SPI_IRQPriorityConfig
 *
 * @brief             -
 *
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
void SPI_IRQPriorityConfig(uint8_t IRQNum, uint32_t IRQPriority)
{
	uint8_t iprx = IRQNum / 4;
	uint8_t iprx_section = IRQNum % 4;
	uint8_t shift_amt = ((8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED));
	*(NVIC_PR_BASE_ADDR + iprx) |= (IRQPriority << shift_amt);
}


/*********************************************************************
 * @fn      		  - SPI_IRQHandling
 *
 * @brief             -
 *
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
void SPI_IRQHandling(SPI_Handle_t *pHandle)
{

	uint8_t temp1 , temp2;
	//first lets check for TXE
	temp1 = pHandle->pSPIx->SR & ( 1 << SPI_SR_TXE);
	temp2 = pHandle->pSPIx->CR2 & ( 1 << SPI_CR2_TXEIE);

	if( temp1 && temp2)
	{
		//handle TXE
		spi_txe_interrupt_handle(pHandle);
	}

	// check for RXNE
	temp1 = pHandle->pSPIx->SR & ( 1 << SPI_SR_RXNE);
	temp2 = pHandle->pSPIx->CR2 & ( 1 << SPI_CR2_RXNEIE);

	if( temp1 && temp2)
	{
		//handle RXNE
		spi_rxne_interrupt_handle(pHandle);
	}

	// check for ovr flag
	temp1 = pHandle->pSPIx->SR & ( 1 << SPI_SR_OVR);
	temp2 = pHandle->pSPIx->CR2 & ( 1 << SPI_CR2_ERRIE);

	if( temp1 && temp2)
	{
		//handle ovr error
		spi_ovr_err_interrupt_handle(pHandle);
	}


}

//some helper function implementations

static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
	// check the DFF bit in CR1
	if( (pSPIHandle->pSPIx->CR1 & ( 1 << SPI_CR1_DFF) ) )
	{
		//16 bit DFF
		//1. load the data in to the DR
		pSPIHandle->pSPIx->DR =   *((uint16_t*)pSPIHandle->pTxBuffer);
		pSPIHandle->TxLen--;
		pSPIHandle->TxLen--;
		(uint16_t*)pSPIHandle->pTxBuffer++;
	}else
	{
		//8 bit DFF
		pSPIHandle->pSPIx->DR =   *pSPIHandle->pTxBuffer;
		pSPIHandle->TxLen--;
		pSPIHandle->pTxBuffer++;
	}

	if(! pSPIHandle->TxLen)
	{
		//TxLen is zero , so close the spi transmission and inform the application that
		//TX is over.

		//this prevents interrupts from setting up of TXE flag
		SPI_CloseTransmisson(pSPIHandle);
		SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_TX_CMPLT);
	}

}

static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
	// check the DFF bit in CR1
	if( (pSPIHandle->pSPIx->CR1 & ( 1 << SPI_CR1_DFF) ) )
	{
		//16 bit DFF
		//1. load the data in to the DR
		pSPIHandle->pSPIx->DR =   *((uint16_t*)pSPIHandle->pRxBuffer);
		pSPIHandle->RxLen--;
		pSPIHandle->RxLen--;
		(uint16_t*)pSPIHandle->pRxBuffer++;
	}else
	{
		//8 bit DFF
		pSPIHandle->pSPIx->DR =   *pSPIHandle->pRxBuffer;
		pSPIHandle->RxLen--;
		pSPIHandle->pRxBuffer++;
	}

	if(! pSPIHandle->RxLen)
	{
		//TxLen is zero , so close the spi transmission and inform the application that
		//TX is over.

		//this prevents interrupts from setting up of TXE flag
		SPI_CloseReception(pSPIHandle);
		SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_RX_CMPLT);
	}

}

static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pSPIHandle)
{

	uint8_t temp;
	//1. clear the ovr flag
	if(pSPIHandle->TxState != SPI_BUSY_IN_TX)
	{
		temp = pSPIHandle->pSPIx->DR;
		temp = pSPIHandle->pSPIx->SR;
	}
	(void)temp;
	//2. inform the application
	SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_OVR_ERR);

}


void SPI_CloseTransmisson(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pSPIx->CR2 &= ~( 1 << SPI_CR2_TXEIE);
	pSPIHandle->pTxBuffer = NULL;
	pSPIHandle->TxLen = 0;
	pSPIHandle->TxState = SPI_READY;

}

void SPI_CloseReception(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pSPIx->CR2 &= ~( 1 << SPI_CR2_RXNEIE);
	pSPIHandle->pRxBuffer = NULL;
	pSPIHandle->RxLen = 0;
	pSPIHandle->RxState = SPI_READY;

}

void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx)
{
	uint8_t temp;
	temp = pSPIx->DR;
	temp = pSPIx->SR;
	(void)temp;

}

/*********************************************************************
 * @fn      		  - SPI_SSOEConfig
 *
 * @brief             -
 *
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi==ENABLE)
	{
		pSPIx->CR2 |= (1<<SPI_CR2_SSOE);
	}else if(EnorDi==DISABLE)
	{
		pSPIx->CR2 &= ~(1<<SPI_CR2_SSOE);
	}
}


/*********************************************************************
 * @fn      		  - SPI_SSIConfig
 *
 * @brief             -
 *
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi==ENABLE)
	{
		pSPIx->CR1 |= (1<<SPI_CR1_SSI);
	}else if(EnorDi==DISABLE)
	{
		pSPIx->CR1 &= ~(1<<SPI_CR1_SSI);
	}
}


/*********************************************************************
 * @fn      		  - SPI_PeripheralControl
 *
 * @brief             -
 *
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi==ENABLE)
	{
		pSPIx->CR1 |= (1<<SPI_CR1_SPE);
	}else if(EnorDi==DISABLE)
	{
		pSPIx->CR1 &= ~(1<<SPI_CR1_SPE);
	}
}

__weak void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle,uint8_t AppEv)
{

	//This is a weak implementation . the user application may override this function.
}

