#include "uart_log.h"

extern UART_HandleTypeDef huart2;

void Log_Printf(const char *fmt, ...){
	char buf[64];
	va_list args;
	va_start(args, fmt);
	int len = vsnprintf(buf, sizeof(buf), fmt, args);
	va_end(args);
	if (len <= 0) return;
	if (len >= (int)sizeof(buf)) len = sizeof(buf) - 1;   /* chuoi bi cat */
	HAL_UART_Transmit(&huart2, (uint8_t *)buf, (uint16_t)len, 20);
}
