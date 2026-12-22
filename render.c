#include "game.h"

void DrawWorld(void) {
    for (int x = 0; x < W; x++)
        for (int y = 0; y < H; y++)
            for (int z = 0; z < D; z++) {
                unsigned char b = world[x][y][z];
                if (b == AIR || !IsExposed(x, y, z)) continue;
                Vector3 c = { x + 0.5f, y + 0.5f, z + 0.5f };
                DrawCube(c, 1.0f, 1.0f, 1.0f, blockColor[b]);
                DrawCubeWires(c, 1.0f, 1.0f, 1.0f, (Color){ 0, 0, 0, 80 });
            }
}