#include "game.h"

Objective objectives[NUM_OBJ];

int ObjectivesDone(void) {
    for (int i = 0; i < NUM_OBJ; i++) {
        if (objectives[i].progress < objectives[i].target) return 0;
    }
    return 1;
}
