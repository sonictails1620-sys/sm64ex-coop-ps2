#include "game/game_init.h"
#include "engine/math_util.h"
#include <string.h>
#include "local_coop_ps2.h"
#include "network.h"
#include "network_player.h"
#include "game/level_update.h"
#include "game/mario.h"
#include "pc/controller/controller_ps2.h"

enum Ps2CoopMode gPs2CoopMode = PS2_COOP_SINGLE_SCREEN;
bool gPs2LocalP2Active = false;
static OSContPad sPadP2;

void ps2_coop_init_local_p2(void) {
    if (gPs2LocalP2Active) return;
    gPs2LocalP2Active = true;
    memset(&gNetworkPlayers[1], 0, sizeof(struct NetworkPlayer));
    gNetworkPlayers[1].connected = true;
    gNetworkPlayers[1].type = NPT_LOCAL;
    gNetworkPlayers[1].localIndex = 1;
    gNetworkPlayers[1].globalIndex = 1;
    gNetworkPlayers[1].modelIndex = 1; // Luigi
    snprintf(gNetworkPlayers[1].name, MAX_PLAYER_STRING, "Jugador 2");
    gMarioStates[1].marioObj = gMarioStates[0].marioObj;
}

void ps2_coop_update_local_p2(void) {
    if (!gPs2LocalP2Active) return;
    memset(&sPadP2, 0, sizeof(OSContPad));
    controller_ps2_read_p2(&sPadP2);

    // Mapear entradas del Mando 2 al estado de Mario del Jugador 2
    gControllers[1].rawStickX = sPadP2.stick_x;
    gControllers[1].rawStickY = sPadP2.stick_y;
    gControllers[1].buttonDown = sPadP2.button;
    gControllers[1].buttonPressed = sPadP2.button & ~gControllers[1].buttonDown;

    // En modo 1 pantalla (camara compartida): L_TRIG + R_TRIG + START teletransporta a P2 junto a P1
    if (gPs2CoopMode == PS2_COOP_SINGLE_SCREEN) {
        if ((sPadP2.button & (L_TRIG | R_TRIG | START_BUTTON)) == (L_TRIG | R_TRIG | START_BUTTON)) {
            vec3f_copy(gMarioStates[1].pos, gMarioStates[0].pos);
            gMarioStates[1].pos[1] += 50.0f;
            gMarioStates[1].faceAngle[1] = gMarioStates[0].faceAngle[1];
        }
    }
}

void ps2_coop_set_mode(enum Ps2CoopMode mode, const char *ip_addr) {
    gPs2CoopMode = mode;
    if (mode == PS2_COOP_SINGLE_SCREEN || mode == PS2_COOP_SPLIT_SCREEN) {
        network_init(NT_SERVER);
        ps2_coop_init_local_p2();
    } else if (mode == PS2_COOP_ETHERNET_HOST) {
        gPs2LocalP2Active = false;
        network_init(NT_SERVER);
    } else if (mode == PS2_COOP_ETHERNET_JOIN) {
        gPs2LocalP2Active = false;
        if (ip_addr != NULL) {
            snprintf(configJoinIp, 256, "%s", ip_addr);
        }
        network_init(NT_CLIENT);
    }
}
