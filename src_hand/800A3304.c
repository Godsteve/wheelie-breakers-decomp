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
