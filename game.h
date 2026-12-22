#ifndef GAME_H
#define GAME_H

#include "raylib.h"

#define W 32
#define H 16
#define D 32
#define NUM_OBJ 4
#define NUM_TREES 10
#define NUM_ENEMIES 3
#define REACH 6.0f
#define ENEMY_REACH 3.0f
#define ENEMY_HEALTH 5
#define PLAYER_HEALTH 5
#define ENEMY_SPEED 1.5f
#define ENEMY_ATTACK_RANGE 2.0f
#define HURT_DELAY 1.0f
#define WALK_SPEED 4.5f
#define GRAVITY 20.0f
#define JUMP_SPEED 7.5f
#define PLAYER_WIDTH 0.6f
#define PLAYER_HEIGHT 1.8f
#define EYE_HEIGHT 1.6f
#define MOUSE_SENS 0.003f

enum { AIR, GRASS, DIRT, STONE, WOOD, LEAVES, NUM_BLOCKS };
typedef enum { STATE_MENU, STATE_PLAYING, STATE_WON, STATE_LOST } GameState;

typedef struct { const char *text; int target; int progress; } Objective;
typedef struct { Vector3 pos; int health; int alive; float flash; } Enemy;
typedef struct { Vector3 pos; float vy; int onGround; float yaw; float pitch; int fresh; } Player;

extern unsigned char world[W][H][D];
extern const Color blockColor[NUM_BLOCKS];
extern const char *blockName[NUM_BLOCKS];
extern Objective objectives[NUM_OBJ];
extern int inventory[NUM_BLOCKS];
extern int selected;
extern Sound breakSound, placeSound;
extern Enemy enemies[NUM_ENEMIES];
extern int playerHealth;
extern float hurtTimer;
extern Sound hitSound;
extern Player player;
extern float timer;
extern Music bgMusic;


int InBounds(int x, int y, int z);
unsigned char Get(int x, int y, int z);
int IsSolid(int x, int y, int z);
int GroundHeight(int x, int z);
void FindClearColumn(int *x, int *z);
void GenerateWorld(void); 
int IsExposed(int x, int y, int z);
void DrawWorld(void);
int ObjectivesDone(void);
int SaveGame(const char *file);
int LoadGame(const char *file);
void BreakBlock(int hit[3]);
void PlaceBlock(int prev[3], Vector3 feet);
void InitEnemies(void);
void UpdateEnemies(Vector3 feet, float dt);
int HitEnemy(Ray ray);
void DrawEnemies(void);
int EnemiesLeft(void);
void ResetGame(void);

#endif
