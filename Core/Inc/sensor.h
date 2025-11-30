#ifndef __SENSOR_H__
#define __SENSOR_H__

#include 	<stdint.h>
#include 	<stdbool.h>
#include 	"stm32wlxx_hal.h"

#define 	SPI_NSS_PRT		GPIOA
#define 	SPI_NSS_PIN		GPIO_PIN_4

#define 	EN_PRT			GPIOA
#define 	EN_PIN			GPIO_PIN_8

#define 	LED_PRT			GPIOA
#define 	LED_PIN			GPIO_PIN_1

#define 	SPI_ENABLED()	 HAL_GPIO_WritePin(SPI_NSS_PRT, SPI_NSS_PIN, GPIO_PIN_RESET)
#define 	SPI_DISABLED()	 HAL_GPIO_WritePin(SPI_NSS_PRT, SPI_NSS_PIN, GPIO_PIN_SET)

#define 	EN_ENABLED()	 HAL_GPIO_WritePin(EN_PRT, EN_PIN, GPIO_PIN_SET)
#define 	EN_DISABLED()	 HAL_GPIO_WritePin(EN_PRT, EN_PIN, GPIO_PIN_RESET)

#define		AD7124_RW 			1   	/* Read and Write */
#define		AD7124_R  			2   	/* Read only */
#define 	AD7124_W  			3   	/* Write only */

#define 	AD7124_INVALID_VAL 	-1 		/* Invalid argument */
#define 	AD7124_COMM_ERR 	-2    	/* Communication error on receive */
#define 	AD7124_TIMEOUT 		-3     	/* A timeout has occured *

/* AD7124 Register Map */
#define AD7124_COMM_REG      0x00
#define AD7124_STATUS_REG    0x00
#define AD7124_ADC_CTRL_REG  0x01
#define AD7124_DATA_REG      0x02
#define AD7124_IO_CTRL1_REG  0x03
#define AD7124_IO_CTRL2_REG  0x04
#define AD7124_ID_REG        0x05
#define AD7124_ERR_REG       0x06
#define AD7124_ERREN_REG     0x07
#define AD7124_CH0_MAP_REG   0x09
#define AD7124_CH1_MAP_REG   0x0A
#define AD7124_CH2_MAP_REG   0x0B
#define AD7124_CH3_MAP_REG   0x0C
#define AD7124_CH4_MAP_REG   0x0D
#define AD7124_CH5_MAP_REG   0x0E
#define AD7124_CH6_MAP_REG   0x0F
#define AD7124_CH7_MAP_REG   0x10
#define AD7124_CH8_MAP_REG   0x11
#define AD7124_CH9_MAP_REG   0x12
#define AD7124_CH10_MAP_REG  0x13
#define AD7124_CH11_MAP_REG  0x14
#define AD7124_CH12_MAP_REG  0x15
#define AD7124_CH13_MAP_REG  0x16
#define AD7124_CH14_MAP_REG  0x17
#define AD7124_CH15_MAP_REG  0x18
#define AD7124_CFG0_REG      0x19
#define AD7124_CFG1_REG      0x1A
#define AD7124_CFG2_REG      0x1B
#define AD7124_CFG3_REG      0x1C
#define AD7124_CFG4_REG      0x1D
#define AD7124_CFG5_REG      0x1E
#define AD7124_CFG6_REG      0x1F
#define AD7124_CFG7_REG      0x20
#define AD7124_FILT0_REG     0x21
#define AD7124_FILT1_REG     0x22
#define AD7124_FILT2_REG     0x23
#define AD7124_FILT3_REG     0x24
#define AD7124_FILT4_REG     0x25
#define AD7124_FILT5_REG     0x26
#define AD7124_FILT6_REG     0x27
#define AD7124_FILT7_REG     0x28
#define AD7124_OFFS0_REG     0x29
#define AD7124_OFFS1_REG     0x2A
#define AD7124_OFFS2_REG     0x2B
#define AD7124_OFFS3_REG     0x2C
#define AD7124_OFFS4_REG     0x2D
#define AD7124_OFFS5_REG     0x2E
#define AD7124_OFFS6_REG     0x2F
#define AD7124_OFFS7_REG     0x30
#define AD7124_GAIN0_REG     0x31
#define AD7124_GAIN1_REG     0x32
#define AD7124_GAIN2_REG     0x33
#define AD7124_GAIN3_REG     0x34
#define AD7124_GAIN4_REG     0x35
#define AD7124_GAIN5_REG     0x36
#define AD7124_GAIN6_REG     0x37
#define AD7124_GAIN7_REG     0x38

/* Communication Register bits */
#define AD7124_COMM_REG_WEN    (0 << 7)
#define AD7124_COMM_REG_WR     (0 << 6)
#define AD7124_COMM_REG_RD     (1 << 6)
#define AD7124_COMM_REG_RA(x)  ((x) & 0x3F)

/* Status Register bits */
#define AD7124_STATUS_REG_RDY          (1 << 7)
#define AD7124_STATUS_REG_ERROR_FLAG   (1 << 6)
#define AD7124_STATUS_REG_POR_FLAG     (1 << 4)
#define AD7124_STATUS_REG_CH_ACTIVE(x) ((x) & 0xF)

/* ADC_Control Register bits */
#define AD7124_ADC_CTRL_REG_DOUT_RDY_DEL   (1 << 12)
#define AD7124_ADC_CTRL_REG_CONT_READ      (1 << 11)
#define AD7124_ADC_CTRL_REG_DATA_STATUS    (1 << 10)
#define AD7124_ADC_CTRL_REG_CS_EN          (1 << 9)
#define AD7124_ADC_CTRL_REG_REF_EN         (1 << 8)
#define AD7124_ADC_CTRL_REG_POWER_MODE(x)  (((x) & 0x3) << 6)
#define AD7124_ADC_CTRL_REG_MODE(x)        (((x) & 0xF) << 2)
#define AD7124_ADC_CTRL_REG_CLK_SEL(x)     (((x) & 0x3) << 0)

/* IO_Control_1 Register bits */
#define AD7124_IO_CTRL1_REG_GPIO_DAT2     (1 << 23)
#define AD7124_IO_CTRL1_REG_GPIO_DAT1     (1 << 22)
#define AD7124_IO_CTRL1_REG_GPIO_CTRL2    (1 << 19)
#define AD7124_IO_CTRL1_REG_GPIO_CTRL1    (1 << 18)
#define AD7124_IO_CTRL1_REG_PDSW          (1 << 15)
#define AD7124_IO_CTRL1_REG_IOUT1(x)      (((x) & 0x7) << 11)
#define AD7124_IO_CTRL1_REG_IOUT0(x)      (((x) & 0x7) << 8)
#define AD7124_IO_CTRL1_REG_IOUT_CH1(x)   (((x) & 0xF) << 4)
#define AD7124_IO_CTRL1_REG_IOUT_CH0(x)   (((x) & 0xF) << 0)

/* IO_Control_1 AD7124-8 specific bits */
#define AD7124_8_IO_CTRL1_REG_GPIO_DAT4     (1 << 23)
#define AD7124_8_IO_CTRL1_REG_GPIO_DAT3     (1 << 22)
#define AD7124_8_IO_CTRL1_REG_GPIO_DAT2     (1 << 21)
#define AD7124_8_IO_CTRL1_REG_GPIO_DAT1     (1 << 20)
#define AD7124_8_IO_CTRL1_REG_GPIO_CTRL4    (1 << 19)
#define AD7124_8_IO_CTRL1_REG_GPIO_CTRL3    (1 << 18)
#define AD7124_8_IO_CTRL1_REG_GPIO_CTRL2    (1 << 17)
#define AD7124_8_IO_CTRL1_REG_GPIO_CTRL1    (1 << 16)

/* IO_Control_2 Register bits */
#define AD7124_IO_CTRL2_REG_GPIO_VBIAS7   (1 << 15)
#define AD7124_IO_CTRL2_REG_GPIO_VBIAS6   (1 << 14)
#define AD7124_IO_CTRL2_REG_GPIO_VBIAS5   (1 << 11)
#define AD7124_IO_CTRL2_REG_GPIO_VBIAS4   (1 << 10)
#define AD7124_IO_CTRL2_REG_GPIO_VBIAS3   (1 << 5)
#define AD7124_IO_CTRL2_REG_GPIO_VBIAS2   (1 << 4)
#define AD7124_IO_CTRL2_REG_GPIO_VBIAS1   (1 << 1)
#define AD7124_IO_CTRL2_REG_GPIO_VBIAS0   (1 << 0)

/* IO_Control_2 AD7124-8 specific bits */
#define AD7124_8_IO_CTRL2_REG_GPIO_VBIAS15  (1 << 15)
#define AD7124_8_IO_CTRL2_REG_GPIO_VBIAS14  (1 << 14)
#define AD7124_8_IO_CTRL2_REG_GPIO_VBIAS13  (1 << 13)
#define AD7124_8_IO_CTRL2_REG_GPIO_VBIAS12  (1 << 12)
#define AD7124_8_IO_CTRL2_REG_GPIO_VBIAS11  (1 << 11)
#define AD7124_8_IO_CTRL2_REG_GPIO_VBIAS10  (1 << 10)
#define AD7124_8_IO_CTRL2_REG_GPIO_VBIAS9   (1 << 9)
#define AD7124_8_IO_CTRL2_REG_GPIO_VBIAS8   (1 << 8)
#define AD7124_8_IO_CTRL2_REG_GPIO_VBIAS7   (1 << 7)
#define AD7124_8_IO_CTRL2_REG_GPIO_VBIAS6   (1 << 6)
#define AD7124_8_IO_CTRL2_REG_GPIO_VBIAS5   (1 << 5)
#define AD7124_8_IO_CTRL2_REG_GPIO_VBIAS4   (1 << 4)
#define AD7124_8_IO_CTRL2_REG_GPIO_VBIAS3   (1 << 3)
#define AD7124_8_IO_CTRL2_REG_GPIO_VBIAS2   (1 << 2)
#define AD7124_8_IO_CTRL2_REG_GPIO_VBIAS1   (1 << 1)
#define AD7124_8_IO_CTRL2_REG_GPIO_VBIAS0   (1 << 0)

/* ID Register bits */
#define AD7124_ID_REG_DEVICE_ID(x)   (((x) & 0xF) << 4)
#define AD7124_ID_REG_SILICON_REV(x) (((x) & 0xF) << 0)

/* Error Register bits */
#define AD7124_ERR_REG_LDO_CAP_ERR        (1 << 19)
#define AD7124_ERR_REG_ADC_CAL_ERR        (1 << 18)
#define AD7124_ERR_REG_ADC_CONV_ERR       (1 << 17)
#define AD7124_ERR_REG_ADC_SAT_ERR        (1 << 16)
#define AD7124_ERR_REG_AINP_OV_ERR        (1 << 15)
#define AD7124_ERR_REG_AINP_UV_ERR        (1 << 14)
#define AD7124_ERR_REG_AINM_OV_ERR        (1 << 13)
#define AD7124_ERR_REG_AINM_UV_ERR        (1 << 12)
#define AD7124_ERR_REG_REF_DET_ERR        (1 << 11)
#define AD7124_ERR_REG_DLDO_PSM_ERR       (1 << 9)
#define AD7124_ERR_REG_ALDO_PSM_ERR       (1 << 7)
#define AD7124_ERR_REG_SPI_IGNORE_ERR     (1 << 6)
#define AD7124_ERR_REG_SPI_SLCK_CNT_ERR   (1 << 5)
#define AD7124_ERR_REG_SPI_READ_ERR       (1 << 4)
#define AD7124_ERR_REG_SPI_WRITE_ERR      (1 << 3)
#define AD7124_ERR_REG_SPI_CRC_ERR        (1 << 2)
#define AD7124_ERR_REG_MM_CRC_ERR         (1 << 1)
#define AD7124_ERR_REG_ROM_CRC_ERR        (1 << 0)

/* Error_En Register bits */
#define AD7124_ERREN_REG_MCLK_CNT_EN           (1 << 22)
#define AD7124_ERREN_REG_LDO_CAP_CHK_TEST_EN   (1 << 21)
#define AD7124_ERREN_REG_LDO_CAP_CHK(x)        (((x) & 0x3) << 19)
#define AD7124_ERREN_REG_ADC_CAL_ERR_EN        (1 << 18)
#define AD7124_ERREN_REG_ADC_CONV_ERR_EN       (1 << 17)
#define AD7124_ERREN_REG_ADC_SAT_ERR_EN        (1 << 16)
#define AD7124_ERREN_REG_AINP_OV_ERR_EN        (1 << 15)
#define AD7124_ERREN_REG_AINP_UV_ERR_EN        (1 << 14)
#define AD7124_ERREN_REG_AINM_OV_ERR_EN        (1 << 13)
#define AD7124_ERREN_REG_AINM_UV_ERR_EN        (1 << 12)
#define AD7124_ERREN_REG_REF_DET_ERR_EN        (1 << 11)
#define AD7124_ERREN_REG_DLDO_PSM_TRIP_TEST_EN (1 << 10)
#define AD7124_ERREN_REG_DLDO_PSM_ERR_ERR      (1 << 9)
#define AD7124_ERREN_REG_ALDO_PSM_TRIP_TEST_EN (1 << 8)
#define AD7124_ERREN_REG_ALDO_PSM_ERR_EN       (1 << 7)
#define AD7124_ERREN_REG_SPI_IGNORE_ERR_EN     (1 << 6)
#define AD7124_ERREN_REG_SPI_SCLK_CNT_ERR_EN   (1 << 5)
#define AD7124_ERREN_REG_SPI_READ_ERR_EN       (1 << 4)
#define AD7124_ERREN_REG_SPI_WRITE_ERR_EN      (1 << 3)
#define AD7124_ERREN_REG_SPI_CRC_ERR_EN        (1 << 2)
#define AD7124_ERREN_REG_MM_CRC_ERR_EN         (1 << 1)
#define AD7124_ERREN_REG_ROM_CRC_ERR_EN        (1 << 0)

/* Channel Registers 0-15 bits */
#define AD7124_CH_MAP_REG_CH_ENABLE    (1 << 15)
#define AD7124_CH_MAP_REG_SETUP(x)     (((x) & 0x7) << 12)
#define AD7124_CH_MAP_REG_AINP(x)      (((x) & 0x1F) << 5)
#define AD7124_CH_MAP_REG_AINM(x)      (((x) & 0x1F) << 0)

/* Configuration Registers 0-7 bits */
#define AD7124_CFG_REG_BIPOLAR     (1 << 11)
#define AD7124_CFG_REG_BURNOUT(x)  (((x) & 0x3) << 9)
#define AD7124_CFG_REG_REF_BUFP    (1 << 8)
#define AD7124_CFG_REG_REF_BUFM    (1 << 7)
#define AD7124_CFG_REG_AIN_BUFP    (1 << 6)
#define AD7124_CFG_REG_AINN_BUFM   (1 << 5)
#define AD7124_CFG_REG_REF_SEL(x)  ((x) & 0x3) << 3
#define AD7124_CFG_REG_PGA(x)      (((x) & 0x7) << 0)

/* Filter Register 0-7 bits */
#define AD7124_FILT_REG_FILTER(x)         (((x) & 0x7) << 21)
#define AD7124_FILT_REG_REJ60             (1 << 20)
#define AD7124_FILT_REG_POST_FILTER(x)    (((x) & 0x7) << 17)
#define AD7124_FILT_REG_SINGLE_CYCLE      (1 << 16)
#define AD7124_FILT_REG_FS(x)             (((x) & 0x7FF) << 0)

/******************************************************************************/
/******************* AD7124 Constants *****************************************/
/******************************************************************************/
#define AD7124_CRC8_POLYNOMIAL_REPRESENTATION 0x07 /* x8 + x2 + x + 1 */
#define AD7124_DISABLE_CRC 0
#define AD7124_USE_CRC 1


//------------------------------------

#define AD7124_DEFAULT_TIMEOUT_MS 200 		// milliseconds
#define AD7124_MAX_CHANNELS 16 				// not sure if this will be used yet

typedef enum
{
    AD7124_OpMode_Continuous = 0,            // Continuous conversion mode (default). In continuous conversion mode, the ADC continuously performs conversions and places the result in the data register.
    AD7124_OpMode_SingleConv,                // Single conversion mode. When single conversion mode is selected, the ADC powers up and performs a single conversion on the selected channel.
    AD7124_OpMode_Standby,                   // Standby mode. In standby mode, all sections of the AD7124 can be powered down except the LDOs.
    AD7124_OpMode_PowerDown,                 // Power-down mode. In power-down mode, all the AD7124 circuitry is powered down, including the current sources, power switch, burnout currents, bias voltage generator, and clock circuitry.
    AD7124_OpMode_Idle,                      // Idle mode. In idle mode, the ADC filter and modulator are held in a reset state even though the modulator clocks continue to be provided.
    AD7124_OpMode_InternalOffsetCalibration, // Internal zero-scale (offset) calibration. An internal short is automatically connected to the input. RDY goes high when the calibration is initiated and returns low when the calibration is complete.
    AD7124_OpMode_InternalGainCalibration,   // Internal full-scale (gain) calibration. A full-scale input voltage is automatically connected to the selected analog input for this calibration. */
    AD7124_OpMode_SystemOffsetCalibration,   // System zero-scale (offset) calibration. Connect the system zero-scale input to the channel input pins of the selected channel. RDY goes high when the calibration is initiated and returns low when the calibration is complete.
    AD7124_OpMode_SystemGainCalibration      // System full-scale (gain) calibration. Connect the system full-scale input to the channel input pins of the selected channel. RDY goes high when the calibration is initiated and returns low when the calibration is complete.
}AD7124_OperatingModes;

typedef enum
{
    AD7124_LowPower = 0,
    AD7124_MidPower,
    AD7124_FullPower
}AD7124_PowerModes;

typedef enum
{
    AD7124_Clk_Internal = 0,       // internal 614.4 kHz clock. The internal clock is not available at the CLK pin.
    AD7124_Clk_InternalWithOutput, // internal 614.4 kHz clock. This clock is available at the CLK pin.
    AD7124_Clk_External,           // external 614.4 kHz clock.
    AD7124_Clk_ExternalDiv4        // external clock. The external clock is divided by 4 within the AD7124.
}AD7124_ClkSources;

typedef enum
{
    AD7124_Input_AIN0 = 0,
    AD7124_Input_AIN1,
    AD7124_Input_AIN2,
    AD7124_Input_AIN3,
    AD7124_Input_AIN4,
    AD7124_Input_AIN5,
    AD7124_Input_AIN6,
    AD7124_Input_AIN7,
    AD7124_Input_AIN8,
    AD7124_Input_AIN9,
    AD7124_Input_AIN10,
    AD7124_Input_AIN11,
    AD7124_Input_AIN12,
    AD7124_Input_AIN13,
    AD7124_Input_AIN14,
    AD7124_Input_AIN15,
    AD7124_Input_TEMP = 16, // Temperature sensor (internal)
    AD7124_Input_AVSS,      // Connect to AVss
    AD7124_Input_REF,       // Connect to Internal reference
    AD7124_Input_DGND,      // Connect to DGND.
    AD7124_Input_AVDD6P,    // (AVdd − AVss)/6+. Use in conjunction with (AVdd − AVss)/6− to monitor supply AVdd − AVss .
    AD7124_Input_AVDD6M,    // (AVdd − AVss)/6−. Use in conjunction with (AVdd − AVss)/6+ to monitor supply AVdd − AVss .
    AD7124_Input_IOVDD6P,   // (IOVdd − DGND)/6+. Use in conjunction with (IOVdd − DGND)/6− to monitor IOVdd − DGND.
    AD7124_Input_IOVDD6M,   // (IOVdd − DGND)/6−. Use in conjunction with (IOVdd − DGND)/6+ to monitor IOVdd − DGND.
    AD7124_Input_ALDO6P,    // (ALDO − AVss)/6+. Use in conjunction with (ALDO − AVss)/6− to monitor the analog LDO.
    AD7124_Input_ALDO6M,    // (ALDO − AVss)/6−. Use in conjunction with (ALDO − AVss)/6+ to monitor the analog LDO.
    AD7124_Input_DLDO6P,    // (DLDO − DGND)/6+. Use in conjunction with (DLDO − DGND)/6− to monitor the digital LDO.
    AD7124_Input_DLDO6M,    // (DLDO − DGND)/6−. Use in conjunction with (DLDO − DGND)/6+ to monitor the digital LDO.
    AD7124_Input_V20mVP,    // V_20MV_P. Use in conjunction with V_20MV_M to apply a 20 mV p-p signal to the ADC.
    AD7124_Input_V20mVM     // V_20MV_M. Use in conjunction with V_20MV_P to apply a 20 mV p-p signal to the ADC.
}AD7124_InputSel;

typedef enum
{
    AD7124_Gain_1 = 0, // Gain 1, Input Range When VREF = 2.5 V: ±2.5 V
    AD7124_Gain_2,     // Gain 2, Input Range When VREF = 2.5 V: ±1.25 V
    AD7124_Gain_4,     // Gain 4, Input Range When VREF = 2.5 V: ± 625 mV
    AD7124_Gain_8,     // Gain 8, Input Range When VREF = 2.5 V: ±312.5 mV
    AD7124_Gain_16,    // Gain 16, Input Range When VREF = 2.5 V: ±156.25 mV
    AD7124_Gain_32,    // Gain 32, Input Range When VREF = 2.5 V: ±78.125 mV
    AD7124_Gain_64,    // Gain 64, Input Range When VREF = 2.5 V: ±39.06 mV
    AD7124_Gain_128    // Gain 128, Input Range When VREF = 2.5 V: ±19.53 mV
}AD7124_GainSel;

//NOTE: These are different for the AD7124-8
typedef enum
{
    AD7124_VBias_AIN0 = 0x00,
    AD7124_VBias_AIN1 = 0x01,
    AD7124_VBias_AIN2 = 0x04,
    AD7124_VBias_AIN3 = 0x05,
    AD7124_VBias_AIN4 = 0x0A,
    AD7124_VBias_AIN5 = 0x0B,
    AD7124_VBias_AIN6 = 0x0E,
    AD7124_VBias_AIN7 = 0x0F,
}AD7124_VBiasPins;

typedef enum
{
    AD7124_Ref_ExtRef1 = 0x00,
    AD7124_Ref_ExtRef2 = 0x01,
    AD7124_Ref_Internal = 0x02,
    AD7124_Ref_Avdd = 0x03
}AD7124_RefSources;

typedef enum
{
    AD7124_Filter_SINC4 = 0x00, // SINC4 Filter - Default after reset. This filter gives excellent noise performance over the complete range of output data rates. It also gives the best 50 Hz/60 Hz rejection, but it has a long settling time.
    AD7124_Filter_SINC3 = 0x02, // SINC3 Filter - This filter has good noise performance, moderate settling time, and moderate 50 Hz and 60 Hz (±1 Hz) rejection.
    AD7124_Filter_FAST4 = 0x04, // Fast settling + Sinc4
    AD7124_Filter_FAST3 = 0x05, // Fast settling + Sinc3
    AD7124_Filter_POST = 0x07   // Post filter enable - The post filters provide rejection of 50 Hz and 60 Hz simultaneously and allow the user to trade off settling time and rejection. These filters can operate up to 27.27 SPS or can reject up to 90 dB of 50 Hz ± 1 Hz and 60 Hz ± 1 Hz interference
}AD7124_Filters;

typedef enum
{
    AD7124_PostFilter_NoPost = 0, // No Post Filter (Default value)
    AD7124_PostFilter_dB47 = 2,   // Rejection at 50 Hz and 60 Hz ± 1 Hz: 47 dB, Output Data Rate (SPS): 27.27 Hz
    AD7124_PostFilter_dB62 = 3,   // Rejection at 50 Hz and 60 Hz ± 1 Hz: 62 dB, Output Data Rate (SPS): 25 Hz
    AD7124_PostFilter_dB86 = 5,   // Rejection at 50 Hz and 60 Hz ± 1 Hz: 86 dB, Output Data Rate (SPS): 20 Hz
    AD7124_PostFilter_dB92 = 6    // Rejection at 50 Hz and 60 Hz ± 1 Hz: 92 dB, Output Data Rate (SPS): 16.7 Hz
}AD7124_PostFilters;

typedef enum
{
    AD7124_Burnout_Off = 0, // burnout current source off (default).
    AD7124_Burnout_500nA,   // burnout current source on, 0.5 μA.
    AD7124_Burnout_2uA,     // burnout current source on, 2 μA.
    AD7124_Burnout_4uA      // burnout current source on, 4 μA.
}AD7124_BurnoutCurrents;

// Excitation currents (page 84 of datasheet)
typedef enum
{
    AD7124_ExCurrent_Off = 0x00,
    AD7124_ExCurrent_50uA,
    AD7124_ExCurrent_100uA,
    AD7124_ExCurrent_250uA,
    AD7124_ExCurrent_500uA,
    AD7124_ExCurrent_750uA,
    AD7124_ExCurrent_1000uA,
    AD7124_ExCurrent_0_1uA
}AD7124_ExCurrent;

//excitation source channels
typedef enum
{
    AD7124_ExCurrentSource_0 = 0x00,
    AD7124_ExCurrentSource_1 = 0x01
}AD7124_ExCurrentSource;

//excitation output channels (page 84 of datasheet)
typedef enum
{
    AD7124_ExCurrentOutputChannel_AIN0 = 0x0,
    AD7124_ExCurrentOutputChannel_AIN1 = 0x1,
    AD7124_ExCurrentOutputChannel_AIN2 = 0x4,
    AD7124_ExCurrentOutputChannel_AIN3 = 0x5,
    AD7124_ExCurrentOutputChannel_AIN4 = 0xA,
    AD7124_ExCurrentOutputChannel_AIN5 = 0xB,
    AD7124_ExCurrentOutputChannel_AIN6 = 0xE,
    AD7124_ExCurrentOutputChannel_AIN7 = 0xF,
}AD7124_ExCurrentOutputChannel;

// Device register info
typedef struct
{
    int32_t addr;
    int32_t value;
    int32_t size;
    int32_t rw;
}Ad7124_Register;

// AD7124 registers ID list
typedef enum
{
    Reg_Status = 0x00,
    Reg_Control,
    Reg_Data,
    Reg_IOCon1,
    Reg_IOCon2,
    Reg_ID,
    Reg_Error,
    Reg_Error_En,
    Reg_Mclk_Count,
    Reg_Channel_0,
    Reg_Channel_1,
    Reg_Channel_2,
    Reg_Channel_3,
    Reg_Channel_4,
    Reg_Channel_5,
    Reg_Channel_6,
    Reg_Channel_7,
    Reg_Channel_8,
    Reg_Channel_9,
    Reg_Channel_10,
    Reg_Channel_11,
    Reg_Channel_12,
    Reg_Channel_13,
    Reg_Channel_14,
    Reg_Channel_15,
    Reg_Config_0,  //25
    Reg_Config_1,
    Reg_Config_2,
    Reg_Config_3,
    Reg_Config_4,
    Reg_Config_5,
    Reg_Config_6,
    Reg_Config_7,
    Reg_Filter_0,
    Reg_Filter_1,
    Reg_Filter_2,
    Reg_Filter_3,
    Reg_Filter_4,
    Reg_Filter_5,
    Reg_Filter_6,
    Reg_Filter_7,
    Reg_Offset_0, //
    Reg_Offset_1,
    Reg_Offset_2,
    Reg_Offset_3,
    Reg_Offset_4,
    Reg_Offset_5,
    Reg_Offset_6,
    Reg_Offset_7,
    Reg_Gain_0,
    Reg_Gain_1,
    Reg_Gain_2,
    Reg_Gain_3,
    Reg_Gain_4,
    Reg_Gain_5,
    Reg_Gain_6,
    Reg_Gain_7,
    Reg_REG_NO
}AD7124_regIDs;

typedef struct
{
    //Config
    AD7124_RefSources ref;
    AD7124_GainSel gain;
    bool bipolar;
    AD7124_BurnoutCurrents burnout;

    //Filter
    AD7124_Filters filter;
    uint16_t fs;
    AD7124_PostFilters postfilter;
    bool rej60;
    bool single;

    //Cal coefficients
    uint32_t offsetCoeff;
    uint32_t gainCoeff;

    double refV; //Can be set to accommodate a different external ref voltage
}Ad7124_SetupVals;

typedef struct
{
    double value;
    uint8_t ch;
}Ad7124_Readings;

//-------------------------


int 	Ad7124Setup_setConfig(uint8_t num, AD7124_RefSources ref, AD7124_GainSel gain,
                              bool bipolar, AD7124_BurnoutCurrents burnout,
                              double exRefV);

int 	Ad7124Setup_setFilter(uint8_t num,AD7124_Filters filter, uint16_t fs,
                              AD7124_PostFilters postfilter, bool rej60,
                              bool single);

int 	Ad7124_setChannel(uint8_t ch, uint8_t setup, AD7124_InputSel aiPos,
                          AD7124_InputSel aiNeg, bool enable);

int 	Ad7124_setAdcControl(AD7124_OperatingModes mode,
                             AD7124_PowerModes power_mode, bool ref_en,
                             AD7124_ClkSources clk_sel);

int     Ad7124_setPWRSW(bool enabled);
double  Ad7124_readFB(uint8_t ch, double vEx, double scaleFactor);
double  Ad7124_readVolts(uint8_t ch);
int     Ad7124_readVolts3(Ad7124_Readings *buf, uint8_t chCount);
double  Ad7124_toVolts(double value, uint8_t ch);
int     Ad7124_channelSetup(uint8_t ch);
int     Ad7124_readRaw(uint8_t ch);
int     Ad7124_readRaw2(Ad7124_Readings *buf, uint8_t chCount);
int     Ad7124_setVBias(AD7124_VBiasPins vBiasPin, bool enabled);
bool    Ad7124_enabled(uint8_t ch);
int     Ad7124_status();
int     Ad7124_currentChannel();
int32_t Ad7124_readRegister(AD7124_regIDs id);
int     Ad7124_setMode(AD7124_OperatingModes mode);
int     Ad7124_enableChannel(uint8_t ch, bool enable);
int32_t Ad7124_getData();
bool 	Ad7124Setup_bipolar(uint8_t ch);
int 	Ad7124_writeRegister(AD7124_regIDs id);
int 	Ad7124_waitForSpiReady(uint32_t timeout);
int 	Ad7124_noCheckWriteRegister(Ad7124_Register reg);
int 	Ad7124_noCheckReadRegister(Ad7124_Register *reg);
uint8_t Ad7124_computeCRC8(uint8_t *buffer, uint8_t size);
void 	Ad7124_spiWriteAndRead(uint8_t *data, uint8_t numBytes);
int 	Ad7124_waitForConvReady(uint32_t timeout);

int 	Ad7124Setup_setOffsetCal(uint8_t num, uint32_t value);
int 	Ad7124Setup_setGainCal(uint8_t num, uint32_t value);
double 	Ad7124Setup_refV(uint8_t num);
uint8_t Ad7124Setup_gain(uint8_t num);
int 	Ad7124_waitForPowerOn(uint32_t timeout);

bool    Ad7124_readVoltsBipolar(uint8_t ch, double* voltage_out);
void    sensor_init(void);

AD7124_OperatingModes Ad7124_mode();
AD7124_OperatingModes Ad7124_mode();

#endif
