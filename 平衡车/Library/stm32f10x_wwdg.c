 




















 
#include "stm32f10x_wwdg.h"
#include "stm32f10x_rcc.h"

 



 




 



 



 



 
#define WWDG_OFFSET       (WWDG_BASE - PERIPH_BASE)

 
#define CFR_OFFSET        (WWDG_OFFSET + 0x04)
#define EWI_BitNumber     0x09
#define CFR_EWI_BB        (PERIPH_BB_BASE + (CFR_OFFSET * 32) + (EWI_BitNumber * 4))

 

 
#define CR_WDGA_Set       ((uint32_t)0x00000080)

 
#define CFR_WDGTB_Mask    ((uint32_t)0xFFFFFE7F)
#define CFR_W_Mask        ((uint32_t)0xFFFFFF80)
#define BIT_Mask          ((uint8_t)0x7F)

 



 



 



 



 



 



 



 



 




void WWDG_DeInit(void)
{
  RCC_APB1PeriphResetCmd(RCC_APB1Periph_WWDG, ENABLE);
  RCC_APB1PeriphResetCmd(RCC_APB1Periph_WWDG, DISABLE);
}

 









void WWDG_SetPrescaler(uint32_t WWDG_Prescaler)
{
  uint32_t tmpreg = 0;
   
  assert_param(IS_WWDG_PRESCALER(WWDG_Prescaler));
   
  tmpreg = WWDG->CFR & CFR_WDGTB_Mask;
   
  tmpreg |= WWDG_Prescaler;
   
  WWDG->CFR = tmpreg;
}

 





void WWDG_SetWindowValue(uint8_t WindowValue)
{
  __IO uint32_t tmpreg = 0;

   
  assert_param(IS_WWDG_WINDOW_VALUE(WindowValue));
   

  tmpreg = WWDG->CFR & CFR_W_Mask;

   
  tmpreg |= WindowValue & (uint32_t) BIT_Mask;

   
  WWDG->CFR = tmpreg;
}

 




void WWDG_EnableIT(void)
{
  *(__IO uint32_t *) CFR_EWI_BB = (uint32_t)ENABLE;
}

 





void WWDG_SetCounter(uint8_t Counter)
{
   
  assert_param(IS_WWDG_COUNTER(Counter));
   

  WWDG->CR = Counter & BIT_Mask;
}

 





void WWDG_Enable(uint8_t Counter)
{
   
  assert_param(IS_WWDG_COUNTER(Counter));
  WWDG->CR = CR_WDGA_Set | Counter;
}

 




FlagStatus WWDG_GetFlagStatus(void)
{
  return (FlagStatus)(WWDG->SR);
}

 




void WWDG_ClearFlag(void)
{
  WWDG->SR = (uint32_t)RESET;
}

 



 



 



 
