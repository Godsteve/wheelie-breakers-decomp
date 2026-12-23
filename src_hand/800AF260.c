typedef struct AITestCondition {
    u8 group;      /* 0x0 which racers are looked at */
    u8 number;     /* 0x1 distance or count in the group; 8 or more: all */
    u8 test;       /* 0x2 index in sAIConditionTests */
    u8 kind;       /* 0x3 */
    u16 comparator; /* 0x4 */
    u16 value;     /* 0x6 */
    u16 unk8;
} AITestCondition;

typedef struct AITargets {
    void *racers[8]; /* 0x00 */
    s32 count;       /* 0x20 */
    s32 needed;      /* 0x24 how many must pass; negative: only the racer itself may pass */
} AITargets;

/* collects the racers a condition looks at; targets[] is in race order, unk48 is the own place */
s32 AIPriority_SelectTargets(AIPriority *self, AITargets *out, const AITestCondition *condition) {
    s32 i;
    s32 count;
    s32 place;

    switch (condition->group) {
    case 0:
        place = self->unk48 - condition->number;
        if (place < 0) {
            break;
        }
        out->racers[0] = self->targets[place];
        out->count = 1;
        out->needed = 1;
        return 1;
    case 1:
        place = self->unk48 + condition->number;
        if (place >= self->targetCount) {
            break;
        }
        out->racers[0] = self->targets[place];
        out->count = 1;
        out->needed = 1;
        return 1;
    case 2:
        if (self->unk48 <= 0 && self->unk48 - condition->number < 0 && condition->number < 8) {
            break;
        }
        for (i = 0; i < self->unk48; i++) {
            out->racers[i] = self->targets[i];
        }
        out->count = i;
        out->needed = condition->number;
        if (out->needed >= 8) {
            out->needed = i;
        }
        return 1;
    case 3:
        if (self->unk48 >= self->targetCount - 1 && self->unk48 + condition->number >= self->targetCount && condition->number < 8) {
            break;
        }
        for (i = 0; i < self->targetCount - 1 - self->unk48; i++) {
            out->racers[i] = self->targets[self->unk48 + i + 1];
        }
        out->count = i;
        out->needed = condition->number;
        if (out->needed >= 8) {
            out->needed = i;
        }
        return 1;
    case 4:
        if (condition->number >= self->targetCount && condition->number < 8) {
            break;
        }
        count = 0;
        for (i = 0; i < self->targetCount; i++) {
            if (i != self->unk48) {
                out->racers[count] = self->targets[i];
                count++;
            }
        }
        out->count = count;
        out->needed = condition->number;
        if (out->needed >= 8) {
            out->needed = count;
        }
        return 1;
    case 5:
        if (condition->number > self->targetCount && condition->number < 8) {
            break;
        }
        for (i = 0; i < self->targetCount; i++) {
            out->racers[i] = self->targets[i];
        }
        out->count = self->targetCount;
        out->needed = condition->number;
        if (out->needed >= 8) {
            out->needed = self->targetCount;
        }
        return 1;
    case 6:
        out->racers[0] = self->targets[0];
        out->count = 1;
        out->needed = 1;
        return 1;
    case 7:
        count = 0;
        for (i = 0; i < self->targetCount; i++) {
            if (i != self->unk48) {
                out->racers[count] = self->targets[i];
                count++;
            }
        }
        out->count = count;
        out->needed = -1;
        return 1;
    }
    return 0;
}
