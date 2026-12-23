/* game/engine/system_main.c  0x80013260-0x80013294. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

M2C_UNK System_Create(s32);
M2C_UNK System_Init(s32);
M2C_UNK System_MainLoop(s32);
extern s32 g_system;
void main(void);

/* 80013260 size 0x34 proven: entry called by runtime start, creates and runs the system object */
void main(void) {
    System_Create(g_system);
    System_Init(g_system);
    System_MainLoop(g_system);
}
