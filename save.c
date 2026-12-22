#include <stdio.h>
#include <string.h>
#include "game.h"

int SaveGame(const char *file) {
    FILE *f = fopen(file, "wb");
    if (f == NULL) return 0;
    int prog[NUM_OBJ];
    for (int i = 0; i < NUM_OBJ; i++) prog[i] = objectives[i].progress;
    int ok = 1;
    ok &= fwrite(world, sizeof(world), 1, f) == 1;
    ok &= fwrite(inventory, sizeof(inventory), 1, f) == 1;
    ok &= fwrite(prog, sizeof(prog), 1, f) == 1;
    ok &= fwrite(enemies, sizeof(enemies), 1, f) == 1;
    ok &= fwrite(&player, sizeof(player), 1, f) == 1;
    ok &= fwrite(&timer, sizeof(timer), 1, f) == 1;
    fclose(f);
    return ok;
}

int LoadGame(const char *file) {
    FILE *f = fopen(file, "rb");
    if (f == NULL) return 0;
    static unsigned char w2[W][H][D];
    int inv2[NUM_BLOCKS], prog[NUM_OBJ];
    Enemy e2[NUM_ENEMIES];
    Player p2;
    float t2;
    int ok = 1;
    ok &= fread(w2, sizeof(w2), 1, f) == 1;
    ok &= fread(inv2, sizeof(inv2), 1, f) == 1;
    ok &= fread(prog, sizeof(prog), 1, f) == 1;
    ok &= fread(e2, sizeof(e2), 1, f) == 1;
    ok &= fread(&p2, sizeof(p2), 1, f) == 1;
    ok &= fread(&t2, sizeof(t2), 1, f) == 1;
    fclose(f);
    if (!ok) return 0;
    ResetGame();
    memcpy(world, w2, sizeof(world));
    memcpy(inventory, inv2, sizeof(inventory));
    for (int i = 0; i < NUM_OBJ; i++) objectives[i].progress = prog[i];
    memcpy(enemies, e2, sizeof(enemies));
    player = p2;
    player.fresh = 2;
    timer = t2;
    return 1;
}