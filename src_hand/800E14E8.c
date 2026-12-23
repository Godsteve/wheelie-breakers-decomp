typedef struct RemoteSaveView {
    /* 0x00 */ u8 unk0[0x5C];
    /* 0x5C */ Vec3f *cursorPos;
    /* 0x60 */ u8 unk60[0x48];
    /* 0xA8 */ CTextPaneSet *panes;
    /* 0xAC */ u8 unkAC;
    /* 0xAD */ u8 cursorVisible;
} RemoteSaveView;

/* Puts the cursor on one of the four Wii Remotes and shows or hides it. The place comes from text pane set 1 to
 * 4 of the layout. */
void CWiiRemoteSaveView_SetCursor(RemoteSaveView *self, u8 slot, u8 visible) {
    s32 panes[4] = {1, 2, 3, 4};

    self->cursorPos = &self->panes[panes[slot]].pos;
    self->cursorVisible = visible;
}
