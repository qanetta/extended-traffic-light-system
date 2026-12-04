#include "fsm_manual.h"

/* Bat dau doi lane: tuyen dang xanh chuyen vang trong MANUAL_AMBER_MS */
static void enter_switching(SystemState next, TrafficColor lane1, TrafficColor lane2){
	FsmState_Set(next);
	Traffic_SetBoth(lane1, lane2);
	Timer_Set(TIMER_STATE, MANUAL_AMBER_MS);
}
