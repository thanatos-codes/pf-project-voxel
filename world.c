#include <math.h>
#include <string.h>
#include "game.h"

unsigned char world[W][H][D];
const Color blockColor[NUM_BLOCKS] = { BLANK, GREEN, BROWN, GRAY, { 90, 60, 30, 255 }, { 30, 120, 40, 255 } };
const char *blockName[NUM_BLOCKS] = { "Air", "Grass", "Dirt", "Stone", "Wood", "Leaves" };

int InBounds(int x, int y, int z) {
    return x >= 0 && x < W && y >= 0 && y < H && z >= 0 && z < D;
}

unsigned char Get(int x, int y, int z) {
    return InBounds(x, y, z) ? world[x][y][z] : AIR;
}

int IsSolid(int x, int y, int z) {
    if (x < 0 || x >= W || z < 0 || z >= D || y < 0) return 1;
    if (y >= H) return 0;
    return world[x][y][z] != AIR;
}

int GroundHeight(int x, int z) {
    for (int y = H - 1; y >= 0; y--) {
        unsigned char b = Get(x, y, z);
        if (b != AIR && b != WOOD && b != LEAVES) return y;
    }
    return 0;
}

void FindClearColumn(int *x, int *z) {
    for (int tries = 0; tries < W; tries++) {
        int gy = GroundHeight(*x, *z);
        if (Get(*x, gy + 1, *z) == AIR && Get(*x, gy + 2, *z) == AIR) return;
        *x = (*x + 1) % W;
    }
}

static void PlantTree(int x, int z) {
    int gy = GroundHeight(x, z);
    if (gy + 5 >= H || Get(x, gy + 1, z) != AIR) return;
    for (int dy = 1; dy <= 4; dy++) world[x][gy + dy][z] = WOOD;
    for (int dy = 3; dy <= 5; dy++) {
        int r = (dy == 5) ? 1 : 2;
        for (int dx = -r; dx <= r; dx++) {
            for (int dz = -r; dz <= r; dz++) {
                if (dx == 0 && dz == 0 && dy <= 4) continue;
                if (dx * dx == 4 && dz * dz == 4) continue;
                if (InBounds(x + dx, gy + dy, z + dz) && world[x + dx][gy + dy][z + dz] == AIR)
                    world[x + dx][gy + dy][z + dz] = LEAVES;
            }
        }
    }
}

void GenerateWorld(void) {
    memset(world, 0, sizeof(world));
    for (int x = 0; x < W; x++) {
        for (int z = 0; z < D; z++) {
            int h = 6 + (int)(2.0f * sinf(x * 0.3f) + 2.0f * cosf(z * 0.25f));
            if (h < 1) h = 1;
            if (h > H - 1) h = H - 1;
            for (int y = 0; y <= h; y++) {
                world[x][y][z] = (y == h) ? GRASS : (y > h - 3 ? DIRT : STONE);
            }
        }
    }
    for (int i = 0; i < NUM_TREES; i++) {
        PlantTree(GetRandomValue(3, W - 4), GetRandomValue(3, D - 4));
    }
}

int IsExposed(int x, int y, int z) {
    return Get(x + 1, y, z) == AIR || Get(x - 1, y, z) == AIR ||
           Get(x, y + 1, z) == AIR || Get(x, y - 1, z) == AIR ||
           Get(x, y, z + 1) == AIR || Get(x, y, z - 1) == AIR;
}
