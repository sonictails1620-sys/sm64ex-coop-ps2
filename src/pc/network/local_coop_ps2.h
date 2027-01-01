#ifndef LOCAL_COOP_PS2_H
#define LOCAL_COOP_PS2_H
#include <stdbool.h>

enum Ps2CoopMode {
    PS2_COOP_SINGLE_SCREEN = 0, // 2 mandos, 1 pantalla (camara compartida)
    PS2_COOP_SPLIT_SCREEN  = 1, // 2 mandos, pantalla dividida
    PS2_COOP_ETHERNET_HOST = 2, // Red Ethernet (Host PS2)
    PS2_COOP_ETHERNET_JOIN = 3  // Red Ethernet (Unirse a PS2 o PC)
};

extern enum Ps2CoopMode gPs2CoopMode;
extern bool gPs2LocalP2Active;

void ps2_coop_init_local_p2(void);
void ps2_coop_update_local_p2(void);
void ps2_coop_set_mode(enum Ps2CoopMode mode, const char *ip_addr);
#endif
