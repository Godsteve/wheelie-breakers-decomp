/* game/menu/tune_dekki_recipe_list_part5.c  0x800D6798-0x800D6924. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CDeckView_IsDecideEnd(void *arg0);
void CDeckView_PlayDecide(void *arg0);
u8 CDekkiRecipeList_GetCursorCard(CDekkiRecipeList *self);
s16 CDekkiRecipeList_GetCursorIndex(CDekkiRecipeList *self);
s32 CDekkiRecipeList_GetCursorName(CDekkiRecipeList *self);
s32 CDekkiRecipeList_GetCursorRecipe(CDekkiRecipeList *self);
s32 CDekkiRecipeList_HasAllCards(CDekkiRecipeList *self);
s32 CDekkiRecipeList_IsCursorEmpty(CDekkiRecipeList *self);
void CDekkiRecipeList_IsDecideEnd(CDekkiRecipeList *self);
void CDekkiRecipeList_PlayDecide(CDekkiRecipeList *self);
void CDekkiRecipeList_SetDestinyCard(CDekkiRecipeList *self, s16 arg1);
s16 CScrollList_GetCursorIndex(CScrollList *self);
s32 CScrollList_GetCursorItem(CScrollList *self);

/* 800D6798 size 0x6C tested: card id under grid cursor or 0xff | live: returns 1, 43, 50 for card cursor 0, 3, 8 of the deck */
u8 CDekkiRecipeList_GetCursorCard(CDekkiRecipeList *self) {
    if ((CDeckRecipe *) self->recipes != NULL) {
        return (u8) self->recipes[CScrollList_GetCursorIndex((CScrollList *) self->list)].cards[(s8) self->cardCursorX];
    }
    return 0xFFU;
}

/* 800D6804 size 0x58 tested: pointer to record name or 0 | live: returns the recipe name; =0: dialog without name */
s32 CDekkiRecipeList_GetCursorName(CDekkiRecipeList *self) {
    if (CScrollList_GetCursorItem((CScrollList *) self->list) == 1) {
        return (s32) &self->recipes[CScrollList_GetCursorIndex((CScrollList *) self->list)];
    }
    return 0;
}

/* 800D685C size 0x2C proven: cursor item == 0 */
s32 CDekkiRecipeList_IsCursorEmpty(CDekkiRecipeList *self) {
    return CScrollList_GetCursorItem((CScrollList *) self->list) == 0;
}

/* 800D6888 size 0x28 proven: scroll list index */
#define CScrollList_GetCursorIndex ((s32 (*)(void *list))CScrollList_GetCursorIndex)
/* Returns the number of the recipe at the cursor, counted from the start of the list. */
s16 CDekkiRecipeList_GetCursorIndex(CDekkiRecipeList *self) {
    return CScrollList_GetCursorIndex(self->list);
}
#undef CScrollList_GetCursorIndex

/* 800D68B0 size 0x40 proven: array + index*0x7a */
s32 CDekkiRecipeList_GetCursorRecipe(CDekkiRecipeList *self) {
    return (s32) &self->recipes[CScrollList_GetCursorIndex((CScrollList *) self->list)];
}

/* 800D68F0 size 0x14 tested: live test: Repeated live: forced to 0 the game says 'You do not have all cards necessary for recipe.' The flag behind it is set only when fewer cards are owned than needed. | was CDekkiRecipeList_IsDe */
s32 CDekkiRecipeList_HasAllCards(CDekkiRecipeList *self) {
    return M2C_FIELD(self->deckView, u8 *, 0x33C1) == 0;
}

/* 800D6904 size 0x10 tested: live test: Code: the callers pass deck.destinyCard, and the value goes to CDeckView +33C2 (destinyCard), which marks the matching card. Its own field +320 focusCard should follow. | was CDekkiRecipeLi */
void CDekkiRecipeList_SetDestinyCard(CDekkiRecipeList *self, s16 arg1) {
    self->focusCard = arg1;
    M2C_FIELD(self->deckView, s16 *, 0x33C2) = arg1;
}

/* 800D6914 size 0x8 proven: deck view decide anim */
void CDekkiRecipeList_PlayDecide(CDekkiRecipeList *self) {
    CDeckView_PlayDecide(self->deckView);
}

/* 800D691C size 0x8 proven: deck view decide anim step */
void CDekkiRecipeList_IsDecideEnd(CDekkiRecipeList *self) {
    CDeckView_IsDecideEnd(self->deckView);
}
