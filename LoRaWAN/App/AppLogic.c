/*
 * AppLogic.c
 *
 *  Created on: Nov 5, 2025
 *      Author: jhona
 */
#include "AppLogic.h"
#include "LmHandler.h"
#include "sys_app.h"
#include "timer_if.h"
#include "utilities_def.h"
#include "lora_app.h"
#include "stm32wlxx_hal.h"          // este incluye flash, dma, adc, etc.
#include "stm32wlxx_hal_flash_ex.h" // necesario para HAL_FLASHEx_Erase()

#include <string.h>

#define FLASH_USER_START_ADDR   0x0803F800  // Última página (2 KB antes del final)

/* ==== Variables estáticas ==== */
static UTIL_TIMER_Object_t ReportTimer;
static uint8_t data_uplink[64]; // Tamaño del Mensaje a enviar

AppNvmContext_t AppNvmCtx = { .ReportPeriod = APP_TX_DUTYCYCLE, .Magic = 0 };

// === FUNCIÓN DE UPLINK ===
void AppLogic_Uplink(void *argument)
{

	LmHandlerParams_t *LmHandlerParams = (LmHandlerParams_t *)argument;
    uint8_t batteryLevel = GetBatteryLevel();
	uint16_t batteryLevelMv = (uint16_t) SYS_GetBatteryLevel();
    LmHandlerAppData_t appData = { 0 };
    uint8_t len = 0;

	double voltage=0;

	if (Ad7124_readVoltsBipolar(0, &voltage)) {
		char buf[30];
		//printf("Voltaje: %.2f uV\r\n", voltage * 1e6);
		uint32_t uvolt = (uint32_t)(voltage* 1e9);
		snprintf(buf, sizeof(buf), "%lu", uvolt);
		APP_LOG(TS_ON, VLEVEL_L, "Valor = %s - 0x%X\r\n", buf, uvolt);


		//char buf[30];
		//printf("Voltaje2: %.lu uV\r\n", uvolt );
		//snprintf(buf, sizeof(buf), "%lu", uvolt);
		//APP_LOG(TS_ON, VLEVEL_L, "Valor2 = %s\r\n", buf);
		//uint32_t uvolt = 1603.41 * 100;
		data_uplink[len++] = batteryLevel;
		data_uplink[len++] = (uint8_t)(batteryLevelMv>> 8);
		data_uplink[len++] = (uint8_t)batteryLevelMv;
		data_uplink[len++] = (uint8_t)((uvolt & 0x000000FF) >> 0);
		data_uplink[len++] = (uint8_t)((uvolt & 0x0000FF00) >> 8);
		data_uplink[len++] = (uint8_t)((uvolt & 0x00FF0000) >> 16);
		data_uplink[len++] = (uint8_t)((uvolt & 0xFF000000) >> 24);
		data_uplink[len++] = 0;
		data_uplink[len++] = 0;
		data_uplink[len++] = 0;


	    APP_LOG(TS_ON, VLEVEL_M, "Payload a enviar:\r\n");
	    for (uint8_t i = 0; i < len; i++)
	    {
	        APP_LOG(TS_OFF, VLEVEL_M, "0x%02X ", data_uplink[i]);
	    }
	    APP_LOG(TS_OFF, VLEVEL_M, "\r\n");

	    // Preparar estructura para enviar
	    appData.Port = LORAWAN_USER_APP_PORT;
	    appData.Buffer = data_uplink;
	    appData.BufferSize = len;
	    // Enviar mensaje
	    if (LmHandlerSend(&appData, LmHandlerParams->IsTxConfirmed, true) == LORAMAC_HANDLER_SUCCESS){
	            APP_LOG(TS_ON, VLEVEL_M, "Uplink enviado correctamente\r\n");
	    }else{
	            APP_LOG(TS_ON, VLEVEL_M, "Error al enviar uplink\r\n");
	    }
	}

	UTIL_TIMER_Stop(&ReportTimer);
	UTIL_TIMER_SetPeriod(&ReportTimer, AppNvmCtx.ReportPeriod);
	UTIL_TIMER_Start(&ReportTimer);

	APP_LOG(TS_ON, VLEVEL_M, "Próximo uplink en %u ms\r\n", AppNvmCtx.ReportPeriod);
}


// === FUNCIÓN DE DOWNLINK ===
void AppLogic_Downlink(LmHandlerAppData_t *appData)
{
    APP_LOG(TS_ON, VLEVEL_M, "Downlink recibido en puerto %d\r\n", appData->Port);

    for (uint8_t i = 0; i < appData->BufferSize; i++)
        APP_LOG(TS_OFF, VLEVEL_M, "%02X ", appData->Buffer[i]);
    APP_LOG(TS_OFF, VLEVEL_M, "\r\n");

    // Si el puerto 10 ajusta el periodo (2 bytes = segundos)
    if (appData->Port == 10 && appData->BufferSize >= 2)
    {
        uint16_t newPeriod = (appData->Buffer[0] << 8) | appData->Buffer[1];
        AppLogic_SetReportPeriod(newPeriod * 1000);
    }
}

//==========================================================================================
// === AJUSTE DE PERIODO ===
void AppLogic_SetReportPeriod(uint32_t ms)
{
		AppNvmCtx.ReportPeriod = ms;
	    AppNvmCtx.Magic = 0xA5A5A5A5;  // ← cambia magic en cada guardado

	    UTIL_TIMER_Stop(&ReportTimer);
	    UTIL_TIMER_SetPeriod(&ReportTimer, ms);
	    UTIL_TIMER_Start(&ReportTimer);
	    AppLogic_SaveNvmContext(ms);
	    APP_LOG(TS_ON, VLEVEL_M, "Periodo actualizado a: %u ms\r\n", ms);
}

// === VINCULACIÓN DEL TIMER (solo una vez) ===
void AppLogic_LinkTimer(void)
{
	AppLogic_RestoreNvmContext();

	UTIL_TIMER_Create(&ReportTimer, AppNvmCtx.ReportPeriod, UTIL_TIMER_ONESHOT, AppLogic_Uplink, NULL);
	UTIL_TIMER_Start(&ReportTimer);

	APP_LOG(TS_ON, VLEVEL_M, "AppLogic timer inicializado (%u ms)\r\n", AppNvmCtx.ReportPeriod);
}

void AppLogic_SaveNvmContext(uint32_t ms)
{
	 // Guarda en Flash (nuevo)
	    HAL_StatusTypeDef status = Flash_Write32(ms);
	    if (status == HAL_OK)
	    {
	        APP_LOG(TS_ON, VLEVEL_M, "Nuevo periodo guardado en Flash: %u ms\r\n", ms);
	    }
	    else
	    {
	        APP_LOG(TS_ON, VLEVEL_M, "Error al guardar en Flash (status=%d)\r\n", status);
	    }


}
void AppLogic_RestoreNvmContext(void)
{
	uint32_t savedMs = Flash_Read32();

	if (savedMs >= 1000 && savedMs <= 600000)
	{
	    AppNvmCtx.ReportPeriod = savedMs;
	    APP_LOG(TS_ON, VLEVEL_M, "Periodo restaurado desde Flash: %u ms\r\n", savedMs);
	}
	else
	{
	    AppNvmCtx.ReportPeriod = APP_TX_DUTYCYCLE;  // valor por defecto
	    APP_LOG(TS_ON, VLEVEL_M, "Periodo no válido en Flash. Usando valor por defecto ms\r\n");
	}
}

void AppLogic_RestartTimer(void)
{
    UTIL_TIMER_Stop(&ReportTimer);
    UTIL_TIMER_SetPeriod(&ReportTimer, AppNvmCtx.ReportPeriod);
    UTIL_TIMER_Start(&ReportTimer);
}

/* ==== Funciones internas de manejo de Flash ==== */
// --- Escribir un valor de 32 bits en flash ---
HAL_StatusTypeDef Flash_Write32(uint32_t value)
{
    HAL_StatusTypeDef status;
    FLASH_EraseInitTypeDef EraseInitStruct;
    uint32_t PageError = 0;

    // Desbloquear flash
    HAL_FLASH_Unlock();

    // Borrar la página
    EraseInitStruct.TypeErase = FLASH_TYPEERASE_PAGES;
    EraseInitStruct.Page = (FLASH_USER_START_ADDR - FLASH_BASE) / FLASH_PAGE_SIZE;
    EraseInitStruct.NbPages = 1;
    status = HAL_FLASHEx_Erase(&EraseInitStruct, &PageError);
    if (status != HAL_OK)
    {
        HAL_FLASH_Lock();
        return status;
    }

    // Escribir (double word: 8 bytes)
    uint64_t data64 = ((uint64_t)value & 0xFFFFFFFFULL);
    status = HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, FLASH_USER_START_ADDR, data64);

    // Bloquear flash
    HAL_FLASH_Lock();

    return status;
}

// --- Leer valor guardado ---
uint32_t Flash_Read32(void)
{
    uint32_t value = *(uint32_t*)FLASH_USER_START_ADDR;
    return value;
}
