#include <stdio.h>
#include <ultra64.h>

#include <tamtypes.h>
#include <kernel.h>
#include <ps2_joystick_driver.h>
#include <libpad.h>
#include <libmtap.h>

#include "controller_api.h"

#define DEADZONE    24
#define DEADZONE_SQ (DEADZONE * DEADZONE)

static u8 padbuf[2][256] __attribute__((aligned(64)));
static int init_done = 0;

static int joy_port[2] = {-1, -1};
static int joy_slot[2] = {-1, -1};
static int joy_id[2] = {-1, -1};
static struct padButtonStatus joy_buttons[2] __attribute__((aligned(64)));

static struct {
    u32 n64_btn;
    u32 sce_btn;
} joy_binds[] = {
    { A_BUTTON,     PAD_CROSS  },
    { B_BUTTON,     PAD_SQUARE },
    { L_TRIG,       PAD_L2     },
    { R_TRIG,       PAD_R2     },
    { Z_TRIG,       PAD_L1     },
    { Z_TRIG,       PAD_R1,    },
    { START_BUTTON, PAD_START  },
    { L_CBUTTONS,   PAD_LEFT   },
    { R_CBUTTONS,   PAD_RIGHT  },
    { U_CBUTTONS,   PAD_UP     },
    { D_CBUTTONS,   PAD_DOWN   },
};

static int num_joy_binds = sizeof(joy_binds) / sizeof(joy_binds[0]);

static inline int wait_pad(int idx, int tries) {
    int state = padGetState(joy_port[idx], joy_slot[idx]);
    if (state == PAD_STATE_DISCONN) {
        joy_id[idx] = -1;
        return -1;
    }

    while ((state != PAD_STATE_STABLE) && (state != PAD_STATE_FINDCTP1)) {
        state = padGetState(joy_port[idx], joy_slot[idx]);
        if (--tries == 0) break;
    }

    return 0;
}

static int detect_pad(int idx) {
    int id = padInfoMode(joy_port[idx], joy_slot[idx], PAD_MODECURID, 0);
    if (id <= 0) return -1;

    const int ext = padInfoMode(joy_port[idx], joy_slot[idx], PAD_MODECUREXID, 0);
    if (ext) id = ext;

    printf("controller_ps2: detected pad type %d\n", id);

    if (id == PAD_TYPE_DIGITAL || id == PAD_TYPE_DUALSHOCK)
        padSetMainMode(joy_port[idx], joy_slot[idx], PAD_MMODE_DUALSHOCK, PAD_MMODE_LOCK);

    return id;
}

static void controller_ps2_init(void) {
    int ret = -1;
    
    // MEMORY CARD already initied SIO2MAN
    ret = init_joystick_driver(false);

    if (ret != 0) {
        printf("controller_ps2: failed to init joystick driver: %d\n", ret);
        return;
    }

    const int numports = padGetPortMax();
    // Find the first device connected
    int found = 0;
    for (int port = 0; port < numports && found < 2; ++port) {
        if (mtapPortOpen(port)) {
            const int maxslots = padGetSlotMax(port);
            for (int slot = 0; slot < maxslots && found < 2; ++slot) {
                if (padPortOpen(port, slot, padbuf[found]) >= 0) {
                    joy_port[found] = port;
                    joy_slot[found] = slot;
                    printf("controller_ps2: pad %d using (%d, %d)\n", found + 1, port, slot);
                    found++;
                }
            }
        }
    }

    if (joy_slot[0] < 0 || joy_port[0] < 0) {
        printf("controller_ps2: could not open a single port\n");
        return;
    }

    init_done = 1;
}

static void controller_ps2_read_idx(int idx, OSContPad *pad) {
    if (joy_port[idx] < 0) return;
    if (!init_done) return;

    if (wait_pad(idx, 10) < 0)
        return; // nothing received

    if (joy_id[idx] < 0) {
        // pad not detected yet, do it
        joy_id[idx] = detect_pad(idx);
        if (joy_id[idx] < 0) return; // still nothing
        if (wait_pad(idx, 10) < 0) return;
    }

    if (padRead(joy_port[idx], joy_slot[idx], &joy_buttons[idx])) {
        const u32 btns = 0xffff ^ joy_buttons[idx].btns;

        for (int i = 0; i < num_joy_binds; ++i)
            if (btns & joy_binds[i].sce_btn)
                pad->button |= joy_binds[i].n64_btn;

        const int lstick_x = (int)joy_buttons[idx].ljoy_h - 128;
        const int lstick_y = (int)joy_buttons[idx].ljoy_v - 128;
        const int rstick_x = (int)joy_buttons[idx].rjoy_h - 128;
        const int rstick_y = (int)joy_buttons[idx].rjoy_v - 128;

        if (rstick_x < -64)     pad->button |= L_CBUTTONS;
        else if (rstick_x > 63) pad->button |= R_CBUTTONS;
        if (rstick_y < -64)     pad->button |= U_CBUTTONS;
        else if (rstick_y > 63) pad->button |= D_CBUTTONS;

        const uint32_t lstick_mag = (u32)(lstick_x * lstick_x) + (u32)(lstick_y * lstick_y);
        if (lstick_mag > (u32)DEADZONE_SQ) {
            pad->stick_x = roundf(((float) lstick_x) / 128.f * 80.f);
            pad->stick_y = roundf(((float)-lstick_y) / 128.f * 80.f);
        }
    }
}


static void controller_ps2_read(OSContPad *pad) {
    controller_ps2_read_idx(0, pad);
}

void controller_ps2_read_p2(OSContPad *pad) {
    controller_ps2_read_idx(1, pad);
}

struct ControllerAPI controller_ps2 = {
    controller_ps2_init,
    controller_ps2_read
};
