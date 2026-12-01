#include "fsm_mode.h"

static SystemMode last_mode = MODE_BOOT;

static uint8_t is_entry_state(SystemState s){
	return s == AUTO_INIT || s == MAN_INIT || s == TUNE_INIT;
}
