#ifndef CONTROLLER_PS2_H
#define CONTROLLER_PS2_H
#include "controller_api.h"
extern struct ControllerAPI controller_ps2;
void controller_ps2_read_p2(OSContPad *pad);
#endif
