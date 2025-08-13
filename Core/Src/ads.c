//
// Created by asmin on 12/20/24.
//
#include <stdint.h>
#include "ads.h"
#include <stdio.h>
uint8_t ADS1256_Init(ADS1256_t *ads, SPI_HandleTypeDef *hspi, uint8_t drate, uint8_t gain, uint8_t buffer_en)
{
    ads->hspix = hspi;
    ads->pga = 1 << gain;

    ADS1256_CS(ads, 1);

    ADS1256_CMD_Send(ads, ADS1256_CMD_RESET);
    HAL_Delay(5);
    ADS1256_CMD_Send(ads, ADS1256_CMD_SDATAC);

    uint8_t tmp[5]; // buffer
    #ifdef DEBUG_ADS1256
        ADS1256_Register_Read(ads, ADS1256_REG_STATUS, tmp, 1);
	    printf("STATUS: %#.2x\n", tmp[0]);
    #endif

    // enable clockout | ADS1256_PGA1
    ADS1256_Register_Write(ads, ADS1256_REG_ADCON, ADS1256_CLKOUT_1 | gain);  // enable clockout = clkin/1
    #ifdef DEBUG_ADS1256
        ADS1256_Register_Read(ads, ADS1256_REG_ADCON, tmp, 1);
	    printf("ADCON: %#.2x\n", tmp[0]);
    #endif

    ADS1256_Register_Write(ads, ADS1256_REG_DRATE, drate);
    #ifdef DEBUG_ADS1256
        ADS1256_Register_Read(ads, ADS1256_REG_DRATE, tmp, 1);
	    printf("DRATE: %#.2x\n", tmp[0]);
    #endif

    ADS1256_Register_Write(ads, ADS1256_REG_IO, 0x00); // all GPIOs are outputs (do not leave floating) - D0 is CLKOUT
    #ifdef DEBUG_ADS1256
        ADS1256_Register_Read(ads, ADS1256_REG_IO, tmp, 1);
	    printf("IO   : %#.2x\n", tmp[0]);
    #endif

    ADS1256_CMD_Send(ads, ADS1256_CMD_SELFCAL);
    ADS1256_CS(ads, 0);
    ADS1256_DRDY_Wait(ads);  // wait ADS1256 to settle after self calibration

    return 0;
}


uint8_t ADS1256_DRDY_Wait(ADS1256_t *ads){
    while(HAL_GPIO_ReadPin(ads->drdyPort, ads->drdyPin) == GPIO_PIN_SET);
    return 0;
}


uint8_t ADS1256_CS(ADS1256_t *ads, uint8_t on)
{
    if(on) on = GPIO_PIN_RESET;
    else on = GPIO_PIN_SET;
    HAL_GPIO_WritePin( ads->csPort, ads->csPin, (GPIO_PinState)on);
    return 0;
}

void ADS1256_ADC_Code2Volt (ADS1256_t *ads, int32_t *pCode, float *pVolt, uint16_t size){
    for(uint8_t i=0; i<size; i++){
        // Vin = Code * 2 * (Vrefp - Vrefn) / ( PGA * 0x7FFFFF )
        if(pCode[i] & 0x800000) pCode[i] |= 0xff000000;  // fix 2's complement
        // do all calculations in float. don't change the order of factors --> (adsCode/0x7fffff) will always return 0
        pVolt[i] = ( (float)pCode[i] * (2.0f * ads->vref) ) / ( ads->pga * 8388607.0f );  // 0x7fffff = 8388607.0f
    }
}

float ADS1256_ADC_ReadVolt (ADS1256_t *ads){
    uint8_t spiRx[3] = {0,0,0};
    spiRx[0] = ADS1256_CMD_RDATA;

    ADS1256_CS(ads, 1);
    HAL_SPI_Transmit(ads->hspix, spiRx, 1, 10);
    HAL_Delay(1);
    HAL_SPI_Receive(ads->hspix, spiRx, 3, 10);
    ADS1256_CS(ads, 0);

#ifdef DEBUG_ADS1256
    printf("RDATA: %#.2x%.2x%.2x\n", spiRx[0], spiRx[1], spiRx[2]);
#endif

    // must be signed integer for 2's complement to work
    int32_t adsCode = (spiRx[0] << 16) | (spiRx[1] << 8) | (spiRx[2]);
    if(adsCode & 0x800000) adsCode |= 0xff000000;  // fix 2's complement
    // do all calculations in float. don't change the order of factors --> (adsCode/0x7fffff) will always return 0
    return ( (float)adsCode * (2.0f * ads->vref) ) / ( ads->pga * 8388607.0f );  // 0x7fffff = 8388607.0f
}


uint8_t ADS1256_Register_Read(ADS1256_t *ads, uint8_t reg, uint8_t* pData, uint8_t n)
{
    uint8_t spiTx[2];
    spiTx[0] = ADS1256_CMD_RREG | reg; // 1st command byte
    spiTx[1] = n-1;                    // 2nd command byte = bytes to be read -1

    ADS1256_CS(ads, 1);
    ADS1256_DRDY_Wait(ads);
    HAL_SPI_Transmit(ads->hspix, spiTx, 2, 1);
    HAL_Delay(1); // t6 delay (50*tCLKIN)
    HAL_SPI_Receive(ads->hspix, pData, n, 1);
    HAL_Delay(1); // t11 delay
    ADS1256_CS(ads, 0);
    return 0;
}


uint8_t ADS1256_Register_Write(ADS1256_t *ads, uint8_t reg, uint8_t data)
{
    uint8_t spiTx[3];
    spiTx[0] = ADS1256_CMD_WREG | reg; // 1st command byte
    spiTx[1] = 0;                      // 2nd command byte = payload length = 1 bytes -1 = 0
    spiTx[2] = data;

    ADS1256_CS(ads, 1);
    ADS1256_DRDY_Wait(ads);
    HAL_SPI_Transmit(ads->hspix, spiTx, 3, 10);
    HAL_Delay(1);
    ADS1256_CS(ads, 0);
    return 0;
}


uint8_t ADS1256_CMD_Send(ADS1256_t *ads, uint8_t cmd)
{
    uint8_t spiTx = cmd;
    ADS1256_CS(ads, 1);
    ADS1256_DRDY_Wait(ads);
    HAL_SPI_Transmit(ads->hspix, &spiTx, 1, 1);
    ADS1256_CS(ads, 0);

    return 0;
}


void ADS1256_Channel_Set(ADS1256_t *ads, int8_t channel)
{
    ADS1256_ChannelDiff_Set(ads, channel, ADS1256_MUXN_AINCOM);
}


uint8_t ADS1256_ChannelDiff_Set(ADS1256_t *ads, int8_t p_chan, int8_t n_chan)
{
    // uint8_t channels = ((p_chan << 4)&0xF0) | (n_chan & 0x0F);

    ADS1256_Register_Write(ads, ADS1256_REG_MUX, p_chan | n_chan);
    ADS1256_CMD_Send(ads, ADS1256_CMD_SYNC);
    ADS1256_CMD_Send(ads, ADS1256_CMD_WAKEUP);
#ifdef DEBUG_ADS1256
    uint8_t tmp = 0;
	ADS1256_Register_Read(ads, ADS1256_REG_MUX, &tmp, 1);
	printf("MUX  : %#.2x\n", tmp);
#endif
    // ADS1256_CMD_Send(ads, ADS1256_CMD_SYNC);
    // ADS1256_CMD_Send(ads, ADS1256_CMD_WAKEUP);
    return 0;
}
