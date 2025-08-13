//
// Created by asmin on 12/20/24.
//

#ifndef ADS_H
#define	ADS_H

#define STM32F4

#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_spi.h"


// reference voltage
#define ADS1256_VREF (2.5f)
#define ADS1256_OSC_FREQ (7680000)


// ADS1256 Register
#define ADS1256_REG_STATUS 0x00
#define ADS1256_REG_MUX    0x01
#define ADS1256_REG_ADCON  0x02
#define ADS1256_REG_DRATE  0x03
#define ADS1256_REG_IO     0x04
#define ADS1256_REG_OFC0   0x05
#define ADS1256_REG_OFC1   0x06
#define ADS1256_REG_OFC2   0x07
#define ADS1256_REG_FSC0   0x08
#define ADS1256_REG_FSC1   0x09
#define ADS1256_REG_FSC2   0x0A


#define ADS1256_CMD_WAKEUP   0x00
#define ADS1256_CMD_RDATA    0x01
#define ADS1256_CMD_RDATAC   0x03
#define ADS1256_CMD_SDATAC   0x0f
#define ADS1256_CMD_RREG     0x10
#define ADS1256_CMD_WREG     0x50
#define ADS1256_CMD_SELFCAL  0xF0
#define ADS1256_CMD_SELFOCAL 0xF1
#define ADS1256_CMD_SELFGCAL 0xF2
#define ADS1256_CMD_SYSOCAL  0xF3
#define ADS1256_CMD_SYSGCAL  0xF4
#define ADS1256_CMD_SYNC     0xFC
#define ADS1256_CMD_STANDBY  0xFD
#define ADS1256_CMD_RESET    0xFE

#define ADS1256_BUFON   0x02
#define ADS1256_BUFOFF  0x00

#define ADS1256_CLKOUT_OFF     0x00
#define ADS1256_CLKOUT_1       0x20
#define ADS1256_CLKOUT_HALF    0x40
#define ADS1256_CLKOUT_QUARTER 0x60

#define ADS1256_RDATA     0x01    // Read Data
#define ADS1256_RDATAC    0x03    // Read Data Continuously
#define ADS1256_SDATAC    0x0F    // Stop Read Data Continuously
#define ADS1256_RREG      0x10    // Read from REG
#define ADS1256_WREG      0x50    // Write to REG
#define ADS1256_SELFCAL   0xF0    // Offset and Gain Self-Calibration
#define ADS1256_SELFOCAL  0xF1    // Offset Self-Calibration
#define ADS1256_SELFGCAL  0xF2    // Gain Self-Calibration
#define ADS1256_SYSOCAL   0xF3    // System Offset Calibration
#define ADS1256_SYSGCAL   0xF4    // System Gain Calibration
#define ADS1256_SYNC      0xFC    // Synchronize the A/D Conversion
#define ADS1256_STANDBY   0xFD    // Begin Standby Mode
#define ADS1256_RESET     0xFE    //Reset to Power-Up Values
#define ADS1256_WAKEUP    0xFF    // Completes SYNC and Exits Standby Mode

// multiplexer codes
#define ADS1256_MUXP_AIN0 0x00
#define ADS1256_MUXP_AIN1 0x10
#define ADS1256_MUXP_AIN2 0x20
#define ADS1256_MUXP_AIN3 0x30
#define ADS1256_MUXP_AIN4 0x40
#define ADS1256_MUXP_AIN5 0x50
#define ADS1256_MUXP_AIN6 0x60
#define ADS1256_MUXP_AIN7 0x70
#define ADS1256_MUXP_AINCOM 0x80

#define ADS1256_MUXN_AIN0 0x00
#define ADS1256_MUXN_AIN1 0x01
#define ADS1256_MUXN_AIN2 0x02
#define ADS1256_MUXN_AIN3 0x03
#define ADS1256_MUXN_AIN4 0x04
#define ADS1256_MUXN_AIN5 0x05
#define ADS1256_MUXN_AIN6 0x06
#define ADS1256_MUXN_AIN7 0x07
#define ADS1256_MUXN_AINCOM 0x08

// gain codes
#define ADS1256_PGA1    0x00
#define ADS1256_PGA2    0x01
#define ADS1256_PGA4    0x02
#define ADS1256_PGA8    0x03
#define ADS1256_PGA16   0x04
#define ADS1256_PGA32   0x05
#define ADS1256_PGA64   0x06


#define ADS1256_DRATE_30000SPS 0xF0
#define ADS1256_DRATE_15000SPS 0xE0
#define ADS1256_DRATE_7500SPS 0xD0
#define ADS1256_DRATE_3750SPS 0xC0
#define ADS1256_DRATE_2000SPS 0xB0
#define ADS1256_DRATE_1000SPS 0xA1
#define ADS1256_DRATE_500SPS 0x92
#define ADS1256_DRATE_100SPS 0x82
#define ADS1256_DRATE_60SPS 0x72
#define ADS1256_DRATE_50SPS 0x63
#define ADS1256_DRATE_30SPS 0x53
#define ADS1256_DRATE_25SPS 0x43
#define ADS1256_DRATE_15SPS 0x33
#define ADS1256_DRATE_10SPS 0x23
#define ADS1256_DRATE_5SPS 0x13
#define ADS1256_DRATE_2_5SPS 0x03

typedef struct {
    SPI_HandleTypeDef *hspix;
    float vref;
    uint8_t pga;
    float convFactor;
    uint32_t oscFreq;
    GPIO_TypeDef *csPort;
    uint16_t csPin;
    GPIO_TypeDef *drdyPort;
    uint16_t drdyPin;
} ADS1256_t;

uint8_t ADS1256_CS(ADS1256_t *ads, uint8_t on);
uint8_t ADS1256_DRDY_Wait(ADS1256_t *ads);
uint8_t ADS1256_Init(ADS1256_t *ads, SPI_HandleTypeDef *hspi, uint8_t drate, uint8_t gain, uint8_t buffer_en);
uint8_t ADS1256_Register_Read(ADS1256_t *ads, uint8_t reg, uint8_t *pData, uint8_t n);
uint8_t ADS1256_Register_Write(ADS1256_t *ads, uint8_t reg, uint8_t data);
uint8_t ADS1256_CMD_Send(ADS1256_t *ads, uint8_t cmd);
void ADS1256_ADC_Code2Volt(ADS1256_t *ads, int32_t *pCode, float *pVolt, uint16_t size);
float ADS1256_ADC_ReadVolt(ADS1256_t *ads);

void ADS1256_Channel_Set(ADS1256_t *ads, int8_t chan);
uint8_t ADS1256_ChannelDiff_Set(ADS1256_t *ads, int8_t p_chan, int8_t n_chan);
// float    ADS1256_Read_Channel    (ADS1256_t *ads );

uint8_t ADS1256_Delay_Cycles(ADS1256_t *ads, uint32_t cycles);
uint32_t ADS1256_read_uint24(ADS1256_t *ads);
uint32_t ADS1256_read_uint32(ADS1256_t *ads);
float ADS1256_read_float32(ADS1256_t *ads);

#endif
