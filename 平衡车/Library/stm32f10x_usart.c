 




















 
#include "stm32f10x_usart.h"
#include "stm32f10x_rcc.h"

 



 




 



 



 



#define CR1_UE_Set                ((uint16_t)0x2000)   
#define CR1_UE_Reset              ((uint16_t)0xDFFF)   

#define CR1_WAKE_Mask             ((uint16_t)0xF7FF)   

#define CR1_RWU_Set               ((uint16_t)0x0002)   
#define CR1_RWU_Reset             ((uint16_t)0xFFFD)   
#define CR1_SBK_Set               ((uint16_t)0x0001)   
#define CR1_CLEAR_Mask            ((uint16_t)0xE9F3)   
#define CR2_Address_Mask          ((uint16_t)0xFFF0)   

#define CR2_LINEN_Set              ((uint16_t)0x4000)   
#define CR2_LINEN_Reset            ((uint16_t)0xBFFF)   

#define CR2_LBDL_Mask             ((uint16_t)0xFFDF)   
#define CR2_STOP_CLEAR_Mask       ((uint16_t)0xCFFF)   
#define CR2_CLOCK_CLEAR_Mask      ((uint16_t)0xF0FF)   

#define CR3_SCEN_Set              ((uint16_t)0x0020)   
#define CR3_SCEN_Reset            ((uint16_t)0xFFDF)   

#define CR3_NACK_Set              ((uint16_t)0x0010)   
#define CR3_NACK_Reset            ((uint16_t)0xFFEF)   

#define CR3_HDSEL_Set             ((uint16_t)0x0008)   
#define CR3_HDSEL_Reset           ((uint16_t)0xFFF7)   

#define CR3_IRLP_Mask             ((uint16_t)0xFFFB)   
#define CR3_CLEAR_Mask            ((uint16_t)0xFCFF)   

#define CR3_IREN_Set              ((uint16_t)0x0002)   
#define CR3_IREN_Reset            ((uint16_t)0xFFFD)   
#define GTPR_LSB_Mask             ((uint16_t)0x00FF)   
#define GTPR_MSB_Mask             ((uint16_t)0xFF00)   
#define IT_Mask                   ((uint16_t)0x001F)   

 
#define CR1_OVER8_Set             ((u16)0x8000)   
#define CR1_OVER8_Reset           ((u16)0x7FFF)   

 
#define CR3_ONEBITE_Set           ((u16)0x0800)   
#define CR3_ONEBITE_Reset         ((u16)0xF7FF)   

 



 



 



 



 



 



 



 



 






void USART_DeInit(USART_TypeDef* USARTx)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));

  if (USARTx == USART1)
  {
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_USART1, ENABLE);
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_USART1, DISABLE);
  }
  else if (USARTx == USART2)
  {
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_USART2, ENABLE);
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_USART2, DISABLE);
  }
  else if (USARTx == USART3)
  {
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_USART3, ENABLE);
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_USART3, DISABLE);
  }    
  else if (USARTx == UART4)
  {
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_UART4, ENABLE);
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_UART4, DISABLE);
  }    
  else
  {
    if (USARTx == UART5)
    { 
      RCC_APB1PeriphResetCmd(RCC_APB1Periph_UART5, ENABLE);
      RCC_APB1PeriphResetCmd(RCC_APB1Periph_UART5, DISABLE);
    }
  }
}

 










void USART_Init(USART_TypeDef* USARTx, USART_InitTypeDef* USART_InitStruct)
{
  uint32_t tmpreg = 0x00, apbclock = 0x00;
  uint32_t integerdivider = 0x00;
  uint32_t fractionaldivider = 0x00;
  uint32_t usartxbase = 0;
  RCC_ClocksTypeDef RCC_ClocksStatus;
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_USART_BAUDRATE(USART_InitStruct->USART_BaudRate));  
  assert_param(IS_USART_WORD_LENGTH(USART_InitStruct->USART_WordLength));
  assert_param(IS_USART_STOPBITS(USART_InitStruct->USART_StopBits));
  assert_param(IS_USART_PARITY(USART_InitStruct->USART_Parity));
  assert_param(IS_USART_MODE(USART_InitStruct->USART_Mode));
  assert_param(IS_USART_HARDWARE_FLOW_CONTROL(USART_InitStruct->USART_HardwareFlowControl));
   
  if (USART_InitStruct->USART_HardwareFlowControl != USART_HardwareFlowControl_None)
  {
    assert_param(IS_USART_123_PERIPH(USARTx));
  }

  usartxbase = (uint32_t)USARTx;

 
  tmpreg = USARTx->CR2;
   
  tmpreg &= CR2_STOP_CLEAR_Mask;
   
   
  tmpreg |= (uint32_t)USART_InitStruct->USART_StopBits;
  
   
  USARTx->CR2 = (uint16_t)tmpreg;

 
  tmpreg = USARTx->CR1;
   
  tmpreg &= CR1_CLEAR_Mask;
   
   
   
   
  tmpreg |= (uint32_t)USART_InitStruct->USART_WordLength | USART_InitStruct->USART_Parity |
            USART_InitStruct->USART_Mode;
   
  USARTx->CR1 = (uint16_t)tmpreg;

   
  tmpreg = USARTx->CR3;
   
  tmpreg &= CR3_CLEAR_Mask;
   
   
  tmpreg |= USART_InitStruct->USART_HardwareFlowControl;
   
  USARTx->CR3 = (uint16_t)tmpreg;

 
   
  RCC_GetClocksFreq(&RCC_ClocksStatus);
  if (usartxbase == USART1_BASE)
  {
    apbclock = RCC_ClocksStatus.PCLK2_Frequency;
  }
  else
  {
    apbclock = RCC_ClocksStatus.PCLK1_Frequency;
  }
  
   
  if ((USARTx->CR1 & CR1_OVER8_Set) != 0)
  {
     
    integerdivider = ((25 * apbclock) / (2 * (USART_InitStruct->USART_BaudRate)));    
  }
  else  
  {
     
    integerdivider = ((25 * apbclock) / (4 * (USART_InitStruct->USART_BaudRate)));    
  }
  tmpreg = (integerdivider / 100) << 4;

   
  fractionaldivider = integerdivider - (100 * (tmpreg >> 4));

   
  if ((USARTx->CR1 & CR1_OVER8_Set) != 0)
  {
    tmpreg |= ((((fractionaldivider * 8) + 50) / 100)) & ((uint8_t)0x07);
  }
  else  
  {
    tmpreg |= ((((fractionaldivider * 16) + 50) / 100)) & ((uint8_t)0x0F);
  }
  
   
  USARTx->BRR = (uint16_t)tmpreg;
}

 





void USART_StructInit(USART_InitTypeDef* USART_InitStruct)
{
   
  USART_InitStruct->USART_BaudRate = 9600;
  USART_InitStruct->USART_WordLength = USART_WordLength_8b;
  USART_InitStruct->USART_StopBits = USART_StopBits_1;
  USART_InitStruct->USART_Parity = USART_Parity_No ;
  USART_InitStruct->USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
  USART_InitStruct->USART_HardwareFlowControl = USART_HardwareFlowControl_None;  
}

 









void USART_ClockInit(USART_TypeDef* USARTx, USART_ClockInitTypeDef* USART_ClockInitStruct)
{
  uint32_t tmpreg = 0x00;
   
  assert_param(IS_USART_123_PERIPH(USARTx));
  assert_param(IS_USART_CLOCK(USART_ClockInitStruct->USART_Clock));
  assert_param(IS_USART_CPOL(USART_ClockInitStruct->USART_CPOL));
  assert_param(IS_USART_CPHA(USART_ClockInitStruct->USART_CPHA));
  assert_param(IS_USART_LASTBIT(USART_ClockInitStruct->USART_LastBit));
  
 
  tmpreg = USARTx->CR2;
   
  tmpreg &= CR2_CLOCK_CLEAR_Mask;
   
   
   
   
   
  tmpreg |= (uint32_t)USART_ClockInitStruct->USART_Clock | USART_ClockInitStruct->USART_CPOL | 
                 USART_ClockInitStruct->USART_CPHA | USART_ClockInitStruct->USART_LastBit;
   
  USARTx->CR2 = (uint16_t)tmpreg;
}

 





void USART_ClockStructInit(USART_ClockInitTypeDef* USART_ClockInitStruct)
{
   
  USART_ClockInitStruct->USART_Clock = USART_Clock_Disable;
  USART_ClockInitStruct->USART_CPOL = USART_CPOL_Low;
  USART_ClockInitStruct->USART_CPHA = USART_CPHA_1Edge;
  USART_ClockInitStruct->USART_LastBit = USART_LastBit_Disable;
}

 








void USART_Cmd(USART_TypeDef* USARTx, FunctionalState NewState)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  
  if (NewState != DISABLE)
  {
     
    USARTx->CR1 |= CR1_UE_Set;
  }
  else
  {
     
    USARTx->CR1 &= CR1_UE_Reset;
  }
}

 


















void USART_ITConfig(USART_TypeDef* USARTx, uint16_t USART_IT, FunctionalState NewState)
{
  uint32_t usartreg = 0x00, itpos = 0x00, itmask = 0x00;
  uint32_t usartxbase = 0x00;
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_USART_CONFIG_IT(USART_IT));
  assert_param(IS_FUNCTIONAL_STATE(NewState));
   
  if (USART_IT == USART_IT_CTS)
  {
    assert_param(IS_USART_123_PERIPH(USARTx));
  }   
  
  usartxbase = (uint32_t)USARTx;

   
  usartreg = (((uint8_t)USART_IT) >> 0x05);

   
  itpos = USART_IT & IT_Mask;
  itmask = (((uint32_t)0x01) << itpos);
    
  if (usartreg == 0x01)  
  {
    usartxbase += 0x0C;
  }
  else if (usartreg == 0x02)  
  {
    usartxbase += 0x10;
  }
  else  
  {
    usartxbase += 0x14; 
  }
  if (NewState != DISABLE)
  {
    *(__IO uint32_t*)usartxbase  |= itmask;
  }
  else
  {
    *(__IO uint32_t*)usartxbase &= ~itmask;
  }
}

 














void USART_DMACmd(USART_TypeDef* USARTx, uint16_t USART_DMAReq, FunctionalState NewState)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_USART_DMAREQ(USART_DMAReq));  
  assert_param(IS_FUNCTIONAL_STATE(NewState)); 
  if (NewState != DISABLE)
  {
     

    USARTx->CR3 |= USART_DMAReq;
  }
  else
  {
     

    USARTx->CR3 &= (uint16_t)~USART_DMAReq;
  }
}

 







void USART_SetAddress(USART_TypeDef* USARTx, uint8_t USART_Address)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_USART_ADDRESS(USART_Address)); 
    
   
  USARTx->CR2 &= CR2_Address_Mask;
   
  USARTx->CR2 |= USART_Address;
}

 










void USART_WakeUpConfig(USART_TypeDef* USARTx, uint16_t USART_WakeUp)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_USART_WAKEUP(USART_WakeUp));
  
  USARTx->CR1 &= CR1_WAKE_Mask;
  USARTx->CR1 |= USART_WakeUp;
}

 








void USART_ReceiverWakeUpCmd(USART_TypeDef* USARTx, FunctionalState NewState)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_FUNCTIONAL_STATE(NewState)); 
  
  if (NewState != DISABLE)
  {
     
    USARTx->CR1 |= CR1_RWU_Set;
  }
  else
  {
     
    USARTx->CR1 &= CR1_RWU_Reset;
  }
}

 










void USART_LINBreakDetectLengthConfig(USART_TypeDef* USARTx, uint16_t USART_LINBreakDetectLength)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_USART_LIN_BREAK_DETECT_LENGTH(USART_LINBreakDetectLength));
  
  USARTx->CR2 &= CR2_LBDL_Mask;
  USARTx->CR2 |= USART_LINBreakDetectLength;  
}

 








void USART_LINCmd(USART_TypeDef* USARTx, FunctionalState NewState)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  
  if (NewState != DISABLE)
  {
     
    USARTx->CR2 |= CR2_LINEN_Set;
  }
  else
  {
     
    USARTx->CR2 &= CR2_LINEN_Reset;
  }
}

 







void USART_SendData(USART_TypeDef* USARTx, uint16_t Data)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_USART_DATA(Data)); 
    
   
  USARTx->DR = (Data & (uint16_t)0x01FF);
}

 






uint16_t USART_ReceiveData(USART_TypeDef* USARTx)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  
   
  return (uint16_t)(USARTx->DR & (uint16_t)0x01FF);
}

 






void USART_SendBreak(USART_TypeDef* USARTx)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  
   
  USARTx->CR1 |= CR1_SBK_Set;
}

 






void USART_SetGuardTime(USART_TypeDef* USARTx, uint8_t USART_GuardTime)
{    
   
  assert_param(IS_USART_123_PERIPH(USARTx));
  
   
  USARTx->GTPR &= GTPR_LSB_Mask;
   
  USARTx->GTPR |= (uint16_t)((uint16_t)USART_GuardTime << 0x08);
}

 








void USART_SetPrescaler(USART_TypeDef* USARTx, uint8_t USART_Prescaler)
{ 
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  
   
  USARTx->GTPR &= GTPR_MSB_Mask;
   
  USARTx->GTPR |= USART_Prescaler;
}

 







void USART_SmartCardCmd(USART_TypeDef* USARTx, FunctionalState NewState)
{
   
  assert_param(IS_USART_123_PERIPH(USARTx));
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  if (NewState != DISABLE)
  {
     
    USARTx->CR3 |= CR3_SCEN_Set;
  }
  else
  {
     
    USARTx->CR3 &= CR3_SCEN_Reset;
  }
}

 







void USART_SmartCardNACKCmd(USART_TypeDef* USARTx, FunctionalState NewState)
{
   
  assert_param(IS_USART_123_PERIPH(USARTx));  
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  if (NewState != DISABLE)
  {
     
    USARTx->CR3 |= CR3_NACK_Set;
  }
  else
  {
     
    USARTx->CR3 &= CR3_NACK_Reset;
  }
}

 








void USART_HalfDuplexCmd(USART_TypeDef* USARTx, FunctionalState NewState)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  
  if (NewState != DISABLE)
  {
     
    USARTx->CR3 |= CR3_HDSEL_Set;
  }
  else
  {
     
    USARTx->CR3 &= CR3_HDSEL_Reset;
  }
}


 











void USART_OverSampling8Cmd(USART_TypeDef* USARTx, FunctionalState NewState)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  
  if (NewState != DISABLE)
  {
     
    USARTx->CR1 |= CR1_OVER8_Set;
  }
  else
  {
     
    USARTx->CR1 &= CR1_OVER8_Reset;
  }
}

 








void USART_OneBitMethodCmd(USART_TypeDef* USARTx, FunctionalState NewState)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  
  if (NewState != DISABLE)
  {
     
    USARTx->CR3 |= CR3_ONEBITE_Set;
  }
  else
  {
     
    USARTx->CR3 &= CR3_ONEBITE_Reset;
  }
}

 










void USART_IrDAConfig(USART_TypeDef* USARTx, uint16_t USART_IrDAMode)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_USART_IRDA_MODE(USART_IrDAMode));
    
  USARTx->CR3 &= CR3_IRLP_Mask;
  USARTx->CR3 |= USART_IrDAMode;
}

 








void USART_IrDACmd(USART_TypeDef* USARTx, FunctionalState NewState)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_FUNCTIONAL_STATE(NewState));
    
  if (NewState != DISABLE)
  {
     
    USARTx->CR3 |= CR3_IREN_Set;
  }
  else
  {
     
    USARTx->CR3 &= CR3_IREN_Reset;
  }
}

 


















FlagStatus USART_GetFlagStatus(USART_TypeDef* USARTx, uint16_t USART_FLAG)
{
  FlagStatus bitstatus = RESET;
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_USART_FLAG(USART_FLAG));
   
  if (USART_FLAG == USART_FLAG_CTS)
  {
    assert_param(IS_USART_123_PERIPH(USARTx));
  }  
  
  if ((USARTx->SR & USART_FLAG) != (uint16_t)RESET)
  {
    bitstatus = SET;
  }
  else
  {
    bitstatus = RESET;
  }
  return bitstatus;
}

 

























void USART_ClearFlag(USART_TypeDef* USARTx, uint16_t USART_FLAG)
{
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_USART_CLEAR_FLAG(USART_FLAG));
   
  if ((USART_FLAG & USART_FLAG_CTS) == USART_FLAG_CTS)
  {
    assert_param(IS_USART_123_PERIPH(USARTx));
  } 
   
  USARTx->SR = (uint16_t)~USART_FLAG;
}

 


















ITStatus USART_GetITStatus(USART_TypeDef* USARTx, uint16_t USART_IT)
{
  uint32_t bitpos = 0x00, itmask = 0x00, usartreg = 0x00;
  ITStatus bitstatus = RESET;
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_USART_GET_IT(USART_IT));
    
  if (USART_IT == USART_IT_CTS)
  {
    assert_param(IS_USART_123_PERIPH(USARTx));
  }   
  
   
  usartreg = (((uint8_t)USART_IT) >> 0x05);
   
  itmask = USART_IT & IT_Mask;
  itmask = (uint32_t)0x01 << itmask;
  
  if (usartreg == 0x01)  
  {
    itmask &= USARTx->CR1;
  }
  else if (usartreg == 0x02)  
  {
    itmask &= USARTx->CR2;
  }
  else  
  {
    itmask &= USARTx->CR3;
  }
  
  bitpos = USART_IT >> 0x08;
  bitpos = (uint32_t)0x01 << bitpos;
  bitpos &= USARTx->SR;
  if ((itmask != (uint16_t)RESET)&&(bitpos != (uint16_t)RESET))
  {
    bitstatus = SET;
  }
  else
  {
    bitstatus = RESET;
  }
  
  return bitstatus;  
}

 


























void USART_ClearITPendingBit(USART_TypeDef* USARTx, uint16_t USART_IT)
{
  uint16_t bitpos = 0x00, itmask = 0x00;
   
  assert_param(IS_USART_ALL_PERIPH(USARTx));
  assert_param(IS_USART_CLEAR_IT(USART_IT));
   
  if (USART_IT == USART_IT_CTS)
  {
    assert_param(IS_USART_123_PERIPH(USARTx));
  }   
  
  bitpos = USART_IT >> 0x08;
  itmask = ((uint16_t)0x01 << (uint16_t)bitpos);
  USARTx->SR = (uint16_t)~itmask;
}
 



 



 



 
