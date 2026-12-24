 




















 
#include "stm32f10x_spi.h"
#include "stm32f10x_rcc.h"

 



 


 

 



 

 


 



 
#define CR1_SPE_Set          ((uint16_t)0x0040)
#define CR1_SPE_Reset        ((uint16_t)0xFFBF)

 
#define I2SCFGR_I2SE_Set     ((uint16_t)0x0400)
#define I2SCFGR_I2SE_Reset   ((uint16_t)0xFBFF)

 
#define CR1_CRCNext_Set      ((uint16_t)0x1000)

 
#define CR1_CRCEN_Set        ((uint16_t)0x2000)
#define CR1_CRCEN_Reset      ((uint16_t)0xDFFF)

 
#define CR2_SSOE_Set         ((uint16_t)0x0004)
#define CR2_SSOE_Reset       ((uint16_t)0xFFFB)

 
#define CR1_CLEAR_Mask       ((uint16_t)0x3040)
#define I2SCFGR_CLEAR_Mask   ((uint16_t)0xF040)

 
#define SPI_Mode_Select      ((uint16_t)0xF7FF)
#define I2S_Mode_Select      ((uint16_t)0x0800) 

 
#define I2S2_CLOCK_SRC       ((uint32_t)(0x00020000))
#define I2S3_CLOCK_SRC       ((uint32_t)(0x00040000))
#define I2S_MUL_MASK         ((uint32_t)(0x0000F000))
#define I2S_DIV_MASK         ((uint32_t)(0x000000F0))

 



 



 



 



 



 



 



 



 





void SPI_I2S_DeInit(SPI_TypeDef* SPIx)
{
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));

  if (SPIx == SPI1)
  {
     
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_SPI1, ENABLE);
     
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_SPI1, DISABLE);
  }
  else if (SPIx == SPI2)
  {
     
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_SPI2, ENABLE);
     
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_SPI2, DISABLE);
  }
  else
  {
    if (SPIx == SPI3)
    {
       
      RCC_APB1PeriphResetCmd(RCC_APB1Periph_SPI3, ENABLE);
       
      RCC_APB1PeriphResetCmd(RCC_APB1Periph_SPI3, DISABLE);
    }
  }
}

 







void SPI_Init(SPI_TypeDef* SPIx, SPI_InitTypeDef* SPI_InitStruct)
{
  uint16_t tmpreg = 0;
  
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));   
  
   
  assert_param(IS_SPI_DIRECTION_MODE(SPI_InitStruct->SPI_Direction));
  assert_param(IS_SPI_MODE(SPI_InitStruct->SPI_Mode));
  assert_param(IS_SPI_DATASIZE(SPI_InitStruct->SPI_DataSize));
  assert_param(IS_SPI_CPOL(SPI_InitStruct->SPI_CPOL));
  assert_param(IS_SPI_CPHA(SPI_InitStruct->SPI_CPHA));
  assert_param(IS_SPI_NSS(SPI_InitStruct->SPI_NSS));
  assert_param(IS_SPI_BAUDRATE_PRESCALER(SPI_InitStruct->SPI_BaudRatePrescaler));
  assert_param(IS_SPI_FIRST_BIT(SPI_InitStruct->SPI_FirstBit));
  assert_param(IS_SPI_CRC_POLYNOMIAL(SPI_InitStruct->SPI_CRCPolynomial));

 
   
  tmpreg = SPIx->CR1;
   
  tmpreg &= CR1_CLEAR_Mask;
   

   
   
   
   
   
   
  tmpreg |= (uint16_t)((uint32_t)SPI_InitStruct->SPI_Direction | SPI_InitStruct->SPI_Mode |
                  SPI_InitStruct->SPI_DataSize | SPI_InitStruct->SPI_CPOL |  
                  SPI_InitStruct->SPI_CPHA | SPI_InitStruct->SPI_NSS |  
                  SPI_InitStruct->SPI_BaudRatePrescaler | SPI_InitStruct->SPI_FirstBit);
   
  SPIx->CR1 = tmpreg;
  
   
  SPIx->I2SCFGR &= SPI_Mode_Select;		

 
   
  SPIx->CRCPR = SPI_InitStruct->SPI_CRCPolynomial;
}

 














void I2S_Init(SPI_TypeDef* SPIx, I2S_InitTypeDef* I2S_InitStruct)
{
  uint16_t tmpreg = 0, i2sdiv = 2, i2sodd = 0, packetlength = 1;
  uint32_t tmp = 0;
  RCC_ClocksTypeDef RCC_Clocks;
  uint32_t sourceclock = 0;
  
   
  assert_param(IS_SPI_23_PERIPH(SPIx));
  assert_param(IS_I2S_MODE(I2S_InitStruct->I2S_Mode));
  assert_param(IS_I2S_STANDARD(I2S_InitStruct->I2S_Standard));
  assert_param(IS_I2S_DATA_FORMAT(I2S_InitStruct->I2S_DataFormat));
  assert_param(IS_I2S_MCLK_OUTPUT(I2S_InitStruct->I2S_MCLKOutput));
  assert_param(IS_I2S_AUDIO_FREQ(I2S_InitStruct->I2S_AudioFreq));
  assert_param(IS_I2S_CPOL(I2S_InitStruct->I2S_CPOL));  

 
   
  SPIx->I2SCFGR &= I2SCFGR_CLEAR_Mask; 
  SPIx->I2SPR = 0x0002;
  
   
  tmpreg = SPIx->I2SCFGR;
  
   
  if(I2S_InitStruct->I2S_AudioFreq == I2S_AudioFreq_Default)
  {
    i2sodd = (uint16_t)0;
    i2sdiv = (uint16_t)2;   
  }
   
  else
  {
     
    if(I2S_InitStruct->I2S_DataFormat == I2S_DataFormat_16b)
    {
       
      packetlength = 1;
    }
    else
    {
       
      packetlength = 2;
    }

     
    if(((uint32_t)SPIx) == SPI2_BASE)
    {
       
      tmp = I2S2_CLOCK_SRC;
    }
    else 
    {
             
      tmp = I2S3_CLOCK_SRC;
    }

     

#ifdef STM32F10X_CL
    if((RCC->CFGR2 & tmp) != 0)
    {
       
      tmp = (uint32_t)((RCC->CFGR2 & I2S_MUL_MASK) >> 12);

             
      if((tmp > 5) && (tmp < 15))
      {
         
        tmp += 2;
      }
      else
      {
        if (tmp == 15)
        {
           
          tmp = 20;
        }
      }      
       
      sourceclock = (uint32_t)(((RCC->CFGR2 & I2S_DIV_MASK) >> 4) + 1);
      
       
      sourceclock = (uint32_t) ((HSE_Value / sourceclock) * tmp * 2); 
    }
    else
    {
       
      RCC_GetClocksFreq(&RCC_Clocks);      
      
       
      sourceclock = RCC_Clocks.SYSCLK_Frequency;
    }        
#else  
     
    RCC_GetClocksFreq(&RCC_Clocks);      
      
     
    sourceclock = RCC_Clocks.SYSCLK_Frequency;    
#endif      

     
    if(I2S_InitStruct->I2S_MCLKOutput == I2S_MCLKOutput_Enable)
    {
       
      tmp = (uint16_t)(((((sourceclock / 256) * 10) / I2S_InitStruct->I2S_AudioFreq)) + 5);
    }
    else
    {
       
      tmp = (uint16_t)(((((sourceclock / (32 * packetlength)) *10 ) / I2S_InitStruct->I2S_AudioFreq)) + 5);
    }
    
     
    tmp = tmp / 10;  
      
     
    i2sodd = (uint16_t)(tmp & (uint16_t)0x0001);
   
     
    i2sdiv = (uint16_t)((tmp - i2sodd) / 2);
   
     
    i2sodd = (uint16_t) (i2sodd << 8);
  }
  
   
  if ((i2sdiv < 2) || (i2sdiv > 0xFF))
  {
     
    i2sdiv = 2;
    i2sodd = 0;
  }

   
  SPIx->I2SPR = (uint16_t)(i2sdiv | (uint16_t)(i2sodd | (uint16_t)I2S_InitStruct->I2S_MCLKOutput));  
 
   
  tmpreg |= (uint16_t)(I2S_Mode_Select | (uint16_t)(I2S_InitStruct->I2S_Mode | \
                  (uint16_t)(I2S_InitStruct->I2S_Standard | (uint16_t)(I2S_InitStruct->I2S_DataFormat | \
                  (uint16_t)I2S_InitStruct->I2S_CPOL))));
 
     
  SPIx->I2SCFGR = tmpreg;   
}

 




void SPI_StructInit(SPI_InitTypeDef* SPI_InitStruct)
{
 
   
  SPI_InitStruct->SPI_Direction = SPI_Direction_2Lines_FullDuplex;
   
  SPI_InitStruct->SPI_Mode = SPI_Mode_Slave;
   
  SPI_InitStruct->SPI_DataSize = SPI_DataSize_8b;
   
  SPI_InitStruct->SPI_CPOL = SPI_CPOL_Low;
   
  SPI_InitStruct->SPI_CPHA = SPI_CPHA_1Edge;
   
  SPI_InitStruct->SPI_NSS = SPI_NSS_Hard;
   
  SPI_InitStruct->SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2;
   
  SPI_InitStruct->SPI_FirstBit = SPI_FirstBit_MSB;
   
  SPI_InitStruct->SPI_CRCPolynomial = 7;
}

 




void I2S_StructInit(I2S_InitTypeDef* I2S_InitStruct)
{
 
   
  I2S_InitStruct->I2S_Mode = I2S_Mode_SlaveTx;
  
   
  I2S_InitStruct->I2S_Standard = I2S_Standard_Phillips;
  
   
  I2S_InitStruct->I2S_DataFormat = I2S_DataFormat_16b;
  
   
  I2S_InitStruct->I2S_MCLKOutput = I2S_MCLKOutput_Disable;
  
   
  I2S_InitStruct->I2S_AudioFreq = I2S_AudioFreq_Default;
  
   
  I2S_InitStruct->I2S_CPOL = I2S_CPOL_Low;
}

 






void SPI_Cmd(SPI_TypeDef* SPIx, FunctionalState NewState)
{
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  if (NewState != DISABLE)
  {
     
    SPIx->CR1 |= CR1_SPE_Set;
  }
  else
  {
     
    SPIx->CR1 &= CR1_SPE_Reset;
  }
}

 






void I2S_Cmd(SPI_TypeDef* SPIx, FunctionalState NewState)
{
   
  assert_param(IS_SPI_23_PERIPH(SPIx));
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  if (NewState != DISABLE)
  {
     
    SPIx->I2SCFGR |= I2SCFGR_I2SE_Set;
  }
  else
  {
     
    SPIx->I2SCFGR &= I2SCFGR_I2SE_Reset;
  }
}

 













void SPI_I2S_ITConfig(SPI_TypeDef* SPIx, uint8_t SPI_I2S_IT, FunctionalState NewState)
{
  uint16_t itpos = 0, itmask = 0 ;
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  assert_param(IS_SPI_I2S_CONFIG_IT(SPI_I2S_IT));

   
  itpos = SPI_I2S_IT >> 4;

   
  itmask = (uint16_t)1 << (uint16_t)itpos;

  if (NewState != DISABLE)
  {
     
    SPIx->CR2 |= itmask;
  }
  else
  {
     
    SPIx->CR2 &= (uint16_t)~itmask;
  }
}

 












void SPI_I2S_DMACmd(SPI_TypeDef* SPIx, uint16_t SPI_I2S_DMAReq, FunctionalState NewState)
{
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  assert_param(IS_SPI_I2S_DMAREQ(SPI_I2S_DMAReq));
  if (NewState != DISABLE)
  {
     
    SPIx->CR2 |= SPI_I2S_DMAReq;
  }
  else
  {
     
    SPIx->CR2 &= (uint16_t)~SPI_I2S_DMAReq;
  }
}

 







void SPI_I2S_SendData(SPI_TypeDef* SPIx, uint16_t Data)
{
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  
   
  SPIx->DR = Data;
}

 






uint16_t SPI_I2S_ReceiveData(SPI_TypeDef* SPIx)
{
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  
   
  return SPIx->DR;
}

 








void SPI_NSSInternalSoftwareConfig(SPI_TypeDef* SPIx, uint16_t SPI_NSSInternalSoft)
{
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  assert_param(IS_SPI_NSS_INTERNAL(SPI_NSSInternalSoft));
  if (SPI_NSSInternalSoft != SPI_NSSInternalSoft_Reset)
  {
     
    SPIx->CR1 |= SPI_NSSInternalSoft_Set;
  }
  else
  {
     
    SPIx->CR1 &= SPI_NSSInternalSoft_Reset;
  }
}

 






void SPI_SSOutputCmd(SPI_TypeDef* SPIx, FunctionalState NewState)
{
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  if (NewState != DISABLE)
  {
     
    SPIx->CR2 |= CR2_SSOE_Set;
  }
  else
  {
     
    SPIx->CR2 &= CR2_SSOE_Reset;
  }
}

 








void SPI_DataSizeConfig(SPI_TypeDef* SPIx, uint16_t SPI_DataSize)
{
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  assert_param(IS_SPI_DATASIZE(SPI_DataSize));
   
  SPIx->CR1 &= (uint16_t)~SPI_DataSize_16b;
   
  SPIx->CR1 |= SPI_DataSize;
}

 




void SPI_TransmitCRC(SPI_TypeDef* SPIx)
{
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  
   
  SPIx->CR1 |= CR1_CRCNext_Set;
}

 






void SPI_CalculateCRC(SPI_TypeDef* SPIx, FunctionalState NewState)
{
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  assert_param(IS_FUNCTIONAL_STATE(NewState));
  if (NewState != DISABLE)
  {
     
    SPIx->CR1 |= CR1_CRCEN_Set;
  }
  else
  {
     
    SPIx->CR1 &= CR1_CRCEN_Reset;
  }
}

 








uint16_t SPI_GetCRC(SPI_TypeDef* SPIx, uint8_t SPI_CRC)
{
  uint16_t crcreg = 0;
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  assert_param(IS_SPI_CRC(SPI_CRC));
  if (SPI_CRC != SPI_CRC_Rx)
  {
     
    crcreg = SPIx->TXCRCR;
  }
  else
  {
     
    crcreg = SPIx->RXCRCR;
  }
   
  return crcreg;
}

 




uint16_t SPI_GetCRCPolynomial(SPI_TypeDef* SPIx)
{
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  
   
  return SPIx->CRCPR;
}

 








void SPI_BiDirectionalLineConfig(SPI_TypeDef* SPIx, uint16_t SPI_Direction)
{
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  assert_param(IS_SPI_DIRECTION(SPI_Direction));
  if (SPI_Direction == SPI_Direction_Tx)
  {
     
    SPIx->CR1 |= SPI_Direction_Tx;
  }
  else
  {
     
    SPIx->CR1 &= SPI_Direction_Rx;
  }
}

 
















FlagStatus SPI_I2S_GetFlagStatus(SPI_TypeDef* SPIx, uint16_t SPI_I2S_FLAG)
{
  FlagStatus bitstatus = RESET;
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  assert_param(IS_SPI_I2S_GET_FLAG(SPI_I2S_FLAG));
   
  if ((SPIx->SR & SPI_I2S_FLAG) != (uint16_t)RESET)
  {
     
    bitstatus = SET;
  }
  else
  {
     
    bitstatus = RESET;
  }
   
  return  bitstatus;
}

 
















void SPI_I2S_ClearFlag(SPI_TypeDef* SPIx, uint16_t SPI_I2S_FLAG)
{
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  assert_param(IS_SPI_I2S_CLEAR_FLAG(SPI_I2S_FLAG));
    
     
    SPIx->SR = (uint16_t)~SPI_I2S_FLAG;
}

 














ITStatus SPI_I2S_GetITStatus(SPI_TypeDef* SPIx, uint8_t SPI_I2S_IT)
{
  ITStatus bitstatus = RESET;
  uint16_t itpos = 0, itmask = 0, enablestatus = 0;

   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  assert_param(IS_SPI_I2S_GET_IT(SPI_I2S_IT));

   
  itpos = 0x01 << (SPI_I2S_IT & 0x0F);

   
  itmask = SPI_I2S_IT >> 4;

   
  itmask = 0x01 << itmask;

   
  enablestatus = (SPIx->CR2 & itmask) ;

   
  if (((SPIx->SR & itpos) != (uint16_t)RESET) && enablestatus)
  {
     
    bitstatus = SET;
  }
  else
  {
     
    bitstatus = RESET;
  }
   
  return bitstatus;
}

 

















void SPI_I2S_ClearITPendingBit(SPI_TypeDef* SPIx, uint8_t SPI_I2S_IT)
{
  uint16_t itpos = 0;
   
  assert_param(IS_SPI_ALL_PERIPH(SPIx));
  assert_param(IS_SPI_I2S_CLEAR_IT(SPI_I2S_IT));

   
  itpos = 0x01 << (SPI_I2S_IT & 0x0F);

   
  SPIx->SR = (uint16_t)~itpos;
}
 

 

 

 

 

 

 
