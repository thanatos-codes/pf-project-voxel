#include <math.h>
#include "game.h"

Enemy enemies[NUM_ENEMIES];
int playerHealth = PLAYER_HEALTH;
float hurtTimer = 0.0f;
Sound hitSound;

static const int enemySpawn[NUM_ENEMIES][2] = { { 24, 24 }, { 8, 24 }, { 24, 8 } };

void InitEnemies(void) {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        int x = enemySpawn[i][0], z = enemySpawn[i][1];
        FindClearColumn(&x, &z);
        enemies[i].pos    = (Vector3){ x + 0.5f, GroundHeight(x, z) + 1.5f, z + 0.5f };
        enemies[i].health = ENEMY_HEALTH;
        enemies[i].alive  = 1;
        enemies[i].flash  = 0.0f;
    }
}

static int CanEnter(Enemy *e, float nx, float nz) {
    int cx = (int)floorf(nx), cz = (int)floorf(nz);
    if (!InBounds(cx, 0, cz)) return 0;
    int here  = GroundHeight((int)e->pos.x, (int)e->pos.z);
    int there = GroundHeight(cx, cz);
    return there - here <= 1 && Get(cx, there + 1, cz) == AIR;
}

static void MoveEnemy(Enemy *e, Vector3 target, float dt) {
    float dx = target.x - e->pos.x;
    float dz = target.z - e->pos.z;
    float flat = sqrtf(dx * dx + dz * dz);
    if (flat > 0.1f) {
        float nx = e->pos.x + dx / flat * ENEMY_SPEED * dt;
        float nz = e->pos.z + dz / flat * ENEMY_SPEED * dt;
        if (CanEnter(e, nx, nz))              { e->pos.x = nx; e->pos.z = nz; }
        else if (CanEnter(e, nx, e->pos.z))   e->pos.x = nx;
        else if (CanEnter(e, e->pos.x, nz))   e->pos.z = nz;
    }
    e->pos.y = GroundHeight((int)e->pos.x, (int)e->pos.z) + 1.5f;
}

void UpdateEnemies(Vector3 feet, float dt) {
    Vector3 body = { feet.x, feet.y + PLAYER_HEIGHT / 2.0f, feet.z };
    hurtTimer -= dt;
    for (int i = 0; i < NUM_ENEMIES; i++) {
        Enemy *e = &enemies[i];
        if (!e->alive) continue;
        if (e->flash > 0.0f) e->flash -= dt;
        MoveEnemy(e, body, dt);

        float dx = body.x - e->pos.x;
        float dy = body.y - e->pos.y;
        float dz = body.z - e->pos.z;
        float dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (dist < ENEMY_ATTACK_RANGE && hurtTimer <= 0.0f) {
            playerHealth--;
            hurtTimer = HURT_DELAY;
        }
    }
}

int HitEnemy(Ray ray) {
    int best = -1;
    float bestDist = ENEMY_REACH;
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (!enemies[i].alive) continue;
        Vector3 p = enemies[i].pos;
        BoundingBox box = { { p.x - 0.5f, p.y - 0.5f, p.z - 0.5f },
                            { p.x + 0.5f, p.y + 0.5f, p.z + 0.5f } };
        RayCollision rc = GetRayCollisionBox(ray, box);
        if (rc.hit && rc.distance < bestDist) {
            best = i;
            bestDist = rc.distance;
        }
    }
    if (best < 0) return 0;

    PlaySound(hitSound);
    enemies[best].flash = 0.15f;
    enemies[best].health--;
    if (enemies[best].health <= 0) {
        enemies[best].alive = 0;
        objectives[3].progress++;
    }
    return 1;
}

void DrawEnemies(void) {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (!enemies[i].alive) continue;
        Vector3 p = enemies[i].pos;
        DrawCube(p, 1.0f, 1.0f, 1.0f, enemies[i].flash > 0.0f ? WHITE : RED);
        DrawCubeWires(p, 1.0f, 1.0f, 1.0f, BLACK);
    }
}

int EnemiesLeft(void) {
    int n = 0;
    for (int i = 0; i < NUM_ENEMIES; i++) if (enemies[i].alive) n++;
    return n;
}
