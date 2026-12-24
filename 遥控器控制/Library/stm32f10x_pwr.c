 




















 
#include "stm32f10x_pwr.h"
#include "stm32f10x_rcc.h"

 



 


 

 



 



 



 
#define PWR_OFFSET               (PWR_BASE - PERIPH_BASE)

 

 
#define CR_OFFSET                (PWR_OFFSET + 0x00)
#define DBP_BitNumber            0x08
#define CR_DBP_BB                (PERIPH_BB_BASE + (CR_OFFSET * 32) + (DBP_BitNumber * 4))

 
#define PVDE_BitNumber           0x04
#define CR_PVDE_BB               (PERIPH_BB_BASE + (CR_OFFSET * 32) + (PVDE_BitNumber * 4))

 

 
#define CSR_OFFSET               (PWR_OFFSET + 0x04)
#define EWUP_BitNumber           0x08
#define CSR_EWUP_BB              (PERIPH_BB_BASE + (CSR_OFFSET * 32) + (EWUP_BitNumber * 4))

 

 
#define CR_DS_MASK               ((uint32_t)0xFFFFFFFC)
#define CR_PLS_MASK              ((uint32_t)0xFFFFFF1F)


 



 



 



 



 



 



 



 



 




void PWR_DeInit(void)
{
  RCC_APB1PeriphResetCmd(RCC_APB1Periph_PWR, ENABLE);
  RCC_APB1PeriphResetCmd(RCC_APB1Periph_PWR, DISABLE);
}

 





void PWR_BackupAccessCmd(FunctionalState NewState)
{
   
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  *(__IO uint32_t *) CR_DBP_BB = (uint32_t)NewState;
}

 





void PWR_PVDCmd(FunctionalState NewState)
{
   
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  *(__IO uint32_t *) CR_PVDE_BB = (uint32_t)NewState;
}

 













void PWR_PVDLevelConfig(uint32_t PWR_PVDLevel)
{
  uint32_t tmpreg = 0;
   
  assert_param(IS_PWR_PVD_LEVEL(PWR_PVDLevel));
  tmpreg = PWR->CR;
   
  tmpreg &= CR_PLS_MASK;
   
  tmpreg |= PWR_PVDLevel;
   
  PWR->CR = tmpreg;
}

 





void PWR_WakeUpPinCmd(FunctionalState NewState)
{
   
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  *(__IO uint32_t *) CSR_EWUP_BB = (uint32_t)NewState;
}

 











void PWR_EnterSTOPMode(uint32_t PWR_Regulator, uint8_t PWR_STOPEntry)
{
  uint32_t tmpreg = 0;
   
  assert_param(IS_PWR_REGULATOR(PWR_Regulator));
  assert_param(IS_PWR_STOP_ENTRY(PWR_STOPEntry));
  
   
  tmpreg = PWR->CR;
   
  tmpreg &= CR_DS_MASK;
   
  tmpreg |= PWR_Regulator;
   
  PWR->CR = tmpreg;
   
  SCB->SCR |= SCB_SCR_SLEEPDEEP;
  
   
  if(PWR_STOPEntry == PWR_STOPEntry_WFI)
  {   
     
    __WFI();
  }
  else
  {
     
    __WFE();
  }
  
   
  SCB->SCR &= (uint32_t)~((uint32_t)SCB_SCR_SLEEPDEEP);  
}

 




void PWR_EnterSTANDBYMode(void)
{
   
  PWR->CR |= PWR_CR_CWUF;
   
  PWR->CR |= PWR_CR_PDDS;
   
  SCB->SCR |= SCB_SCR_SLEEPDEEP;
 
#if defined ( __CC_ARM   )
  __force_stores();
#endif
   
  __WFI();
}

 








FlagStatus PWR_GetFlagStatus(uint32_t PWR_FLAG)
{
  FlagStatus bitstatus = RESET;
   
  assert_param(IS_PWR_GET_FLAG(PWR_FLAG));
  
  if ((PWR->CSR & PWR_FLAG) != (uint32_t)RESET)
  {
    bitstatus = SET;
  }
  else
  {
    bitstatus = RESET;
  }
   
  return bitstatus;
}

 







void PWR_ClearFlag(uint32_t PWR_FLAG)
{
   
  assert_param(IS_PWR_CLEAR_FLAG(PWR_FLAG));
         
  PWR->CR |=  PWR_FLAG << 2;
}

 



 



 



 
