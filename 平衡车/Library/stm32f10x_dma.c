 




















 
#include "stm32f10x_dma.h"
#include "stm32f10x_rcc.h"

 



 


 

 

 
 



 




 
#define DMA1_Channel1_IT_Mask    ((uint32_t)(DMA_ISR_GIF1 | DMA_ISR_TCIF1 | DMA_ISR_HTIF1 | DMA_ISR_TEIF1))
#define DMA1_Channel2_IT_Mask    ((uint32_t)(DMA_ISR_GIF2 | DMA_ISR_TCIF2 | DMA_ISR_HTIF2 | DMA_ISR_TEIF2))
#define DMA1_Channel3_IT_Mask    ((uint32_t)(DMA_ISR_GIF3 | DMA_ISR_TCIF3 | DMA_ISR_HTIF3 | DMA_ISR_TEIF3))
#define DMA1_Channel4_IT_Mask    ((uint32_t)(DMA_ISR_GIF4 | DMA_ISR_TCIF4 | DMA_ISR_HTIF4 | DMA_ISR_TEIF4))
#define DMA1_Channel5_IT_Mask    ((uint32_t)(DMA_ISR_GIF5 | DMA_ISR_TCIF5 | DMA_ISR_HTIF5 | DMA_ISR_TEIF5))
#define DMA1_Channel6_IT_Mask    ((uint32_t)(DMA_ISR_GIF6 | DMA_ISR_TCIF6 | DMA_ISR_HTIF6 | DMA_ISR_TEIF6))
#define DMA1_Channel7_IT_Mask    ((uint32_t)(DMA_ISR_GIF7 | DMA_ISR_TCIF7 | DMA_ISR_HTIF7 | DMA_ISR_TEIF7))

 
#define DMA2_Channel1_IT_Mask    ((uint32_t)(DMA_ISR_GIF1 | DMA_ISR_TCIF1 | DMA_ISR_HTIF1 | DMA_ISR_TEIF1))
#define DMA2_Channel2_IT_Mask    ((uint32_t)(DMA_ISR_GIF2 | DMA_ISR_TCIF2 | DMA_ISR_HTIF2 | DMA_ISR_TEIF2))
#define DMA2_Channel3_IT_Mask    ((uint32_t)(DMA_ISR_GIF3 | DMA_ISR_TCIF3 | DMA_ISR_HTIF3 | DMA_ISR_TEIF3))
#define DMA2_Channel4_IT_Mask    ((uint32_t)(DMA_ISR_GIF4 | DMA_ISR_TCIF4 | DMA_ISR_HTIF4 | DMA_ISR_TEIF4))
#define DMA2_Channel5_IT_Mask    ((uint32_t)(DMA_ISR_GIF5 | DMA_ISR_TCIF5 | DMA_ISR_HTIF5 | DMA_ISR_TEIF5))

 
#define FLAG_Mask                ((uint32_t)0x10000000)

 
#define CCR_CLEAR_Mask           ((uint32_t)0xFFFF800F)

 



 



 



 



 



 



 



 



 






void DMA_DeInit(DMA_Channel_TypeDef* DMAy_Channelx)
{
   
  assert_param(IS_DMA_ALL_PERIPH(DMAy_Channelx));
  
   
  DMAy_Channelx->CCR &= (uint16_t)(~DMA_CCR1_EN);
  
   
  DMAy_Channelx->CCR  = 0;
  
   
  DMAy_Channelx->CNDTR = 0;
  
   
  DMAy_Channelx->CPAR  = 0;
  
   
  DMAy_Channelx->CMAR = 0;
  
  if (DMAy_Channelx == DMA1_Channel1)
  {
     
    DMA1->IFCR |= DMA1_Channel1_IT_Mask;
  }
  else if (DMAy_Channelx == DMA1_Channel2)
  {
     
    DMA1->IFCR |= DMA1_Channel2_IT_Mask;
  }
  else if (DMAy_Channelx == DMA1_Channel3)
  {
     
    DMA1->IFCR |= DMA1_Channel3_IT_Mask;
  }
  else if (DMAy_Channelx == DMA1_Channel4)
  {
     
    DMA1->IFCR |= DMA1_Channel4_IT_Mask;
  }
  else if (DMAy_Channelx == DMA1_Channel5)
  {
     
    DMA1->IFCR |= DMA1_Channel5_IT_Mask;
  }
  else if (DMAy_Channelx == DMA1_Channel6)
  {
     
    DMA1->IFCR |= DMA1_Channel6_IT_Mask;
  }
  else if (DMAy_Channelx == DMA1_Channel7)
  {
     
    DMA1->IFCR |= DMA1_Channel7_IT_Mask;
  }
  else if (DMAy_Channelx == DMA2_Channel1)
  {
     
    DMA2->IFCR |= DMA2_Channel1_IT_Mask;
  }
  else if (DMAy_Channelx == DMA2_Channel2)
  {
     
    DMA2->IFCR |= DMA2_Channel2_IT_Mask;
  }
  else if (DMAy_Channelx == DMA2_Channel3)
  {
     
    DMA2->IFCR |= DMA2_Channel3_IT_Mask;
  }
  else if (DMAy_Channelx == DMA2_Channel4)
  {
     
    DMA2->IFCR |= DMA2_Channel4_IT_Mask;
  }
  else
  { 
    if (DMAy_Channelx == DMA2_Channel5)
    {
       
      DMA2->IFCR |= DMA2_Channel5_IT_Mask;
    }
  }
}

 








void DMA_Init(DMA_Channel_TypeDef* DMAy_Channelx, DMA_InitTypeDef* DMA_InitStruct)
{
  uint32_t tmpreg = 0;

   
  assert_param(IS_DMA_ALL_PERIPH(DMAy_Channelx));
  assert_param(IS_DMA_DIR(DMA_InitStruct->DMA_DIR));
  assert_param(IS_DMA_BUFFER_SIZE(DMA_InitStruct->DMA_BufferSize));
  assert_param(IS_DMA_PERIPHERAL_INC_STATE(DMA_InitStruct->DMA_PeripheralInc));
  assert_param(IS_DMA_MEMORY_INC_STATE(DMA_InitStruct->DMA_MemoryInc));   
  assert_param(IS_DMA_PERIPHERAL_DATA_SIZE(DMA_InitStruct->DMA_PeripheralDataSize));
  assert_param(IS_DMA_MEMORY_DATA_SIZE(DMA_InitStruct->DMA_MemoryDataSize));
  assert_param(IS_DMA_MODE(DMA_InitStruct->DMA_Mode));
  assert_param(IS_DMA_PRIORITY(DMA_InitStruct->DMA_Priority));
  assert_param(IS_DMA_M2M_STATE(DMA_InitStruct->DMA_M2M));

 
   
  tmpreg = DMAy_Channelx->CCR;
   
  tmpreg &= CCR_CLEAR_Mask;
   
   
   
   
   
   
   
   
   
  tmpreg |= DMA_InitStruct->DMA_DIR | DMA_InitStruct->DMA_Mode |
            DMA_InitStruct->DMA_PeripheralInc | DMA_InitStruct->DMA_MemoryInc |
            DMA_InitStruct->DMA_PeripheralDataSize | DMA_InitStruct->DMA_MemoryDataSize |
            DMA_InitStruct->DMA_Priority | DMA_InitStruct->DMA_M2M;

   
  DMAy_Channelx->CCR = tmpreg;

 
   
  DMAy_Channelx->CNDTR = DMA_InitStruct->DMA_BufferSize;

 
   
  DMAy_Channelx->CPAR = DMA_InitStruct->DMA_PeripheralBaseAddr;

 
   
  DMAy_Channelx->CMAR = DMA_InitStruct->DMA_MemoryBaseAddr;
}

 





void DMA_StructInit(DMA_InitTypeDef* DMA_InitStruct)
{
 
   
  DMA_InitStruct->DMA_PeripheralBaseAddr = 0;
   
  DMA_InitStruct->DMA_MemoryBaseAddr = 0;
   
  DMA_InitStruct->DMA_DIR = DMA_DIR_PeripheralSRC;
   
  DMA_InitStruct->DMA_BufferSize = 0;
   
  DMA_InitStruct->DMA_PeripheralInc = DMA_PeripheralInc_Disable;
   
  DMA_InitStruct->DMA_MemoryInc = DMA_MemoryInc_Disable;
   
  DMA_InitStruct->DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
   
  DMA_InitStruct->DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
   
  DMA_InitStruct->DMA_Mode = DMA_Mode_Normal;
   
  DMA_InitStruct->DMA_Priority = DMA_Priority_Low;
   
  DMA_InitStruct->DMA_M2M = DMA_M2M_Disable;
}

 







void DMA_Cmd(DMA_Channel_TypeDef* DMAy_Channelx, FunctionalState NewState)
{
   
  assert_param(IS_DMA_ALL_PERIPH(DMAy_Channelx));
  assert_param(IS_FUNCTIONAL_STATE(NewState));

  if (NewState != DISABLE)
  {
     
    DMAy_Channelx->CCR |= DMA_CCR1_EN;
  }
  else
  {
     
    DMAy_Channelx->CCR &= (uint16_t)(~DMA_CCR1_EN);
  }
}

 













void DMA_ITConfig(DMA_Channel_TypeDef* DMAy_Channelx, uint32_t DMA_IT, FunctionalState NewState)
{
   
  assert_param(IS_DMA_ALL_PERIPH(DMAy_Channelx));
  assert_param(IS_DMA_CONFIG_IT(DMA_IT));
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  if (NewState != DISABLE)
  {
     
    DMAy_Channelx->CCR |= DMA_IT;
  }
  else
  {
     
    DMAy_Channelx->CCR &= ~DMA_IT;
  }
}

 








void DMA_SetCurrDataCounter(DMA_Channel_TypeDef* DMAy_Channelx, uint16_t DataNumber)
{
   
  assert_param(IS_DMA_ALL_PERIPH(DMAy_Channelx));
  
 
   
  DMAy_Channelx->CNDTR = DataNumber;  
}

 







uint16_t DMA_GetCurrDataCounter(DMA_Channel_TypeDef* DMAy_Channelx)
{
   
  assert_param(IS_DMA_ALL_PERIPH(DMAy_Channelx));
   
  return ((uint16_t)(DMAy_Channelx->CNDTR));
}

 





















































FlagStatus DMA_GetFlagStatus(uint32_t DMAy_FLAG)
{
  FlagStatus bitstatus = RESET;
  uint32_t tmpreg = 0;
  
   
  assert_param(IS_DMA_GET_FLAG(DMAy_FLAG));

   
  if ((DMAy_FLAG & FLAG_Mask) != (uint32_t)RESET)
  {
     
    tmpreg = DMA2->ISR ;
  }
  else
  {
     
    tmpreg = DMA1->ISR ;
  }

   
  if ((tmpreg & DMAy_FLAG) != (uint32_t)RESET)
  {
     
    bitstatus = SET;
  }
  else
  {
     
    bitstatus = RESET;
  }
  
   
  return  bitstatus;
}

 





















































void DMA_ClearFlag(uint32_t DMAy_FLAG)
{
   
  assert_param(IS_DMA_CLEAR_FLAG(DMAy_FLAG));

   
  if ((DMAy_FLAG & FLAG_Mask) != (uint32_t)RESET)
  {
     
    DMA2->IFCR = DMAy_FLAG;
  }
  else
  {
     
    DMA1->IFCR = DMAy_FLAG;
  }
}

 





















































ITStatus DMA_GetITStatus(uint32_t DMAy_IT)
{
  ITStatus bitstatus = RESET;
  uint32_t tmpreg = 0;

   
  assert_param(IS_DMA_GET_IT(DMAy_IT));

   
  if ((DMAy_IT & FLAG_Mask) != (uint32_t)RESET)
  {
     
    tmpreg = DMA2->ISR;
  }
  else
  {
     
    tmpreg = DMA1->ISR;
  }

   
  if ((tmpreg & DMAy_IT) != (uint32_t)RESET)
  {
     
    bitstatus = SET;
  }
  else
  {
     
    bitstatus = RESET;
  }
   
  return  bitstatus;
}

 





















































void DMA_ClearITPendingBit(uint32_t DMAy_IT)
{
   
  assert_param(IS_DMA_CLEAR_IT(DMAy_IT));

   
  if ((DMAy_IT & FLAG_Mask) != (uint32_t)RESET)
  {
     
    DMA2->IFCR = DMAy_IT;
  }
  else
  {
     
    DMA1->IFCR = DMAy_IT;
  }
}

 



 



 



 
