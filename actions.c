#include "game.h"

int inventory[NUM_BLOCKS];
int selected = STONE;
Sound breakSound, placeSound;

void BreakBlock(int hit[3]) {
    unsigned char b = Get(hit[0], hit[1], hit[2]);
    if (b == AIR) return;
    world[hit[0]][hit[1]][hit[2]] = AIR;
    PlaySound(breakSound);
    inventory[b]++;
    if (b == STONE) objectives[0].progress++;
    if (b == DIRT)  objectives[2].progress++;
}

void PlaceBlock(int prev[3], Vector3 feet) {
    if (!InBounds(prev[0], prev[1], prev[2])) return;
    if (Get(prev[0], prev[1], prev[2]) != AIR) return;
    if (inventory[selected] <= 0) return;

    float r = PLAYER_WIDTH / 2.0f;
    if (feet.x + r > prev[0] && feet.x - r < prev[0] + 1 &&
        feet.y + PLAYER_HEIGHT > prev[1] && feet.y < prev[1] + 1 &&
        feet.z + r > prev[2] && feet.z - r < prev[2] + 1) return;

    world[prev[0]][prev[1]][prev[2]] = (unsigned char)selected;
    PlaySound(placeSound);
    inventory[selected]--;
    objectives[1].progress++;
}
