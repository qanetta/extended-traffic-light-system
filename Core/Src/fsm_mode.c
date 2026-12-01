#include "fsm_mode.h"

static SystemMode last_mode = MODE_BOOT;

static uint8_t is_entry_state(SystemState s) {
	return s == AUTO_INIT || s == MAN_INIT || s == TUNE_INIT;
}

void FsmMode_Init(void) {
	/* Khoi dong: 2 tuyen DO (all-red) trong luc LCD hien ten de tai */
	FsmState_Set(INIT);
	Traffic_SetBoth(TL_RED, TL_RED);
	Timer_Set(TIMER_STATE, SPLASH_MS);
	LED_ShowValue(MODE_BOOT);
}