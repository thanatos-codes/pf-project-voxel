#include <math.h>
#include <string.h>
#include "game.h"

Player player;
float timer = 0.0f;
Music bgMusic;

static int Raycast(Ray ray, float maxDist, int hit[3], int prev[3]) {
    prev[0] = (int)floorf(ray.position.x);
    prev[1] = (int)floorf(ray.position.y);
    prev[2] = (int)floorf(ray.position.z);
    for (float t = 0.0f; t < maxDist; t += 0.02f) {
        int cx = (int)floorf(ray.position.x + ray.direction.x * t);
        int cy = (int)floorf(ray.position.y + ray.direction.y * t);
        int cz = (int)floorf(ray.position.z + ray.direction.z * t);
        if (Get(cx, cy, cz) != AIR) {
            hit[0] = cx; hit[1] = cy; hit[2] = cz;
            return 1;
        }
        prev[0] = cx; prev[1] = cy; prev[2] = cz;
    }
    return 0;
}

static void InitObjectives(void) {
    objectives[0] = (Objective){ "Collect 10 stone", 10, 0 };
    objectives[1] = (Objective){ "Place 5 blocks", 5, 0 };
    objectives[2] = (Objective){ "Collect 8 dirt", 8, 0 };
    objectives[3] = (Objective){ "Defeat all enemies", NUM_ENEMIES, 0 };
}

static void ResetPlayer(void) {
    int x = W / 2, z = D / 2;
    FindClearColumn(&x, &z);
    player.pos      = (Vector3){ x + 0.5f, GroundHeight(x, z) + 1.0f, z + 0.5f };
    player.vy       = 0.0f;
    player.onGround = 1;
    player.yaw      = 0.0f;
    player.pitch    = -0.3f;
    player.fresh    = 2;
}

void ResetGame(void) {
    GenerateWorld();
    memset(inventory, 0, sizeof(inventory));
    InitObjectives();
    InitEnemies();
    ResetPlayer();
    timer = 0.0f;
    selected = STONE;
    playerHealth = PLAYER_HEALTH;
    hurtTimer = HURT_DELAY;
}

static int Collides(Vector3 p) {
    float r = PLAYER_WIDTH / 2.0f;
    int x0 = (int)floorf(p.x - r), x1 = (int)floorf(p.x + r);
    int y0 = (int)floorf(p.y),     y1 = (int)floorf(p.y + PLAYER_HEIGHT);
    int z0 = (int)floorf(p.z - r), z1 = (int)floorf(p.z + r);
    for (int x = x0; x <= x1; x++)
        for (int y = y0; y <= y1; y++)
            for (int z = z0; z <= z1; z++)
                if (IsSolid(x, y, z)) return 1;
    return 0;
}

static void TryMove(Vector3 test) {
    if (!Collides(test)) {
        player.pos.x = test.x;
        player.pos.z = test.z;
    } else if (player.onGround) {
        test.y += 1.0f;
        if (!Collides(test)) player.pos = test;
    }
}

static void UpdatePlayer(Camera3D *camera, float dt) {
    if (dt > 0.05f) dt = 0.05f;

    Vector2 md = GetMouseDelta();
    if (player.fresh > 0) { player.fresh--; md = (Vector2){ 0.0f, 0.0f }; }
    player.yaw   -= md.x * MOUSE_SENS;
    player.pitch -= md.y * MOUSE_SENS;
    if (player.pitch >  1.5f) player.pitch =  1.5f;
    if (player.pitch < -1.5f) player.pitch = -1.5f;

    float fx = sinf(player.yaw), fz = cosf(player.yaw);
    float rx = -fz,              rz = fx;
    float mx = 0.0f, mz = 0.0f;
    if (IsKeyDown(KEY_W)) { mx += fx; mz += fz; }
    if (IsKeyDown(KEY_S)) { mx -= fx; mz -= fz; }
    if (IsKeyDown(KEY_D)) { mx += rx; mz += rz; }
    if (IsKeyDown(KEY_A)) { mx -= rx; mz -= rz; }
    float len = sqrtf(mx * mx + mz * mz);
    if (len > 0.0f) {
        mx = mx / len * WALK_SPEED * dt;
        mz = mz / len * WALK_SPEED * dt;
    }

    Vector3 test = player.pos;
    test.x += mx;
    TryMove(test);
    test = player.pos;
    test.z += mz;
    TryMove(test);

    if (IsKeyPressed(KEY_SPACE) && player.onGround) player.vy = JUMP_SPEED;
    player.vy -= GRAVITY * dt;
    test = player.pos;
    test.y += player.vy * dt;
    if (Collides(test)) {
        player.onGround = (player.vy < 0.0f);
        player.vy = 0.0f;
    } else {
        player.pos.y = test.y;
        player.onGround = 0;
    }

    camera->position = (Vector3){ player.pos.x, player.pos.y + EYE_HEIGHT, player.pos.z };
    camera->target = (Vector3){
        camera->position.x + cosf(player.pitch) * sinf(player.yaw),
        camera->position.y + sinf(player.pitch),
        camera->position.z + cosf(player.pitch) * cosf(player.yaw) };
}

static void DrawHotbar(void) {
    int slot = 70, gap = 10, count = NUM_BLOCKS - 1;
    int x0 = GetScreenWidth() / 2 - (count * slot + (count - 1) * gap) / 2;
    int y = GetScreenHeight() - slot - 20;
    for (int b = GRASS; b < NUM_BLOCKS; b++) {
        int x = x0 + (b - 1) * (slot + gap);
        DrawRectangle(x, y, slot, slot, Fade(BLACK, 0.4f));
        DrawRectangle(x + 15, y + 12, slot - 30, slot - 34, blockColor[b]);
        if (b == selected) DrawRectangleLinesEx((Rectangle){ (float)x, (float)y, (float)slot, (float)slot }, 3, YELLOW);
        else               DrawRectangleLines(x, y, slot, slot, DARKGRAY);
        DrawText(TextFormat("%d", b), x + 6, y + 4, 16, LIGHTGRAY);
        DrawText(TextFormat("%d", inventory[b]), x + 6, y + slot - 20, 18, WHITE);
    }
}

static void DrawHUD(void) {
    int cx = GetScreenWidth() / 2, cy = GetScreenHeight() / 2;
    DrawRectangle(cx - 8, cy - 1, 16, 2, WHITE);
    DrawRectangle(cx - 1, cy - 8, 2, 16, WHITE);

    DrawText(TextFormat("Health: %d / %d", playerHealth, PLAYER_HEALTH), 10, 10, 20, RED);
    DrawText(TextFormat("Time: %.0f s", timer), 10, 36, 20, BLACK);

    for (int i = 0; i < NUM_OBJ; i++) {
        Objective o = objectives[i];
        int p = o.progress > o.target ? o.target : o.progress;
        const char *mark = (p >= o.target) ? "[x]" : "[ ]";
        DrawText(TextFormat("%s %s (%d/%d)", mark, o.text, p, o.target),
                 10, 72 + i * 24, 20, BLACK);
    }
    DrawText(TextFormat("Enemies left: %d", EnemiesLeft()), 10, 180, 20, MAROON);
    DrawHotbar();
    DrawFPS(10, GetScreenHeight() - 30);
}

int main(void) {
    InitWindow(1024, 640, "Tiny Voxel Game");
    SetTargetFPS(60);

    InitAudioDevice();
    breakSound = LoadSound("assets/block.mp3");
    placeSound = LoadSound("assets/block.mp3");
    hitSound   = LoadSound("assets/hit.mp3");
    bgMusic    = LoadMusicStream("assets/music.mp3");
    bgMusic.looping = true;
    SetMusicVolume(bgMusic, 0.4f);
    PlayMusicStream(bgMusic);

    Camera3D camera = { 0 };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 70.0f;
    camera.projection = CAMERA_PERSPECTIVE;
    ResetGame();
    GameState state = STATE_MENU;

    while (!WindowShouldClose()) {
        UpdateMusicStream(bgMusic);

        if (state == STATE_MENU) {
            if (IsKeyPressed(KEY_ENTER)) {
                ResetGame();
                DisableCursor();
                state = STATE_PLAYING;
            }
            if (IsKeyPressed(KEY_L) && LoadGame("world.sav")) {
                DisableCursor();
                state = STATE_PLAYING;
            }
            BeginDrawing();
            ClearBackground(SKYBLUE);
            DrawText("TINY VOXEL GAME", 330, 200, 40, BLACK);
            DrawText("ENTER = new game    L = load game    ESC = quit", 230, 280, 20, DARKGRAY);
            EndDrawing();
        }
        else if (state == STATE_PLAYING) {
            timer += GetFrameTime();
            UpdatePlayer(&camera, GetFrameTime());
            UpdateEnemies(player.pos, GetFrameTime());

            for (int b = 1; b < NUM_BLOCKS; b++) {
                if (IsKeyPressed(KEY_ONE + b - 1)) selected = b;
            }
            if (IsKeyPressed(KEY_F5)) TraceLog(LOG_INFO, SaveGame("world.sav") ? "Saved" : "Save failed");
            if (IsKeyPressed(KEY_F9)) TraceLog(LOG_INFO, LoadGame("world.sav") ? "Loaded" : "Load failed");

            Ray ray = GetScreenToWorldRay(
                (Vector2){ GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f }, camera);
            int hit[3], prev[3];
            int hasHit = Raycast(ray, REACH, hit, prev);

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                if (!HitEnemy(ray) && hasHit) BreakBlock(hit);
            }
            if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && hasHit) {
                PlaceBlock(prev, player.pos);
            }

            if (playerHealth <= 0) {
                EnableCursor();
                state = STATE_LOST;
            } else if (ObjectivesDone()) {
                EnableCursor();
                state = STATE_WON;
            }

            BeginDrawing();
            ClearBackground(SKYBLUE);
            BeginMode3D(camera);
                DrawWorld();
                DrawEnemies();
                if (hasHit) {
                    DrawCubeWires((Vector3){ hit[0] + 0.5f, hit[1] + 0.5f, hit[2] + 0.5f },
                                  1.02f, 1.02f, 1.02f, WHITE);
                }
            EndMode3D();
            DrawHUD();
            EndDrawing();
        }
        else if (state == STATE_LOST) {
            if (IsKeyPressed(KEY_ENTER)) state = STATE_MENU;
            BeginDrawing();
            ClearBackground(SKYBLUE);
            DrawText("YOU DIED", 380, 200, 50, MAROON);
            DrawText("Press ENTER to return to the menu", 330, 300, 20, DARKGRAY);
            EndDrawing();
        }
        else {  // STATE_WON
            if (IsKeyPressed(KEY_ENTER)) state = STATE_MENU;
            BeginDrawing();
            ClearBackground(SKYBLUE);
            DrawText("YOU WIN!", 400, 200, 50, DARKGREEN);
            DrawText(TextFormat("Time: %.0f seconds", timer), 400, 280, 24, BLACK);
            DrawText("Press ENTER to return to the menu", 330, 340, 20, DARKGRAY);
            EndDrawing();
        }
    }

    UnloadSound(breakSound);
    UnloadSound(placeSound);
    UnloadSound(hitSound);
    UnloadMusicStream(bgMusic);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
