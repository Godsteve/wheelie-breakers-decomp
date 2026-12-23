extern s32 gDsLinkRequest;
extern u8 gDsLinkThreadStack[0x1000];
void *DsLink_ThreadMain(void *arg);
s32 OSCreateThread(void *thread, void *(*func)(void *), void *arg, void *stackTop, u32 stackSize, s32 priority, u16 attr);
s32 OSResumeThread(void *thread);

/* Starts the thread for the DS link with no open request. The stack grows downwards, so its end address is
 * given; 16 is the priority of the thread. */
void DsLink_StartThread(DsLink *self) {
    gDsLinkRequest = 0;
    OSCreateThread(self->thread, DsLink_ThreadMain, NULL, gDsLinkThreadStack + sizeof(gDsLinkThreadStack), sizeof(gDsLinkThreadStack), 16, 1);
    OSResumeThread(self->thread);
}
