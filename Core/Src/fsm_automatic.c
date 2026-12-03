#include "fsm_automatic.h"

static AutoView auto_view = VIEW_CLIMATE;

AutoView FsmAuto_GetView(void){
	return auto_view;
}