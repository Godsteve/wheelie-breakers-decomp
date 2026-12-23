/* game/engine/system_home_button__80023098.c: HomeButton_Init. Belongs to game/engine/system_home_button.c, kept apart because its declarations differ from its neighbours'. */
/* 80023098 size 0x194 proven: loads files under /HomeButton2, HBM data */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
/* parameters of the HOME Menu library, as in libs/ogws/include/homebuttonMiniLib/HBMTypes.h */
typedef struct HBMParam {
    void *layoutBuf; /* 0x00 */
    void *spkSeBuf; /* 0x04 */
    void *msgBuf; /* 0x08 */
    void *configBuf; /* 0x0C */
    void *mem; /* 0x10 */
    void *soundCallback; /* 0x14 */
    s32 backFlag; /* 0x18 */
    s32 region; /* 0x1C, language of the texts */
    s32 cursor; /* 0x20 */
    s32 messageFlag; /* 0x24 */
    u32 configBufSize; /* 0x28 */
    u32 memSize; /* 0x2C */
    f32 frameDelta; /* 0x30 */
    f32 adjustX; /* 0x34 */
    f32 adjustY; /* 0x38 */
    void *allocator; /* 0x3C */
} HBMParam;
typedef struct HomeButton {
    s32 state; /* 0x00, 0 loading, 1 waiting for the button, 2 open */
    File *layoutFile; /* 0x04 */
    File *messageFile; /* 0x08 */
    File *iconFile; /* 0x0C */
    File *soundFile; /* 0x10 */
    File *configFile; /* 0x14 */
    File *speakerFile; /* 0x18 */
    HBMParam param; /* 0x1C */
    void *soundMem; /* 0x5C */
    s32 padDataMode; /* 0x60, restored after closing */
    u8 enabled; /* 0x64 */
    u8 clearColor[3]; /* 0x65, restored after closing */
    u8 isBlackOut; /* 0x68 */
} HomeButton;
static const char s_messagePath[0x40] = "/HomeButton2/home.csv";
static const char s_iconPath[0x40] = "/HomeButton2/homeBtnIcon.tpl";
static const char s_speakerPath[0x40] = "/HomeButton2/SpeakerSe.arc";
static const char s_configPath[0x40] = "/HomeButton2/config.txt";
static const char s_soundPath[0x40] = "/HomeButton2/HomeButtonSe.arc";
static const char s_layoutPaths[4][0x40] = {
    "/HomeButton2/homeBtn.arc",
    "/HomeButton2/homeBtn_ENG.arc",
    "/HomeButton2/homeBtn_FRA.arc",
    "/HomeButton2/homeBtn_SPA.arc",
};
u8 SCGetLanguage(void);
void *operator_new(u32 size, s32 heap);
File *File_ctorPriority(File *self, const char *path, u8 type, s8 priority);

static inline File *File_New(const char *path) {
    File *file = operator_new(sizeof(File), 0);

    if (file != NULL) {
        file = File_ctorPriority(file, path, 1, 1);
    }
    return file;
}

/* starts loading the files of the HOME Menu in the language of the console */
void HomeButton_Init(HomeButton *self) {
    s32 index;

    switch (SCGetLanguage()) {
    case 4:
        self->param.region = 4;
        index = 3;
        break;
    case 3:
        self->param.region = 3;
        index = 2;
        break;
    default:
        self->param.region = 1;
        index = 1;
        break;
    }
    self->layoutFile = File_New(s_layoutPaths[index]);
    self->messageFile = File_New(s_messagePath);
    self->iconFile = File_New(s_iconPath);
    self->speakerFile = File_New(s_speakerPath);
    self->configFile = File_New(s_configPath);
    self->soundFile = File_New(s_soundPath);
    self->enabled = 0;
    self->state = 0;
    self->isBlackOut = 0;
}
