void CStoryScriptTask_ScanScriptDir(CStoryScriptTask *self);
s32 DVDChangeDir(const char *dir);
void SoundManager_StopAll(void *manager);
char *strcpy(void *dst, const char *src);
extern void *gSoundManager;
extern char lbl_802563E4[];

/* First step of the story script task: changes to the script folder of the disc, lists the script files in it
 * and stops all sounds. */
s32 CStoryScriptTask_Init(CStoryScriptTask *self) {
    self->base.step = 0;
    DVDChangeDir(lbl_802563E4 + 0x16);
    /* The folder to list is the current one. */
    strcpy(self->dirName, lbl_802563E4 + 0x1E);
    self->unkCA8C = 0;
    CStoryScriptTask_ScanScriptDir(self);
    self->script = NULL;
    SoundManager_StopAll(gSoundManager);
    return 0;
}
