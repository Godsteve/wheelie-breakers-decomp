/* game/story/story_cscripttextwindow.c  0x800A327C-0x800A3908. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *Anm_GetObj(void *anm);
void Anm_Restart(void *anm);
void Anm_SetRate(void *anm, f32 rate);
void Anm_Stop(void *anm);
void Anm_dtor(void *self, s32 flag);
void CScriptObjBase_Release(void *self);
void CScriptTextWindow_AddText(CScriptTextWindow *self, void *font, void *text, s32 x, s32 y, u8 r, u8 g, u8 b, u8 typing);
void CScriptTextWindow_Close(CScriptTextWindow *self, s32 visible);
void CScriptTextWindow_Draw(CScriptTextWindow *self);
void CScriptTextWindow_Term(CScriptTextWindow *self);
void Model_DrawMtx(void *model, void *layer, void *mtx, void *scaleVec);
void Model_SetAnim(void *model, void *animObj);
void Mtx34_SetTrans(void *mtx, StoryVec3 *trans);
void Mtx34_ctor(void *mtx);
void Mtx34_dtor(void *mtx, s32 flag);
void *SceneManager_GetLayer(void *self, s32 layer);
void ScriptTextLine_Draw(ScriptTextLine *line);
void ScriptTextLine_Set(ScriptTextLine *line, void *font, void *text, s32 x, s32 y, u8 r, u8 g, u8 b, f32 width, s32 alpha, s32 typing);
void StoryScriptUnk88_dtor(void);
void __destroy_new_array(void *array, void *dtor);
extern void *g_sceneManager;
void *memset(void *dst, s32 value, u32 size);

/* 800A327C size 0x88 proven: installs RTTI vtable 80269DA8 */
#pragma cplusplus on
#ifndef SCRIPTWINDOW_CLASS
#define SCRIPTWINDOW_CLASS
class ScriptWindow {
public:
    virtual void init(); /* 0x08 */
    u8 unk4[0x2C];
};
#endif
extern "C" {
void *operator_new(u32 size, s32 heap);
s32 CScriptObjBase_Create(ScriptWindow *self, void *resource, void *name);
extern s32 CScriptTextWindow_vtable[];

/* Creates the message window of the story scenes from its resource. */
ScriptWindow *CScriptTextWindow_ctor(void *resource, void *name) {
    ScriptWindow *window = (ScriptWindow *)operator_new(sizeof(ScriptWindow), 1);

    if (window != NULL) {
        *(s32 **)window = CScriptTextWindow_vtable;
    }
    CScriptObjBase_Create(window, resource, name);
    window->init();
    return window;
}
}
#pragma cplusplus reset

/* 800A3304 size 0x130 proven: vtable slot 8, makes lines and the evm_on/evm_off anims */
extern const s32 lbl_803B3840[2];
extern char *const lbl_803B3858[2];
extern void StoryScriptUnk88_dtor(void);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *block, void *ctor, void *dtor, u32 size, u32 count);
void *memset(void *dst, s32 value, u32 size);
s32 ScriptTextLine_Clear(ScriptTextLine *line);
void Model_ClearOutlineIds(void *model);
void *Anm_ctorName(void *self, void *resource, void *model, s32 kind, char *name, s32 heap);
void Anm_SetRate(void *anm, f32 rate);

typedef struct TextWindowAnims { char *names[2]; } TextWindowAnims;
typedef struct TextWindowLoops { s32 loops[2]; } TextWindowLoops;

/* Called once after the message window was created. Makes its two text lines and the animations for opening and
 * closing. */
s32 CScriptTextWindow_Init(CScriptTextWindow *self) {
    s32 i;

    memset(self->anims, 0, sizeof(self->anims));
    memset(&self->unk20, 0, 4);
    self->base.state = 0;
    self->lines = __construct_new_array(operator_new_array(2 * sizeof(ScriptTextLine) + 0x10, 1), NULL, StoryScriptUnk88_dtor, sizeof(ScriptTextLine), 2);
    /* One line for the text and one for the name of the speaker. */
    for (i = 0; i < 2; i++) {
        ScriptTextLine_Clear(&self->lines[i]);
    }
    Model_ClearOutlineIds(self->base.model);
    {
        /* Kinds and names of the two animations. */
        TextWindowLoops loop = *(TextWindowLoops *)lbl_803B3840;
        TextWindowAnims anim = *(TextWindowAnims *)lbl_803B3858;
        void *anm;
        s32 i;

        for (i = 0; i < 2; i++) {
            anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->base.res, self->base.model, loop.loops[i], anim.names[i], 1);
            }
            self->anims[i] = anm;
            /* They stand still until the window opens or closes. */
            Anm_SetRate(self->anims[i], 0.0f);
        }
    }
    return 1;
}

/* 800A3434 size 0xA0 proven: vtable slot C */
/* Deletes the animations and text lines of the message window and then the common part of the object. */
void CScriptTextWindow_Term(CScriptTextWindow *self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (self->anims[i] != NULL) {
            Anm_dtor(self->anims[i], 1);
            self->anims[i] = NULL;
        }
        self->anims[i] = NULL;
    }
    if (self->lines != NULL) {
        __destroy_new_array(self->lines, StoryScriptUnk88_dtor);
        self->lines = NULL;
    }
    CScriptObjBase_Release(self);
}

/* 800A34D4 size 0x114 tested: fills the next free line | live: off/on in the story talk: window or text missing or stays */
/* Adds a text line to the message window and opens the window if needed. There is room for two lines. Judging
 * by the callers, text, x and y are not a position but the three numbers that find the text (group, sub group,
 * number); r, g, b are the colour. */
void CScriptTextWindow_AddText(CScriptTextWindow *self, void *font, void *text, s32 x, s32 y, u8 r, u8 g, u8 b, u8 typing) {
    /* Window is open or opening: just add the line. */
    if (self->base.state == 1) {
        if (self->lineCount >= 2) {
            return;
        }
    } else {
        /* New message: start again without lines. */
        memset(&self->unk20, 0, 4);
        /* Hidden: play the opening animation. */
        if (self->base.visible == 0) {
            self->base.visible = 1;
            Anm_Stop(self->anims[0]);
            Anm_SetRate(self->anims[0], 1.0f);
            Anm_Restart(self->anims[0]);
            Model_SetAnim(self->base.model, Anm_GetObj(self->anims[0]));
        }
        self->base.state = 1;
    }
    ScriptTextLine_Set(&self->lines[self->lineCount], font, text, x, y, r, g, b, 583.0f, 255, typing);
    self->lineCount++;
}

/* 800A35E8 size 0xB4 tested: clears lines and plays the closing anim unless told to keep it | live: off/on in the story talk: window or text missing or stays */
/* Closes the message window with visible 0, or plays its opening animation again with 1. Does nothing without
 * text lines. */
void CScriptTextWindow_Close(CScriptTextWindow *self, s32 visible) {
    if (self->lineCount != 0) {
        self->base.visible = visible;
        if (visible == 0) {
            /* State 2 = closing; animation 1 belongs to it. */
            self->base.state = 2;
            Anm_Stop(self->anims[1]);
            Anm_SetRate(self->anims[1], 1.0f);
            Anm_Restart(self->anims[1]);
            Model_SetAnim(self->base.model, Anm_GetObj(self->anims[1]));
        } else {
            self->base.state = 1;
            Anm_Stop(self->anims[0]);
            Anm_SetRate(self->anims[0], 1.0f);
            Anm_Restart(self->anims[0]);
            Model_SetAnim(self->base.model, Anm_GetObj(self->anims[0]));
        }
    }
}

/* 800A369C size 0x1AC tested: steps lines and window anim | live: off/on in the story talk: window or text missing or stays */
typedef struct WindowAnm {
    u8 unk0[0x20];
    s32 frameCount; /* 0x20 */
} WindowAnm;
u8 ScriptTextLine_IsFinished(ScriptTextLine *self);
void ScriptTextLine_Update(ScriptTextLine *self);
s32 Anm_IsEnd(void *anm);
f32 Anm_GetFrame(void *anm);

#pragma cplusplus on
extern "C" {
/* Runs the message window for one frame. State 0 is idle, 1 opening and showing text, 2 closing. */
void CScriptTextWindow_Update(CScriptTextWindow *self) {
    f32 alpha = 1.0f;
    u8 update = 1;

    switch (self->base.state) {
    case 0:
        break;
    case 1: {
        s32 finished = 0;

        for (s32 i = 0; i < self->lineCount; i++) {
            /* Count the lines whose text is complete. */
            finished += ScriptTextLine_IsFinished(&self->lines[i]);
        }
        switch (self->unk20) {
        case 0:
            /* Step 0: wait until the window is open. Step 1 then waits for the text. */
            if (Anm_IsEnd(self->anims[0])) {
                self->opened = 1;
                if ((u8)finished == self->lineCount) {
                    self->base.state = 0;
                } else {
                    self->unk20 = 1;
                }
                update = 0;
            }
            break;
        case 1:
            if ((u8)finished == self->lineCount) {
                self->base.state = 0;
            }
            break;
        }
        break;
    }
    case 2:
        /* While closing, the alpha of the text follows the frame of the animation. */
        alpha = Anm_GetFrame(self->anims[1]);
        alpha = alpha / ((WindowAnm *)self->anims[1])->frameCount;
        if (Anm_IsEnd(self->anims[1])) {
            self->base.state = 0;
        }
        break;
    }
    /* Update the lines, except in the frame in which the window has just opened. */
    if (update == 1) {
        for (s32 i = 0; i < self->lineCount; i++) {
            self->lines[i].a = 255.0f * alpha;
            ScriptTextLine_Update(&self->lines[i]);
        }
    }
}
}
#pragma cplusplus reset

/* 800A3848 size 0xC0 proven: vtable slot 10 */
/* Draws the message window, and its text lines once it is fully open. */
void CScriptTextWindow_Draw(CScriptTextWindow *self) {
    f32 mtx[3][4];
    void *layer;
    s32 i;

    if (self->base.visible != 0) {
        layer = SceneManager_GetLayer(g_sceneManager, 0x12);
        Mtx34_ctor(mtx);
        Mtx34_SetTrans(mtx, &self->base.pos);
        Model_DrawMtx(self->base.model, layer, mtx, NULL);
        if (self->opened != 0) {
            for (i = 0; i < self->lineCount; i++) {
                ScriptTextLine_Draw(&self->lines[i]);
            }
        }
        Mtx34_dtor(mtx, -1);
    }
}
