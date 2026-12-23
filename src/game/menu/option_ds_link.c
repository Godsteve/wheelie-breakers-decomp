/* game/menu/option_ds_link.c  0x80106DF0-0x80106E88. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *DsLink_Alloc(u32 size);
void DsLink_EventCallback(s32 event, void *info);
void DsLink_SendDoneCallback(void);
void *Memory_AllocAlignedMEM2(u32 size, u32 align);
extern DsLink *gDsLink;

/* 80106DF0 size 0x8 tested: first callback in the MP parameter table lbl_80274C00 | live: called by MP_InitWork at the start of the link with the size F800 and its result is used as work memory */
/* Memory function for the link to the Nintendo DS: takes a block from the second Wii memory (MEM2), aligned to
 * 32 bytes. */
void *DsLink_Alloc(u32 size) {
    return Memory_AllocAlignedMEM2(size, 0x20);
}

/* 80106DF8 size 0x78 tested: MP event 3/4/5 to link state 3/2/4, stored at table +f4 | live: called by hand with event 4 and a number: link state 2 and the number (DS id) in +4, the menu then sent its data; event 3: state 4. MP_D */
/* Called by the DS link library when something happens; turns it into the new state of the link. Event 4 (a DS
 * has connected) gives state 2, event 5 state 3 and event 3 state 4. info points to the details of the event. */
void DsLink_EventCallback(s32 event, void *info) {
    switch (event) {
    /* connected; the fifth word of the details is the id of the DS */
    case 4:
        if (gDsLink != NULL) {
            gDsLink->state = 2;
            gDsLink->unk4 = ((s32 *)info)[4];
        }
        break;
    case 5:
        if (gDsLink != NULL) {
            gDsLink->state = 3;
        }
        break;
    case 3:
        if (gDsLink != NULL) {
            gDsLink->state = 4;
        }
        break;
    }
}

/* 80106E70 size 0x18 tested: callback of the MP send, state 6 | live: called by the MP thread after the data were sent: state 6, the menu shows "You have connected successfully to the Nintendo DS." */
#define gDsLink (*(s32 * *)&gDsLink)
void DsLink_SendDoneCallback(void) {
    if ((s32 *) gDsLink != NULL) {
        *gDsLink = 6;
    }
}
#undef gDsLink
