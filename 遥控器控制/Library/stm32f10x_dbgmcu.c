 




















 
#include "stm32f10x_dbgmcu.h"

 



 


 

 



 



 



#define IDCODE_DEVID_MASK    ((uint32_t)0x00000FFF)
 



 



 



 



 



 



 



 



 




uint32_t DBGMCU_GetREVID(void)
{
   return(DBGMCU->IDCODE >> 16);
}

 




uint32_t DBGMCU_GetDEVID(void)
{
   return(DBGMCU->IDCODE & IDCODE_DEVID_MASK);
}

 


































void DBGMCU_Config(uint32_t DBGMCU_Periph, FunctionalState NewState)
{
   
  assert_param(IS_DBGMCU_PERIPH(DBGMCU_Periph));
  assert_param(IS_FUNCTIONAL_STATE(NewState));

  if (NewState != DISABLE)
  {
    DBGMCU->CR |= DBGMCU_Periph;
  }
  else
  {
    DBGMCU->CR &= ~DBGMCU_Periph;
  }
}

 



 



 



 
