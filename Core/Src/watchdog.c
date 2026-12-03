#include "watchdog.h"

extern IWDG_HandleTypeDef hiwdg;

uint8_t Watchdog_WasReset(void){
	if (__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST) != RESET){
		__HAL_RCC_CLEAR_RESET_FLAGS();
		return 1;
	}
	return 0;
}

void Watchdog_Init(void){
	(void)Watchdog_WasReset();   /* doc va xoa co reset (bao hieu bang LED se them sau) */
}

void Watchdog_Refresh(void){
	HAL_IWDG_Refresh(&hiwdg);
}