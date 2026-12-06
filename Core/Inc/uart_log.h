#ifndef UART_LOG_H
#define UART_LOG_H

#include "global.h"
#include <stdarg.h>
#include <stdio.h>

/* In log qua USART2 (ST-Link Virtual COM Port, 115200 8N1).
 * Blocking: ~87 us / ky tu -> chi in khi co su kien (doi che do, loi), khong in lien tuc. */
void Log_Printf(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

#endif /* UART_LOG_H */
