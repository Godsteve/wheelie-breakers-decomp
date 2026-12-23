/* game/menu/menu_keyboard_window__800EF27C.c: CKeyboardWindow_OnKey. Belongs to game/menu/menu_keyboard_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800EF27C size 0x1BB4 proven: cursor moves over key grid, A inserts letter, B deletes */
#include "wb/menu.h"

#pragma use_lmw_stmw off
#pragma pool_strings on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma cplusplus on
extern "C" {
typedef struct KeyboardWindow {
    /* 0x0000 */ void *keyModels[75];
    /* 0x012C */ void *textModels[75];
    /* 0x0258 */ void *keyAnims[146];  /* two for each key: chosen, not chosen */
    /* 0x04A0 */ void *res;
    /* 0x04A4 */ void *confirmDialog;
    /* 0x04A8 */ void *messageDialog;
    /* 0x04AC */ Vec3f keyPos[75];  /* 74: the button guide */
    /* 0x0830 */ u8 unk830[8];
    /* 0x0838 */ s32 keyState[73];  /* 0: chosen, 1: not chosen */
    /* 0x095C */ s32 cursor;
    /* 0x0960 */ s32 state;
    /* 0x0964 */ s32 page;  /* which set of letters */
    /* 0x0968 */ Vec3f textPos[74];  /* 73: the text line */
    /* 0x0CE0 */ Vec3f textSize[74];
    /* 0x1058 */ s32 fontSize[74];
    /* 0x1180 */ s32 textAlign[74];
    /* 0x12A8 */ const char *texts[74];
    /* 0x13D0 */ char confirmText[0x80];
    /* 0x1450 */ char messageText[0x80];
    /* 0x14D0 */ s32 messageVisible;
    /* 0x14D4 */ char text[0x1F];
    /* 0x14F3 */ char shownText[0x21];  /* text with the cursor mark */
    /* 0x1514 */ s32 letterKeys[16];  /* the key of each letter */
    /* 0x1554 */ s32 textLength;
    /* 0x1558 */ u8 unk1558;
    /* 0x1559 */ u8 confirmOpen;
    /* 0x155A */ u8 messageOpen;
    /* 0x155B */ u8 lastIsWide;  /* the last letter has 2 bytes */
    /* 0x155C */ s32 charWidth[16];  /* 1 or 2 bytes per letter */
    /* 0x159C */ s32 maxLength;
    /* 0x15A0 */ u8 latinOnly;  /* no keys 3 and 4 (kana), own set of signs */
    /* 0x15A4 */ CButtonGuide *buttonGuide;
    /* 0x15A8 */ f32 scaleX;
    /* 0x15AC */ f32 textOffsetY;
    /* 0x15B0 */ u8 isDone;
    /* 0x15B4 */ s32 result;  /* 0: name chosen, 1: no */
} KeyboardWindow;

void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);
char *strcat(char *dst, const char *src);
s32 strcmp(const char *a, const char *b);
s32 sprintf(char *dst, const char *format, ...);
void SoundManager_Play(void *self, u32 soundId, void *owner, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
s32 FontMgr_CountChars(void *self, const char *text, s32 fontKind);
void Anm_Restart(void *self);
void *Anm_GetObj(void *self);
void Model_SetAnim(void *model, void *anim);
s32 MenuDialogYesNo_MoveCursor(void *self, s32 direction);
void MenuDialogYesNo_SetCursor(void *self, s32 cursor);
void MenuDialogYesNo_SetButtonState(void *self, s32 button, s32 state);
void MenuDialogYesNo_SetMessage(void *self, const char *message);
void MenuDialogOk_SetButtonState(void *self, s32 button, s32 state);
void MenuDialogOk_SetMessage(void *self, const char *message);
extern void *gSoundManager;
extern void *gFontMgr;
extern const f32 lbl_803B2FA8; /* default volume 1.0 */
extern const char sKeyboardCursorMark[2]; /* cursor mark */
extern const char lbl_80259150[]; /* "main01_06", at 16 " " */

/* texts of the keys, 75 for each set of letters: plain, voiced, half voiced */
static char sEarlierNames[0x9F8] = {"m32_01"};
static char sHiragana[75][0x10] = {"OK"};
static char sHiraganaVoiced[75][0x10] = {"OK"};
static char sHiraganaHalfVoiced[75][0x10] = {"OK"};
static char sKatakana[75][0x10] = {"OK"};
static char sKatakanaVoiced[75][0x10] = {"OK"};
static char sKatakanaHalfVoiced[75][0x10] = {"OK"};
/* 1: the letter has a voiced or half voiced form */
static s32 sHiraganaHasVoiced[75] = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0,
    0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 0, 0, 0,
    0, 0, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
static s32 sKatakanaHasVoiced[75] = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0,
    0, 0, 0, 0, 1, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 0, 0, 0,
    0, 0, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
static s32 sKanaHasHalfVoiced[75] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
static char sLatin[75][0x10] = {"OK"};
static char sSigns[75][0x10] = {"OK"};
static char sLatinSigns[75][0x10] = {"OK"};

/* state 0: chosen, 1: not chosen */
static inline void CKeyboardWindow_SetKeyState(KeyboardWindow *self, s32 key, s32 state) {
    s32 anim;

    self->keyState[key] = state;
    anim = key * 2 + state;
    Anm_Restart(self->keyAnims[anim]);
    Model_SetAnim(self->keyModels[key], Anm_GetObj(self->keyAnims[anim]));
}

/* Handles a pressed button. Returns the key at the cursor, or -1 when the text was confirmed with Yes or when B
 * was pressed on the keys. */
s32 CKeyboardWindow_OnKey(KeyboardWindow *self, s32 key) {
    if (self->isDone) {
        return self->cursor;
    }
    if (self->messageOpen) {
        if (self->messageVisible && key == 0x800) {
            self->isDone = 1;
            MenuDialogOk_SetButtonState(self->messageDialog, 0, 2);
            SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            self->result = 0;
        }
        return self->cursor;
    }
    if (self->confirmOpen) {
        if (key == 0x400) {
            SoundManager_Play(gSoundManager, 0x4F9, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            self->confirmOpen = 0;
        } else if (key == 1) {
            MenuDialogYesNo_MoveCursor(self->confirmDialog, key);
        } else if (key == 2) {
            MenuDialogYesNo_MoveCursor(self->confirmDialog, key);
        } else if (key == 0x800) {
            self->isDone = 1;
            s32 choice = MenuDialogYesNo_MoveCursor(self->confirmDialog, key);
            MenuDialogYesNo_SetButtonState(self->confirmDialog, choice, 2);
            if (choice == 0) {
                SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                memset(self->messageText, 0, 0x80);
                sprintf(self->messageText, self->texts[2], self->text);
                MenuDialogOk_SetMessage(self->messageDialog, self->messageText);
                self->result = 0;
                return -1;
            }
            SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            self->result = 1;
        }
        return self->cursor;
    }

    CKeyboardWindow_SetKeyState(self, self->cursor, 1);
    switch (key) {
    case 8:
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        if (self->cursor == 0) {
            self->cursor = 6;
        } else if (self->cursor >= 1 && self->cursor <= 6) {
            self->cursor = 72;
        } else if (self->cursor >= 7 && self->cursor <= 17) {
            self->cursor = 0;
        } else if (self->cursor >= 18 && self->cursor <= 72) {
            self->cursor -= 11;
        }
        break;
    case 1:
        if (self->cursor != 0) {
            SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        }
        if (self->cursor == 0) {
            self->cursor = 0;
        } else if (self->cursor == 1) {
            self->cursor = 6;
        } else if (self->cursor == 7) {
            self->cursor = 17;
        } else if (self->cursor == 18) {
            self->cursor = 28;
        } else if (self->cursor == 29) {
            self->cursor = 39;
        } else if (self->cursor == 40) {
            self->cursor = 50;
        } else if (self->cursor == 51) {
            self->cursor = 61;
        } else if (self->cursor == 62) {
            self->cursor = 72;
        } else if (self->latinOnly) {
            if (self->cursor == 5) {
                self->cursor = 2;
            } else {
                self->cursor--;
            }
        } else {
            self->cursor--;
        }
        break;
    case 4:
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        if (self->cursor == 0) {
            self->cursor = 7;
        } else if (self->cursor >= 1 && self->cursor <= 6) {
            self->cursor = 0;
        } else if (self->cursor >= 7 && self->cursor <= 61) {
            self->cursor += 11;
        } else if (self->cursor >= 62 && self->cursor <= 72) {
            self->cursor = 1;
        }
        break;
    case 2:
        if (self->cursor != 0) {
            SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        }
        if (self->cursor == 0) {
            self->cursor = 0;
        } else if (self->cursor == 6) {
            self->cursor = 1;
        } else if (self->cursor == 17) {
            self->cursor = 7;
        } else if (self->cursor == 28) {
            self->cursor = 18;
        } else if (self->cursor == 39) {
            self->cursor = 29;
        } else if (self->cursor == 50) {
            self->cursor = 40;
        } else if (self->cursor == 61) {
            self->cursor = 51;
        } else if (self->cursor == 72) {
            self->cursor = 62;
        } else if (self->latinOnly) {
            if (self->cursor == 2) {
                self->cursor = 5;
            } else {
                self->cursor++;
            }
        } else {
            self->cursor++;
        }
        break;
    case 0x400:
        SoundManager_Play(gSoundManager, 0x4F9, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        return -1;
    case 0x800:
        if (self->cursor == 0) {
            /* OK: at least one letter that is not a space */
            if (self->textLength > 0) {
                s32 size = 0;
                s32 hasLetter = 0;

                for (s32 i = 0; i < self->textLength; i++) {
                    size += self->charWidth[i];
                }
                for (s32 i = 0; i < size; i++) {
                    if ((u8)self->text[i] != 0x20u) {
                        hasLetter = 1;
                        break;
                    }
                }
                if (hasLetter) {
                    self->confirmOpen = 1;
                    MenuDialogYesNo_SetCursor(self->confirmDialog, 0);
                    memset(self->confirmText, 0, 0x80);
                    sprintf(self->confirmText, self->texts[1], self->text);
                    MenuDialogYesNo_SetMessage(self->confirmDialog, self->confirmText);
                    SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                } else {
                    SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                }
            } else {
                SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            }
        } else if (self->cursor >= 1 && self->cursor <= 6) {
            if (self->cursor == 1) {
                /* takes the last letter away */
                if (self->textLength > 0) {
                    SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                    s32 size = 0;

                    for (s32 i = 0; i < self->textLength; i++) {
                        size += self->charWidth[i];
                    }
                    if (self->charWidth[self->textLength - 1] == 2) {
                        self->text[size - 1] = 0;
                        self->text[size - 2] = 0;
                    } else {
                        self->text[size - 1] = 0;
                    }
                    self->letterKeys[self->textLength] = 0;
                    memset(self->shownText, 0, 0x20);
                    memcpy(self->shownText, self->text, 0x1F);
                    strcat(self->shownText, sKeyboardCursorMark);
                    self->textLength--;
                    self->charWidth[self->textLength] = 0;
                } else {
                    SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                }
            } else if (self->cursor == 2) {
                if (self->textLength < self->maxLength) {
                    SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                    strcat(self->text, lbl_80259150 + 0x10);
                    self->letterKeys[self->textLength] = self->cursor;
                    self->charWidth[self->textLength] = 1;
                    self->textLength++;
                    memset(self->shownText, 0, 0x20);
                    memcpy(self->shownText, self->text, 0x1F);
                    if (self->textLength < self->maxLength) {
                        strcat(self->shownText, sKeyboardCursorMark);
                    }
                } else {
                    SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                }
            } else if (self->cursor == 3) {
                SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                self->page = 0;
            } else if (self->cursor == 4) {
                SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                self->page = 1;
            } else if (self->cursor == 5) {
                SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                self->page = 2;
            } else if (self->cursor == 6) {
                SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                self->page = 3;
            }
        } else if (self->cursor >= 7 && self->cursor <= 72) {
            switch (self->page) {
            case 0:
                if (FontMgr_CountChars(gFontMgr, sHiragana[self->cursor], 2) != 0) {
                    if (self->cursor != 17 && self->cursor != 28) {
                        if (self->textLength < self->maxLength) {
                            SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                            strcat(self->text, sHiragana[self->cursor]);
                            self->letterKeys[self->textLength] = self->cursor;
                            self->lastIsWide = 1;
                            self->charWidth[self->textLength] = 2;
                            self->textLength++;
                            memset(self->shownText, 0, 0x20);
                            memcpy(self->shownText, self->text, 0x1F);
                            if (self->textLength < self->maxLength) {
                                strcat(self->shownText, sKeyboardCursorMark);
                            }
                        } else {
                            SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                        }
                    } else if (self->textLength != 0) {
                        /* the keys that put a mark on the last letter */
                        if (self->lastIsWide) {
                            s32 size = 0;
                            s32 index = 0;

                            for (s32 i = 0; i < self->textLength; i++) {
                                size += self->charWidth[i];
                            }
                            char letter[3];
                            s32 mark = 0;
                            s32 isKatakana = 0;

                            memset(letter, 0, 3);
                            letter[0] = self->text[size - 2];
                            letter[1] = self->text[size - 1];
                            for (s32 table = 0; table < 6; table++) {
                                for (s32 key = 7; key < 75; key++) {
                                    if (table == 0) {
                                        if (strcmp(sHiragana[key], letter) == 0) {
                                            index = key;
                                            mark = 0;
                                            break;
                                        }
                                    } else if (table == 1) {
                                        if (strcmp(sHiraganaVoiced[key], letter) == 0) {
                                            index = key;
                                            mark = 1;
                                            break;
                                        }
                                    } else if (table == 2) {
                                        if (strcmp(sHiraganaHalfVoiced[key], letter) == 0) {
                                            index = key;
                                            mark = 2;
                                            break;
                                        }
                                    } else if (table == 3) {
                                        if (strcmp(sKatakana[key], letter) == 0) {
                                            index = key;
                                            mark = 0;
                                            isKatakana = 1;
                                            break;
                                        }
                                    } else if (table == 4) {
                                        if (strcmp(sKatakanaVoiced[key], letter) == 0) {
                                            index = key;
                                            mark = 1;
                                            isKatakana = 1;
                                            break;
                                        }
                                    } else if (table == 5) {
                                        if (strcmp(sKatakanaHalfVoiced[key], letter) == 0) {
                                            index = key;
                                            mark = 2;
                                            isKatakana = 1;
                                            break;
                                        }
                                    }
                                }
                            }
                            s32 canMark = 0;
                            if (self->cursor == 17) {
                                if (!isKatakana) {
                                    if (sHiraganaHasVoiced[index] == 1 && mark != 1) {
                                        canMark = 1;
                                    }
                                } else {
                                    if (sKatakanaHasVoiced[index] == 1 && mark != 1) {
                                        canMark = 1;
                                    }
                                }
                            } else if (self->cursor == 28) {
                                if (sKanaHasHalfVoiced[index] == 1 && mark != 2) {
                                    canMark = 1;
                                }
                            }
                            if (canMark) {
                                s32 textSize = 0;
                                for (s32 i = 0; i < self->textLength; i++) {
                                    textSize += self->charWidth[i];
                                }
                                self->text[textSize - 1] = 0;
                                self->text[textSize - 2] = 0;
                                if (!isKatakana) {
                                    if (self->cursor == 17) {
                                        strcat(self->text, sHiraganaVoiced[index]);
                                    } else if (self->cursor == 28) {
                                        strcat(self->text, sHiraganaHalfVoiced[index]);
                                    }
                                } else {
                                    if (self->cursor == 17) {
                                        strcat(self->text, sKatakanaVoiced[index]);
                                    } else if (self->cursor == 28) {
                                        strcat(self->text, sKatakanaHalfVoiced[index]);
                                    }
                                }
                                SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                                memset(self->shownText, 0, 0x20);
                                memcpy(self->shownText, self->text, 0x1F);
                                if (self->textLength < self->maxLength) {
                                    strcat(self->shownText, sKeyboardCursorMark);
                                }
                            } else {
                                SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                            }
                        } else {
                            SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                        }
                    } else {
                        SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                    }
                } else {
                    SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                }
                break;
            case 1:
                if (FontMgr_CountChars(gFontMgr, sKatakana[self->cursor], 2) != 0) {
                    if (self->cursor != 17 && self->cursor != 28) {
                        if (self->textLength < self->maxLength) {
                            SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                            strcat(self->text, sKatakana[self->cursor]);
                            self->letterKeys[self->textLength] = self->cursor;
                            self->lastIsWide = 1;
                            self->charWidth[self->textLength] = 2;
                            self->textLength++;
                            memset(self->shownText, 0, 0x20);
                            memcpy(self->shownText, self->text, 0x1F);
                            if (self->textLength < self->maxLength) {
                                strcat(self->shownText, sKeyboardCursorMark);
                            }
                        } else {
                            SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                        }
                    } else if (self->textLength != 0) {
                        /* the keys that put a mark on the last letter */
                        if (self->lastIsWide) {
                            s32 size = 0;
                            s32 index = 0;

                            for (s32 i = 0; i < self->textLength; i++) {
                                size += self->charWidth[i];
                            }
                            char letter[3];
                            s32 mark = 0;
                            s32 isKatakana = 0;

                            memset(letter, 0, 3);
                            letter[0] = self->text[size - 2];
                            letter[1] = self->text[size - 1];
                            for (s32 table = 0; table < 6; table++) {
                                for (s32 key = 7; key < 75; key++) {
                                    if (table == 0) {
                                        if (strcmp(sHiragana[key], letter) == 0) {
                                            index = key;
                                            mark = 0;
                                            break;
                                        }
                                    } else if (table == 1) {
                                        if (strcmp(sHiraganaVoiced[key], letter) == 0) {
                                            index = key;
                                            mark = 1;
                                            break;
                                        }
                                    } else if (table == 2) {
                                        if (strcmp(sHiraganaHalfVoiced[key], letter) == 0) {
                                            index = key;
                                            mark = 2;
                                            break;
                                        }
                                    } else if (table == 3) {
                                        if (strcmp(sKatakana[key], letter) == 0) {
                                            index = key;
                                            mark = 0;
                                            isKatakana = 1;
                                            break;
                                        }
                                    } else if (table == 4) {
                                        if (strcmp(sKatakanaVoiced[key], letter) == 0) {
                                            index = key;
                                            mark = 1;
                                            isKatakana = 1;
                                            break;
                                        }
                                    } else if (table == 5) {
                                        if (strcmp(sKatakanaHalfVoiced[key], letter) == 0) {
                                            index = key;
                                            mark = 2;
                                            isKatakana = 1;
                                            break;
                                        }
                                    }
                                }
                            }
                            s32 canMark = 0;
                            if (self->cursor == 17) {
                                if (!isKatakana) {
                                    if (sHiraganaHasVoiced[index] == 1 && mark != 1) {
                                        canMark = 1;
                                    }
                                } else {
                                    if (sKatakanaHasVoiced[index] == 1 && mark != 1) {
                                        canMark = 1;
                                    }
                                }
                            } else if (self->cursor == 28) {
                                if (sKanaHasHalfVoiced[index] == 1 && mark != 2) {
                                    canMark = 1;
                                }
                            }
                            if (canMark) {
                                SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                                s32 textSize = 0;
                                for (s32 i = 0; i < self->textLength; i++) {
                                    textSize += self->charWidth[i];
                                }
                                self->text[textSize - 1] = 0;
                                self->text[textSize - 2] = 0;
                                if (!isKatakana) {
                                    if (self->cursor == 17) {
                                        strcat(self->text, sHiraganaVoiced[index]);
                                    } else if (self->cursor == 28) {
                                        strcat(self->text, sHiraganaHalfVoiced[index]);
                                    }
                                } else {
                                    if (self->cursor == 17) {
                                        strcat(self->text, sKatakanaVoiced[index]);
                                    } else if (self->cursor == 28) {
                                        strcat(self->text, sKatakanaHalfVoiced[index]);
                                    }
                                }
                                memset(self->shownText, 0, 0x20);
                                memcpy(self->shownText, self->text, 0x1F);
                                if (self->textLength < self->maxLength) {
                                    strcat(self->shownText, sKeyboardCursorMark);
                                }
                            } else {
                                SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                            }
                        } else {
                            SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                        }
                    } else {
                        SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                    }
                } else {
                    SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                }
                break;
            case 2:
                if (self->textLength < self->maxLength) {
                    if (FontMgr_CountChars(gFontMgr, sLatin[self->cursor], 2) != 0) {
                        SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                        strcat(self->text, sLatin[self->cursor]);
                        u8 first = sLatin[self->cursor][0];
                        /* the first byte of a Shift-JIS letter with 2 bytes */
                        if ((first >= 0x81 && first <= 0x9F) || (first >= 0xE0 && first <= 0xEF)) {
                            self->lastIsWide = 1;
                            self->charWidth[self->textLength] = 2;
                        } else {
                            self->lastIsWide = 0;
                            self->charWidth[self->textLength] = 1;
                        }
                        self->textLength++;
                        memset(self->shownText, 0, 0x20);
                        memcpy(self->shownText, self->text, 0x1F);
                        if (self->textLength < self->maxLength) {
                            strcat(self->shownText, sKeyboardCursorMark);
                        }
                    } else {
                        SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                    }
                } else {
                    SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                }
                break;
            case 3:
                if (self->textLength < self->maxLength) {
                    s32 count = self->latinOnly ? FontMgr_CountChars(gFontMgr, sLatinSigns[self->cursor], 2)
                                                : FontMgr_CountChars(gFontMgr, sSigns[self->cursor], 2);
                    if (count != 0) {
                        SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                        if (self->latinOnly) {
                            strcat(self->text, sLatinSigns[self->cursor]);
                        } else {
                            strcat(self->text, sSigns[self->cursor]);
                        }
                        u8 first = self->latinOnly ? sLatinSigns[self->cursor][0] : sSigns[self->cursor][0];
                        /* the first byte of a Shift-JIS letter with 2 bytes */
                        if ((first >= 0x81 && first <= 0x9F) || (first >= 0xE0 && first <= 0xEF)) {
                            self->lastIsWide = 1;
                            self->charWidth[self->textLength] = 2;
                        } else {
                            self->lastIsWide = 0;
                            self->charWidth[self->textLength] = 1;
                        }
                        self->textLength++;
                        memset(self->shownText, 0, 0x20);
                        memcpy(self->shownText, self->text, 0x1F);
                        if (self->textLength < self->maxLength) {
                            strcat(self->shownText, sKeyboardCursorMark);
                        }
                    } else {
                        SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                    }
                } else {
                    SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                }
                break;
            }
        }
        break;
    }
    CKeyboardWindow_SetKeyState(self, self->cursor, 0);
    return self->cursor;
}
}
#pragma cplusplus reset
