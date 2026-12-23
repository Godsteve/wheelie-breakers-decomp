/* game/race1/race_stage_part11.c  0x80053E54-0x800542C4. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

u8 *RaceResource_GetStageArea(void *self, s32 *size);
void Stage_ParseStageArea(Stage *self, void *res);
s32 atoi(const char *str);

/* 80053E54 size 0x470 proven: parser for StageArea.txt */
/* reads the text list of the areas that are visible from each area: "area:list A/list B" per line */
void Stage_ParseStageArea(Stage *self, void *res) {
    s32 i;
    s32 j;
    s32 size;
    char text[256];
    char *p;
    char *end;
    s32 length;
    s32 inList;
    s32 area;
    s32 count;
    s32 second;

    for (i = 0; i < 30; i++) {
        for (j = 0; j < 30; j++) {
            self->visibleListA[i][j] = -1;
            self->visibleListB[i][j] = -1;
        }
    }
    p = (char *)RaceResource_GetStageArea(res, &size);
    end = p + size;
    inList = 0;
    length = 0;
    for (; p < end; p++) {
        if (!inList) {
            if (*p == ':') {
                text[length] = 0;
                area = atoi(text) - 1;
                inList = 1;
                count = 0;
                length = 0;
                second = 0;
            } else if (*p == '\r' || *p == '\n') {
                length = 0;
            } else {
                text[length] = *p;
                length++;
            }
        } else {
            if (*p == ',' || *p == '/' || *p == '\r' || *p == '\n') {
                text[length] = 0;
                if (!second) {
                    self->visibleListA[area][count] = atoi(text) - 1;
                } else {
                    self->visibleListB[area][count] = atoi(text) - 1;
                }
                length = 0;
                count++;
                if (*p == '/') {
                    second = 1;
                    count = 0;
                }
            } else {
                text[length] = *p;
                length++;
            }
            if (*p == '\r' || *p == '\n') {
                inList = 0;
                length = 0;
            }
        }
    }
}
