 




















 
#include "stm32f10x_cec.h"
#include "stm32f10x_rcc.h"

 



 




 



 




 

 

 
#define CEC_OFFSET                (CEC_BASE - PERIPH_BASE)

 

 
#define CFGR_OFFSET                 (CEC_OFFSET + 0x00)
#define PE_BitNumber                0x00
#define CFGR_PE_BB                  (PERIPH_BB_BASE + (CFGR_OFFSET * 32) + (PE_BitNumber * 4))

 
#define IE_BitNumber                0x01
#define CFGR_IE_BB                  (PERIPH_BB_BASE + (CFGR_OFFSET * 32) + (IE_BitNumber * 4))

 

 
#define CSR_OFFSET                  (CEC_OFFSET + 0x10)
#define TSOM_BitNumber              0x00
#define CSR_TSOM_BB                 (PERIPH_BB_BASE + (CSR_OFFSET * 32) + (TSOM_BitNumber * 4))

 
#define TEOM_BitNumber              0x01
#define CSR_TEOM_BB                 (PERIPH_BB_BASE + (CSR_OFFSET * 32) + (TEOM_BitNumber * 4))
  
#define CFGR_CLEAR_Mask            (uint8_t)(0xF3)         
#define FLAG_Mask                  ((uint32_t)0x00FFFFFF)  
 
 

 


 

 

 

 


 

 

 

 


 


 
 

 


 

 

 





void CEC_DeInit(void)
{
   
  RCC_APB1PeriphResetCmd(RCC_APB1Periph_CEC, ENABLE);  
   
  RCC_APB1PeriphResetCmd(RCC_APB1Periph_CEC, DISABLE); 
}


 







void CEC_Init(CEC_InitTypeDef* CEC_InitStruct)
{
  uint16_t tmpreg = 0;
 
   
  assert_param(IS_CEC_BIT_TIMING_ERROR_MODE(CEC_InitStruct->CEC_BitTimingMode)); 
  assert_param(IS_CEC_BIT_PERIOD_ERROR_MODE(CEC_InitStruct->CEC_BitPeriodMode));
     
   
   
  tmpreg = CEC->CFGR;
  
   
  tmpreg &= CFGR_CLEAR_Mask;
  
   
  tmpreg |= (uint16_t)(CEC_InitStruct->CEC_BitTimingMode | CEC_InitStruct->CEC_BitPeriodMode);

   
  CEC->CFGR = tmpreg;
  
}

 





void CEC_Cmd(FunctionalState NewState)
{
   
  assert_param(IS_FUNCTIONAL_STATE(NewState));

  *(__IO uint32_t *) CFGR_PE_BB = (uint32_t)NewState;

  if(NewState == DISABLE)
  {
     
    while((CEC->CFGR & CEC_CFGR_PE) != (uint32_t)RESET)
    {
    }  
  }  
}

 





void CEC_ITConfig(FunctionalState NewState)
{
   
  assert_param(IS_FUNCTIONAL_STATE(NewState));

  *(__IO uint32_t *) CFGR_IE_BB = (uint32_t)NewState;
}

 




void CEC_OwnAddressConfig(uint8_t CEC_OwnAddress)
{
   
  assert_param(IS_CEC_ADDRESS(CEC_OwnAddress));

   
  CEC->OAR = CEC_OwnAddress;
}

 




void CEC_SetPrescaler(uint16_t CEC_Prescaler)
{
   
  assert_param(IS_CEC_PRESCALER(CEC_Prescaler));

   
  CEC->PRES = CEC_Prescaler;
}

 




void CEC_SendDataByte(uint8_t Data)
{  
   
  CEC->TXD = Data ;
}


 




uint8_t CEC_ReceiveDataByte(void)
{
   
  return (uint8_t)(CEC->RXD);
}

 




void CEC_StartOfMessage(void)
{  
   
  *(__IO uint32_t *) CSR_TSOM_BB = (uint32_t)0x1;
}

 





void CEC_EndOfMessageCmd(FunctionalState NewState)
{   
   
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  
   
  *(__IO uint32_t *) CSR_TEOM_BB = (uint32_t)NewState;
}

 



















FlagStatus CEC_GetFlagStatus(uint32_t CEC_FLAG) 
{
  FlagStatus bitstatus = RESET;
  uint32_t cecreg = 0, cecbase = 0;
  
   
  assert_param(IS_CEC_GET_FLAG(CEC_FLAG));
 
   
  cecbase = (uint32_t)(CEC_BASE);
  
   
  cecreg = CEC_FLAG >> 28;
  
   
  CEC_FLAG &= FLAG_Mask;
  
  if(cecreg != 0)
  {
     
    CEC_FLAG = (uint32_t)(CEC_FLAG >> 16);
    
     
    cecbase += 0xC;
  }
  else
  {
     
    cecbase += 0x10;
  }
  
  if(((*(__IO uint32_t *)cecbase) & CEC_FLAG) != (uint32_t)RESET)
  {
     
    bitstatus = SET;
  }
  else
  {
     
    bitstatus = RESET;
  }
  
   
  return  bitstatus;
}

 











void CEC_ClearFlag(uint32_t CEC_FLAG)
{ 
  uint32_t tmp = 0x0;
  
   
  assert_param(IS_CEC_CLEAR_FLAG(CEC_FLAG));

  tmp = CEC->CSR & 0x2;
       
   
  CEC->CSR &= (uint32_t)(((~(uint32_t)CEC_FLAG) & 0xFFFFFFFC) | tmp);
}

 









ITStatus CEC_GetITStatus(uint8_t CEC_IT)
{
  ITStatus bitstatus = RESET;
  uint32_t enablestatus = 0;
  
   
   assert_param(IS_CEC_GET_IT(CEC_IT));
   
   
  enablestatus = (CEC->CFGR & (uint8_t)CEC_CFGR_IE) ;
  
   
  if (((CEC->CSR & CEC_IT) != (uint32_t)RESET) && enablestatus)
  {
     
    bitstatus = SET;
  }
  else
  {
     
    bitstatus = RESET;
  }
   
  return  bitstatus;
}

 









void CEC_ClearITPendingBit(uint16_t CEC_IT)
{
  uint32_t tmp = 0x0;
  
   
  assert_param(IS_CEC_GET_IT(CEC_IT));
  
  tmp = CEC->CSR & 0x2;
  
   
  CEC->CSR &= (uint32_t)(((~(uint32_t)CEC_IT) & 0xFFFFFFFC) | tmp);
}

 

 

 

 

 

 

 
