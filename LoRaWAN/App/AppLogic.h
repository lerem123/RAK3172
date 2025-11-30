/*
 * AppLogic.h
 *
 *  Created on: Nov 5, 2025
 *      Author: jhona
 */

#ifndef APP_APPLOGIC_H_
#define APP_APPLOGIC_H_

#include "LmHandler.h"
#include "stdint.h"
#include "stm32wlxx_hal.h"     // <--- AÑADIDO: define FLASH_TYPEPROGRAM_DOUBLEWORD y estructuras HAL
#include "stm32wlxx_hal_flash.h"

/* ==== Estructura del contexto a guardar ==== */
typedef struct
{
    uint32_t ReportPeriod;
    uint32_t Magic;  // para validar datos
} AppNvmContext_t;

extern AppNvmContext_t AppNvmCtx;


/* ==== Funciones públicas ==== */
void AppLogic_LinkTimer(void);
void AppLogic_Uplink(void *argument);
void AppLogic_Downlink(LmHandlerAppData_t *appData);
void AppLogic_SetReportPeriod(uint32_t ms);
void AppLogic_SaveNvmContext(uint32_t ms);
void AppLogic_RestoreNvmContext(void);
void AppLogic_RestartTimer(void);

HAL_StatusTypeDef Flash_Write32(uint32_t value);
uint32_t Flash_Read32(void);
#endif  /* APP_APPLOGIC_H_ */
