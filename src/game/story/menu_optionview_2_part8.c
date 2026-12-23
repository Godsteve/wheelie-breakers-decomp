/* game/story/menu_optionview_2_part8.c  0x800B64F8-0x800B6508. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

u8 OptionDsLinkView_GetResult(void *arg0);
void OptionDsLinkView_SetGuideVisible(void *arg0, s8 arg1);

/* 800B64F8 size 0x8 tested: live test: Code: the byte +144 only decides whether the button guide is drawn in OptionDsLinkView_Draw. | was OptionDsLinkView_SetActive */
void OptionDsLinkView_SetGuideVisible(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x144) = arg1;
}

/* 800B6500 size 0x8 tested: returns +145; success unlocks item 0x10000 | live: off/on on the options screen */
u8 OptionDsLinkView_GetResult(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x145);
}
