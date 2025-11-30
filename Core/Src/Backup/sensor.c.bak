#include "sensor.h"

extern SPI_HandleTypeDef hspi1;

/* Error codes */
#define AD7124_INVALID_VAL -1 /* Invalid argument */
#define AD7124_COMM_ERR -2    /* Communication error on receive */
#define AD7124_TIMEOUT -3     /* A timeout has occured */


Ad7124_Register regs[Reg_REG_NO] = {
       {0x00, 0x00, 1, 2},     /* Status */
       {0x01, 0x0000, 2, 1},   /* ADC_Control */
       {0x02, 0x0000, 3, 2},   /* Data */
       {0x03, 0x0000, 3, 1},   /* IOCon1 */
       {0x04, 0x0000, 2, 1},   /* IOCon2 */
       {0x05, 0x02, 1, 2},     /* ID */
       {0x06, 0x0000, 3, 2},   /* Error */
       {0x07, 0x0044, 3, 1},   /* Error_En */
       {0x08, 0x00, 1, 2},     /* Mclk_Count */
       {0x09, 0x8001, 2, 1},   /* Channel_0 */
       {0x0A, 0x0001, 2, 1},   /* Channel_1 */
       {0x0B, 0x0001, 2, 1},   /* Channel_2 */
       {0x0C, 0x0001, 2, 1},   /* Channel_3 */
       {0x0D, 0x0001, 2, 1},   /* Channel_4 */
       {0x0E, 0x0001, 2, 1},   /* Channel_5 */
       {0x0F, 0x0001, 2, 1},   /* Channel_6 */
       {0x10, 0x0001, 2, 1},   /* Channel_7 */
       {0x11, 0x0001, 2, 1},   /* Channel_8 */
       {0x12, 0x0001, 2, 1},   /* Channel_9 */
       {0x13, 0x0001, 2, 1},   /* Channel_10 */
       {0x14, 0x0001, 2, 1},   /* Channel_11 */
       {0x15, 0x0001, 2, 1},   /* Channel_12 */
       {0x16, 0x0001, 2, 1},   /* Channel_13 */
       {0x17, 0x0001, 2, 1},   /* Channel_14 */
       {0x18, 0x0001, 2, 1},   /* Channel_15 */
       {0x19, 0x0860, 2, 1},   /* Config_0 */
       {0x1A, 0x0860, 2, 1},   /* Config_1 */
       {0x1B, 0x0860, 2, 1},   /* Config_2 */
       {0x1C, 0x0860, 2, 1},   /* Config_3 */
       {0x1D, 0x0860, 2, 1},   /* Config_4 */
       {0x1E, 0x0860, 2, 1},   /* Config_5 */
       {0x1F, 0x0860, 2, 1},   /* Config_6 */
       {0x20, 0x0860, 2, 1},   /* Config_7 */
       {0x21, 0x060180, 3, 1}, /* Filter_0 */
       {0x22, 0x060180, 3, 1}, /* Filter_1 */
       {0x23, 0x060180, 3, 1}, /* Filter_2 */
       {0x24, 0x060180, 3, 1}, /* Filter_3 */
       {0x25, 0x060180, 3, 1}, /* Filter_4 */
       {0x26, 0x060180, 3, 1}, /* Filter_5 */
       {0x27, 0x060180, 3, 1}, /* Filter_6 */
       {0x28, 0x060180, 3, 1}, /* Filter_7 */
       {0x29, 0x800000, 3, 1}, /* Offset_0 */
       {0x2A, 0x800000, 3, 1}, /* Offset_1 */
       {0x2B, 0x800000, 3, 1}, /* Offset_2 */
       {0x2C, 0x800000, 3, 1}, /* Offset_3 */
       {0x2D, 0x800000, 3, 1}, /* Offset_4 */
       {0x2E, 0x800000, 3, 1}, /* Offset_5 */
       {0x2F, 0x800000, 3, 1}, /* Offset_6 */
       {0x30, 0x800000, 3, 1}, /* Offset_7 */
       {0x31, 0x500000, 3, 1}, /* Gain_0 */
       {0x32, 0x500000, 3, 1}, /* Gain_1 */
       {0x33, 0x500000, 3, 1}, /* Gain_2 */
       {0x34, 0x500000, 3, 1}, /* Gain_3 */
       {0x35, 0x500000, 3, 1}, /* Gain_4 */
       {0x36, 0x500000, 3, 1}, /* Gain_5 */
       {0x37, 0x500000, 3, 1}, /* Gain_6 */
       {0x38, 0x500000, 3, 1}, /* Gain_7 */
   };


typedef struct
{
    Ad7124_Register regs[Reg_REG_NO];

} Ad7124;

Ad7124_SetupVals 	setupValues[8];
uint8_t 			setupNum;
Ad7124  			xAd7124;
Ad7124* 			_driver = &xAd7124;
uint32_t 			timeout = AD7124_DEFAULT_TIMEOUT_MS;
bool 				crcEnabled = false;
bool 				isReady = true;

void sensor_init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};

	__HAL_RCC_GPIOA_CLK_ENABLE();

	GPIO_InitStruct.Pin   = SPI_NSS_PIN;
	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	HAL_GPIO_Init(SPI_NSS_PRT, &GPIO_InitStruct);

	GPIO_InitStruct.Pin   = EN_PIN;
	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(EN_PRT, &GPIO_InitStruct);

	GPIO_InitStruct.Pin   = LED_PIN	;
	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(LED_PRT, &GPIO_InitStruct);
}

// Sets configuration reg values
int Ad7124Setup_setConfig(uint8_t num, AD7124_RefSources ref, AD7124_GainSel gain,
                           bool bipolar, AD7124_BurnoutCurrents burnout,
                           double exRefV)
{

  // Store these away for easy access later (this is a bit redundant, should
  // probably just get values from reg struct when needed)
  setupValues[num].ref = ref;
  setupValues[num].gain = gain;
  setupValues[num].bipolar = bipolar;

  setupValues[num].refV = exRefV;

  setupNum = num;
  uint8_t reg = setupNum + Reg_Config_0;

  regs[reg].value = AD7124_CFG_REG_REF_SEL(ref) |
                               AD7124_CFG_REG_PGA(gain) |
                               (bipolar ? AD7124_CFG_REG_BIPOLAR : 0) |
                               AD7124_CFG_REG_BURNOUT(burnout) |
                               AD7124_CFG_REG_REF_BUFP | AD7124_CFG_REG_REF_BUFM |
                               AD7124_CFG_REG_AIN_BUFP | AD7124_CFG_REG_AINN_BUFM;

  return Ad7124_writeRegister((AD7124_regIDs)reg);

}

int Ad7124_setAdcControl(AD7124_OperatingModes mode,
                          AD7124_PowerModes power_mode, bool ref_en,
                          AD7124_ClkSources clk_sel)
{

  regs[Reg_Control].value = AD7124_ADC_CTRL_REG_MODE(mode) |
                             AD7124_ADC_CTRL_REG_POWER_MODE(power_mode) |
                             AD7124_ADC_CTRL_REG_CLK_SEL(clk_sel) |
                             (ref_en ? AD7124_ADC_CTRL_REG_REF_EN : 0) |
                             AD7124_ADC_CTRL_REG_DATA_STATUS | //Enable data + status mode
                             AD7124_ADC_CTRL_REG_DOUT_RDY_DEL;

  return Ad7124_writeRegister(Reg_Control);
}


int Ad7124_writeRegister(AD7124_regIDs id)
{
  int ret;
  ret = Ad7124_noCheckWriteRegister(regs[id]);
  return ret;
}

// Wait for device to be ready for read or write
int Ad7124_waitForSpiReady(uint32_t timeout)
{
  int ret;
  bool ready = false;

  int startMs = millis();

  while (1)
  {
    ret = Ad7124_noCheckReadRegister(&regs[Reg_Error]); //Lets try this here instead [8-26-21]
    if (ret < 0)
    {
      return ret; // Problem, bail and forward the error
    }

    ready = (regs[Reg_Error].value & AD7124_ERR_REG_SPI_IGNORE_ERR) == 0;
    if (ready)
    {
      return ready; //Got it, we're done
    }

    if ((millis() - startMs) > timeout)
    {
      return AD7124_TIMEOUT; //Time out
    }
  }
}

int Ad7124_noCheckWriteRegister(Ad7124_Register reg)
{
  int32_t regValue = 0;
  uint8_t wrBuf[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  uint8_t crc8 = 0;

  if (reg.rw == AD7124_R)
  {
    return AD7124_INVALID_VAL;
  }

  wrBuf[0] = AD7124_COMM_REG_WEN | AD7124_COMM_REG_WR |
             AD7124_COMM_REG_RA(reg.addr);

  regValue = reg.value;
  for (int i = 0; i < reg.size; i++)
  {
    wrBuf[reg.size - i] = regValue & 0xFF;
    regValue >>= 8;
  }

  if (crcEnabled != AD7124_DISABLE_CRC)
  {
    crc8 = Ad7124_computeCRC8(wrBuf, reg.size + 1);
    wrBuf[reg.size + 1] = crc8;
  }

  int size = (crcEnabled != AD7124_DISABLE_CRC) ? reg.size + 2 : reg.size + 1;
  for(int i = 0; i <size; i++)
  {
	  //printf("wrbuf[%u]:%X\r\n",i,wrBuf[i]);
  }
  Ad7124_spiWriteAndRead(wrBuf, (crcEnabled != AD7124_DISABLE_CRC) ? reg.size + 2 : reg.size + 1);
  return 0;
}

int Ad7124_noCheckReadRegister(Ad7124_Register *reg)
{
  int ret = 0;
  uint8_t buffer[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  uint8_t check8 = 0;
  uint8_t msgBuf[8] = {0, 0, 0, 0, 0, 0, 0, 0};

  if ((!reg) || (reg->rw == AD7124_W))
  {
    return AD7124_INVALID_VAL;
  }

  buffer[0] = AD7124_COMM_REG_WEN | AD7124_COMM_REG_RD |
              AD7124_COMM_REG_RA(reg->addr);

  int size = ((crcEnabled != AD7124_DISABLE_CRC) ? reg->size + 1 : reg->size) + 1;
  for(int i = 0; i <size; i++)
  {
   	  //printf("antesdeleer[%u]:0x%X\r\n",i,buffer[i]);
  }

  Ad7124_spiWriteAndRead(buffer, ((crcEnabled != AD7124_DISABLE_CRC) ? reg->size + 1 : reg->size) + 1);

  for(int i = 0; i <size; i++)
  {
     //printf("despues de leer[%u]:0x%X\r\n",i,buffer[i]);
  }
  // Check the CRC
  if (crcEnabled == AD7124_USE_CRC)
  {

    msgBuf[0] = AD7124_COMM_REG_WEN | AD7124_COMM_REG_RD | AD7124_COMM_REG_RA(reg->addr);
    check8 = Ad7124_computeCRC8(msgBuf, reg->size + 2);
  }

  if (check8 != 0)
  {
    return AD7124_COMM_ERR;
  }

  //Build the result
  reg->value = 0;
  for (int i = 1; i < reg->size + 1; i++)
  {
    reg->value <<= 8;
    reg->value += buffer[i];
  }
  return ret;
}


uint8_t Ad7124_computeCRC8(uint8_t *buffer, uint8_t size)
{
  uint8_t crc = 0;

  while (size)
  {
    for (int i = 80; i != 0; i >>= 1)
    {
      if (((crc & 0x80) != 0) != ((*buffer & i) != 0))
      { // MSB of CRC register XOR input Bit from Data
        crc <<= 1;
        crc ^= AD7124_CRC8_POLYNOMIAL_REPRESENTATION;
      }
      else
      {
        crc <<= 1;
      }
    }
    buffer++;
    size--;
  }
  return crc;
}

void Ad7124_spiWriteAndRead(uint8_t *data, uint8_t numBytes)
{
	SPI_ENABLED();
	HAL_SPI_TransmitReceive(&hspi1, data, data, numBytes, 10);
	SPI_DISABLED();
}

// Sets the filter type and output word rate for a setup
int Ad7124Setup_setFilter(uint8_t num,AD7124_Filters filter, uint16_t fs,
                           AD7124_PostFilters postfilter, bool rej60,
                           bool single)
{

  setupValues[num].filter = filter;
  setupValues[num].fs = fs;
  setupValues[num].postfilter = postfilter;
  setupValues[num].rej60 = rej60;
  setupValues[num].single = single;

  setupNum = num;
  uint8_t reg = setupNum + Reg_Filter_0;

  regs[reg].value = AD7124_FILT_REG_FILTER((uint32_t)filter) |
                              AD7124_FILT_REG_POST_FILTER((uint32_t)postfilter) |
                              AD7124_FILT_REG_FS(fs) |
                              (rej60 ? AD7124_FILT_REG_REJ60 : 0) |
                              (single ? AD7124_FILT_REG_SINGLE_CYCLE : 0);

  return Ad7124_writeRegister((AD7124_regIDs)reg);
}

int Ad7124_setChannel(uint8_t ch, uint8_t setup, AD7124_InputSel aiPos,
                       AD7124_InputSel aiNeg, bool enable)
{

  if ((ch < 16) && (setup < 8))
  {

    ch += Reg_Channel_0;

    regs[ch].value = AD7124_CH_MAP_REG_SETUP(setup) |
                     AD7124_CH_MAP_REG_AINP(aiPos) |
                     AD7124_CH_MAP_REG_AINM(aiNeg) |
                     (enable ? AD7124_CH_MAP_REG_CH_ENABLE : 0);

    return Ad7124_writeRegister((AD7124_regIDs)ch);
  }
  return -1;
}

int Ad7124_setPWRSW(bool enabled)
{
  regs[Reg_IOCon1].value &= ~AD7124_IO_CTRL1_REG_PDSW;
  if (enabled == true)
  {
    regs[Reg_IOCon1].value |= AD7124_IO_CTRL1_REG_PDSW;
  }
  return Ad7124_writeRegister(Reg_IOCon1);
}


double Ad7124_readFB(uint8_t ch, double vEx, double scaleFactor)
{
  return ((Ad7124_readVolts(ch) * 1000.0) / vEx) * scaleFactor;
}

double Ad7124_readVolts(uint8_t ch)
{
  return Ad7124_toVolts(Ad7124_readRaw(ch),ch);
}

int Ad7124_readVolts3(Ad7124_Readings *buf, uint8_t chCount)
{
  int ret;

  ret = Ad7124_readRaw2(buf, chCount);
  if (ret < 0)
  {
    return ret;
  }

  for (int i = 0; i < chCount; i++)
  {
    buf[i].value = Ad7124_toVolts(buf[i].value, buf[i].ch);
  }

  return 0;
}

double Ad7124_toVolts(double value, uint8_t ch)
{
  double voltage = (double)value;
  uint8_t idx = Ad7124_channelSetup(ch);
  uint8_t chReg = ch + Reg_Channel_0;

  uint8_t ainP = (regs[chReg].value >> 5) & 0x1F;
  uint8_t ainN =  regs[chReg].value & 0x1F;
  if((ainP == AD7124_Input_TEMP) || (ainN == AD7124_Input_TEMP)){
    return value;
  }

  if (setupValues[idx].bipolar)
  {
  }
  else
  {
  }

  double vref = 1.8;       // Voltaje de referencia
  double gain = 64.0;     // Ganancia
  double fullScale = 0xFFFFFF;
  double midScale = fullScale / 2.0;  // 0x7FFFFF
  voltage = ((double)voltage - midScale) / midScale * (vref / gain);
  return voltage;
}


bool Ad7124_readVoltsBipolar(uint8_t ch, double* voltage_out) {
    uint32_t adcValue = Ad7124_readRaw(ch);
    if (adcValue == 0 || adcValue == 0xFFFFFF || adcValue == AD7124_TIMEOUT) {
        return false;
    }
    uint8_t gain =  (uint8_t)(((AD7124_GainSel)setupValues[ch].gain));
    double fullScale = 0xFFFFFF;
    double midScale = fullScale / 2.0;  // 0x7FFFFF
    double voltage = ((double)adcValue - midScale) / midScale * (setupValues[ch].refV / (double)(1 << gain));
    *voltage_out = voltage;
    return true;
}

bool Ad7124Setup_bipolar(uint8_t ch)
{
  return setupValues[ch].bipolar;
}

int Ad7124_channelSetup(uint8_t ch)
{
  if (ch < AD7124_MAX_CHANNELS)
  {
    uint8_t setup;

    ch += Reg_Channel_0;

    setup = (regs[ch].value >> 12) & 0x07;
    return setup;
  }
  return -1;
}

int Ad7124_readRaw(uint8_t ch)
{
  int ret;
  uint8_t cur_ch = Ad7124_currentChannel(); // <-- Remember, this only works properly when using Data + Status mode
  if (ch != cur_ch)
  {
    ret = Ad7124_enableChannel(cur_ch, false);
    if (ret < 0)
    {
      return ret;
    }

    if(Ad7124_mode() == AD7124_OpMode_SingleConv)
    {
      ret = Ad7124_enableChannel(ch, true);
      if (ret < 0)
      {
        return ret;
      }

      // write the mode register again to start the conversion.
      ret = Ad7124_setMode(AD7124_OpMode_SingleConv);
      if (ret < 0)
      {
        return ret;
      }
    }
    // If in continuous mode, just enable the channel we want to read now
    else
    {
      ret = Ad7124_enableChannel(ch, true);
      if (ret < 0){
        return ret;
      }
    }
  }
  // If no channel change, just call setMode
  else
  {
    // If we are in single conversion mode, we need to write the mode
    // register again to start the conversion.
    if(Ad7124_mode() == AD7124_OpMode_SingleConv){
      ret = Ad7124_setMode(AD7124_OpMode_SingleConv);
      if (ret < 0)
      {
        return ret;
      }
    }
  }

  ret = Ad7124_waitForConvReady(timeout);
  if (ret < 0)
  {
	  //printf("ret:%lu\r\n",ret);
    return ret;
  }

  return Ad7124_getData();
}

int Ad7124_readRaw2(Ad7124_Readings *buf, uint8_t chCount)
{
  int ret;
  uint8_t firstChannel = 0;

  for(int i = 0; i < AD7124_MAX_CHANNELS; i++){
    if(Ad7124_enabled(i)){
      firstChannel = i;
      break;
    }
  }
  if(Ad7124_mode() == AD7124_OpMode_SingleConv){
    ret = Ad7124_setMode(AD7124_OpMode_SingleConv);
    if (ret < 0)
    {
      return ret;
    }
  }

  for (int i = 0; i < chCount; i++)
  {
    do{
      ret = Ad7124_waitForConvReady(timeout);
      if (ret < 0){
        return ret;
      }

      //buf[i].ch = currentChannel();
      buf[i].value = (double)Ad7124_getData();
      buf[i].ch = Ad7124_currentChannel();

      if(buf[i].ch == firstChannel){
        break;
      }
    } while(i == 0);

    if (buf[i].value < 0){
      return AD7124_COMM_ERR;
    }
  }
  return 0;
}

bool Ad7124_enabled(uint8_t ch){
  ch += Reg_Channel_0;
  return (regs[ch].value & AD7124_CH_MAP_REG_CH_ENABLE) >> 15;
}

// Returns contents of status register
int Ad7124_status()
{
  return Ad7124_readRegister(Reg_Status);
}

int Ad7124_currentChannel()
{
  return regs[Reg_Status].value & 0x0F;
}

// Read a register, checks if ready first
int32_t Ad7124_readRegister(AD7124_regIDs id)
{
  int ret;

  if (regs[id].addr != AD7124_ERR_REG && isReady)
  {
    ret = Ad7124_waitForSpiReady(timeout);
    if (ret < 0)
    {
      return ret;
    }
  }
  ret = Ad7124_noCheckReadRegister(&regs[id]);

  return ret;
}

// Control the mode of operation for ADC
int Ad7124_setMode(AD7124_OperatingModes mode)
{

  regs[Reg_Control].value &= ~AD7124_ADC_CTRL_REG_MODE(0x0F); // clear mode
  regs[Reg_Control].value |= AD7124_ADC_CTRL_REG_MODE(mode);

  return Ad7124_writeRegister(Reg_Control);
}

// Returns current operating mode
AD7124_OperatingModes Ad7124_mode(){
	return (AD7124_OperatingModes)((regs[Reg_Control].value >> 2) & 0xF);
}

// Enable/Disable channel
int Ad7124_enableChannel(uint8_t ch, bool enable)
{
  if (ch < 16)
  {
    int ret;

    ch += Reg_Channel_0;

    ret = Ad7124_readRegister((AD7124_regIDs)ch); // Is this read necessary?
    if (ret < 0)
    {
      return ret;
    }

    if (enable)
    {
      regs[ch].value |= AD7124_CH_MAP_REG_CH_ENABLE;
    }
    else
    {
      regs[ch].value &= ~AD7124_CH_MAP_REG_CH_ENABLE;
    }

    return Ad7124_writeRegister((AD7124_regIDs)ch);
  }
  return -1;
}


int32_t Ad7124_getData()
{
  int ret;
  Ad7124_Register Reg_DataAndStatus = {0x02, 0x0000, 4, 2};
  ret = Ad7124_noCheckReadRegister(&Reg_DataAndStatus);
  if (ret < 0)
  {
    return ret;
  }
  regs[Reg_Status].value = Reg_DataAndStatus.value & 0xFF;
  regs[Reg_Data].value = (Reg_DataAndStatus.value >> 8) & 0x00FFFFFF;
  return regs[Reg_Data].value;
}

int Ad7124_waitForConvReady(uint32_t timeout)
{
  int ret;
  bool ready = false;

  int startMs = millis();

  while (1)
  {
    ret = Ad7124_noCheckReadRegister(&regs[Reg_Status]); //Try no check version here, if waiting for conversion, we should be ready for the read [8-26-21]
    if (ret < 0)
    {
      return ret; // Problem, bail and forward the error
    }
    ready = (regs[Reg_Status].value & AD7124_STATUS_REG_RDY) == 0;
    if (ready)
    {
      return ready;
    }

    if ((millis() - startMs) > timeout)
    {
      return AD7124_TIMEOUT; //Time out
    }
  }
}

int Ad7124_setVBias(AD7124_VBiasPins vBiasPin, bool enabled)
{

  regs[Reg_IOCon2].value &= ~(1 << (uint8_t)vBiasPin);

  if (enabled == true)
  {
    regs[Reg_IOCon2].value |= (1 << (uint8_t)vBiasPin);
  }

  return Ad7124_writeRegister(Reg_IOCon2);
}



// Set offset calibration for a setup
int Ad7124Setup_setOffsetCal(uint8_t num, uint32_t value)
{
  setupValues[num].offsetCoeff = value;
  uint8_t reg = setupNum + Reg_Offset_0;
  _driver->regs[reg].value = value;
  return Ad7124_writeRegister((AD7124_regIDs)reg);
}

int Ad7124Setup_setGainCal(uint8_t num, uint32_t value)
{
  setupValues[num].gainCoeff = value;
  uint8_t reg = setupNum + Reg_Gain_0;
  _driver->regs[reg].value = value;
  return Ad7124_writeRegister((AD7124_regIDs)reg);
}

// Return the reference voltage
double Ad7124Setup_refV(uint8_t num)
{
  return setupValues[num].refV;
}

// Return the current gain setting
uint8_t Ad7124Setup_gain(uint8_t num)
{
  return 1 << (uint8_t)setupValues[num].gain;
}

// Waits until power-on reset finishes
int Ad7124_waitForPowerOn(uint32_t timeout)
{
  int ret;
  bool powered_on = false;

  while (1)
  {
    ret = Ad7124_readRegister(Reg_Status);
    if (ret < 0)
    {
      return ret; // Problem, bail and forward the error
    }
    //Check the POR_FLAG bit in the Status Register
    powered_on = (regs[Reg_Status].value & AD7124_STATUS_REG_POR_FLAG) == 0;
    if (powered_on)
    {
      return powered_on;
    }
    if (timeout)
    {
      HAL_Delay(1);//delay(1); // <-- Should we do something better here? Only called on startup so probably okay.
      timeout--;
    }
    else
    {
      return AD7124_TIMEOUT;
    }
  }
}
