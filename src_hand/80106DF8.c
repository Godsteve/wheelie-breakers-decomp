extern DsLink *gDsLink;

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
