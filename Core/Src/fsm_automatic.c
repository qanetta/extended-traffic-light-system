#include "fsm_automatic.h"

static AutoView auto_view = VIEW_CLIMATE;

AutoView FsmAuto_GetView(void){
	return auto_view;
}

/* Vao 1 pha: dat den 2 tuyen va thoi gian cua pha */
static void enter_phase(SystemState next, TrafficColor lane1, TrafficColor lane2, uint8_t seconds){
	FsmState_Set(next);
	Traffic_SetBoth(lane1, lane2);
	Timer_Set(TIMER_STATE, (uint32_t)seconds * 1000u);
}