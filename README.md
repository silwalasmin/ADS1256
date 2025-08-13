# STM32F4 ADS1256 24-bit ADC with ST7735 LCD Display

A real-time data acquisition system using STM32F4 Discovery board with ADS1256 24-bit ADC and ST7735 TFT LCD display. This project demonstrates high-precision analog voltage measurement with real-time visualization on a 128x160 color display.

## Features

- **High Precision Measurement**: 24-bit resolution using ADS1256 ADC
- **Real-time Display**: Live voltage readings on ST7735 1.8" TFT LCD (128x160)
- **Dual SPI Interface**: Independent SPI channels for ADC and LCD communication
- **Configurable Sampling Rate**: Currently set to 100 SPS (samples per second)


## Core Components
- **STM32F4 Discovery Board** (STM32F407VG)
- **ADS1256** 24-bit ADC module
- **ST7735** 1.8" TFT LCD Display (128x160 pixels)

### Pin Connections

#### ADS1256 ADC (SPI1)
| ADS1256 Pin | STM32F4 Pin | Description |
|-------------|-------------|-------------|
| SCLK | PA5 | SPI1 Clock |
| DIN (MOSI) | PA7 | SPI1 MOSI |
| DOUT (MISO) | PA6 | SPI1 MISO |
| CS | PB1 | Chip Select |
| DRDY | PC5 | Data Ready |
| GND | GND | Ground |
| VCC | 3.3V | Power Supply |

#### ST7735 LCD (SPI2)
| ST7735 Pin | STM32F4 Pin | Description |
|-------------|-------------|-------------|
| SCK | PB13 | SPI2 Clock |
| SDA (MOSI) | PB15 | SPI2 MOSI |
| CS | PD8 | Chip Select |
| RESET | PD11 | Reset |
| DC/RS | PD9 | Data/Command |
| GND | GND | Ground |
| VCC | 3.3V | Power Supply |

#### Status LEDs
The project uses 4 onboard LEDs for different indications:
- **LD6** (PD15): Orange LED - ADC activity indicator (blinks with each reading)
- **LD5** (PD14): Red LED
- **LD3** (PD13): Orange LED
- **LD4** (PD12): Green LED

## Project Structure

```
ADS1256/
├── Core/
│   ├── Inc/
│   │   ├── ads.h               # ADS1256 driver header (ported)
│   │   ├── fonts.h             # Font definitions
│   │   ├── GFX_FUNCTIONS.h     # Graphics functions
│   │   ├── gpio.h              # GPIO configuration
│   │   ├── main.h              # Main header with pin definitions
│   │   ├── spi.h               # SPI configuration header
│   │   ├── st7735.h            # ST7735 LCD driver header
│   │   ├── stm32f4xx_hal_conf.h # HAL configuration
│   │   └── stm32f4xx_it.h      # Interrupt handlers
│   └── Src/
│       ├── ads.c               # ADS1256 driver implementation (ported)
│       ├── fonts.c             # Font data arrays
│       ├── GFX_FUNCTIONS.c     # Graphics implementation
│       ├── gpio.c              # GPIO initialization
│       ├── main.c              # Main application code
│       ├── spi.c               # SPI1 & SPI2 initialization
│       ├── st7735.c            # ST7735 driver implementation
│       ├── stm32f4xx_hal_msp.c # HAL MSP configuration
│       ├── stm32f4xx_it.c      # Interrupt service routines
│       ├── syscalls.c          # System calls
│       ├── sysmem.c            # Memory management
│       └── system_stm32f4xx.c  # System configuration
├── Drivers/                     # STM32 HAL drivers
├── Middlewares/                 # Middleware components
├── USB_HOST/                    # USB Host stack
├── Startup/                     # Startup files
├── .cproject                    # Eclipse CDT project file
├── .gitignore                   # Git ignore rules
├── .mxproject                   # STM32CubeMX project file
├── .project                     # Eclipse project file
├── ADS1256.ioc                  # STM32CubeMX configuration
├── CMakeLists.txt              # CMake configuration
└── README.md                   # This file
```

## Getting Started

### Prerequisites
- **STM32CubeMX** and **CLion with OpenOCD**

### Building and Flashing

1. Clone the repository:
```bash
git clone https://github.com/silwalasmin/ADS1256.git
cd ADS1256
```
2. Open the project in CLion:
   - File → Open → Select the ADS1256 folder
   - CLion will automatically detect the CMakeLists.txt
   - Ensure STM32CubeMX plugin is installed and configured 
   - The project will load with all configurations
3. Build the project:
   - The project will compile using arm-none-eabi-gcc
4. Connect your STM32F4 Discovery board via USB

5. Flash and Debug:
   - Click the Debug button or press Shift+F9
   - OpenOCD will automatically start and flash the firmware
   - The debugger will connect to the target


##  Applications

- Sensor data logging
- Educational projects for learning embedded systems

## Library Credits

- **ADS1256 Library**: Ported to STM32 HAL from original Arduino/AVR implementations
- **ST7735 Driver**: Based on Adafruit ST7735 library, adapted for STM32
- **STM32 HAL**: STMicroelectronics Hardware Abstraction Layer

##  Future Enhancements

- [ ] Multi-channel scanning mode with automatic channel switching
- [ ] SD card data logging for long-term measurements
- [ ] USB data streaming to PC for real-time analysis

## Author

Asmin Silwal - [@silwalasmin](https://github.com/silwalasmin)

## 🙏 Acknowledgments

- STMicroelectronics for the STM32 HAL Library
- Texas Instruments for the ADS1256 datasheet and reference designs
- The open-source community for various driver implementations
- Contributors who helped port and optimize the libraries

---
