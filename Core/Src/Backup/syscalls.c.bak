/**
 ******************************************************************************
 * @file      syscalls.c
 * @brief     Minimal system call implementations for STM32 embedded projects.
 *            Permite usar printf() y funciones estándar sin errores de link.
 ******************************************************************************
 */

#include "stm32wlxx_hal.h"
#include <sys/stat.h>
#include <errno.h>
#include <stdio.h>

/* Si vas a usar UART para printf, declara extern tu handler */
extern UART_HandleTypeDef huart2;   // ajusta si usas otro puerto UART

int _write(int file, char *ptr, int len) {
  /* Enviar datos por UART o ITM (SWO) */
  HAL_UART_Transmit(&huart2, (uint8_t*)ptr, len, HAL_MAX_DELAY);
  return len;
}

int _read(int file, char *ptr, int len) {
  /* No implementado, devuelve error */
  errno = ENOSYS;
  return -1;
}

int _close(int file) {
  return -1;
}

int _fstat(int file, struct stat *st) {
  st->st_mode = S_IFCHR;
  return 0;
}

int _isatty(int file) {
  return 1;
}

int _lseek(int file, int ptr, int dir) {
  return 0;
}

void _exit(int status) {
  (void)status;
  for (;;);
}

int _kill(int pid, int sig) {
  errno = EINVAL;
  return -1;
}

int _getpid(void) {
  return 1;
}
