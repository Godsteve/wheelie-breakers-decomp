/* game/story/story_storyscript.c  0x800A038C-0x800A0584. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"


/* 800A038C size 0xDC tested: draws background, characters, window, text lines, fade | live: off: story screen black */
#pragma cplusplus on
#ifndef SCRIPTOBJ_CLASS
#define SCRIPTOBJ_CLASS
class ScriptObj {
public:
    virtual void init(); /* 0x08 */
    virtual void term(); /* 0x0C */
    virtual void draw(); /* 0x10 */
};
#endif
extern "C" {
void ScriptTextLine_Draw(ScriptTextLine *line);

/* Draws the story scene: characters, up to two backgrounds, the message window and the two extra text lines. */
void StoryScript_Draw(StoryScript *self) {
    s32 i;

    for (i = 0; i < 22; i++) {
        if (self->chrs[i] != NULL) {
            ((ScriptObj *)self->chrs[i])->draw();
        }
    }
    for (i = 0; i < 2; i++) {
        if (self->curBg[i] != NULL) {
            ((ScriptObj *)self->curBg[i])->draw();
        }
    }
    ((ScriptObj *)self->window)->draw();
    for (i = 0; i < 2; i++) {
        ScriptTextLine_Draw(&self->textLines[i]);
    }
}
}
#pragma cplusplus reset

/* 800A0468 size 0x11C tested: op 02; fade alpha rises to black | live: own script line injected into the running talk: the picture or sound did what the name says */
extern void *g_sceneManager;
typedef struct ScriptFadeCmd {
    u8 op;
    u8 unk1;
    u8 frames; /* 0x2 */
} ScriptFadeCmd;
void SceneManager_SetFadeColor(void *self, u8 r, u8 g, u8 b, u8 alpha);

/* cmdWork[0] = alpha, cmdWork[1] = frame */
s32 StoryScript_OpFadeOut(StoryScript *self, ScriptFadeCmd *cmd) {
    void *scene = g_sceneManager;

    switch (self->cmdStep) {
    case 0:
        self->cmdWork[0] = 0;
        SceneManager_SetFadeColor(scene, 0, 0, 0, 0);
        self->cmdWork[1] = 0;
        self->cmdStep = 1;
        break;
    case 1:
        self->cmdWork[1]++;
        if (self->cmdWork[1] >= cmd->frames) {
            self->cmdWork[1] = cmd->frames;
        }
        self->cmdWork[0] = 255.0 * ((f32)self->cmdWork[1] / (f32)cmd->frames);
        SceneManager_SetFadeColor(scene, 0, 0, 0, self->cmdWork[0]);
        if (self->cmdWork[0] >= 255) {
            return 1;
        }
        break;
    }
    return 0;
}
