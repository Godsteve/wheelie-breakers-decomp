/* game/menu/tune_dekki_select_main_cpu__800F6FEC.c: CDekkiSelectMainCpu_dtor. Belongs to game/menu/tune_dekki_select_main_cpu.c, kept apart because its declarations differ from its neighbours'. */
/* 800F6FEC size 0x74 proven: restores RTTI vtable lbl_80274300 */
#include "wb/menu.h"

#pragma cplusplus on
class DekkiSelectMainCpu {
public:
    virtual s32 isLoading();   /* slot 0x8 */
    virtual void f0C();
    virtual void f10();
    virtual void release();    /* slot 0x14 */
};

extern "C" {
extern void *__vt__CDekkiSelectMainCpu[];
void dtor_800C96C8(void *self, s32 destroy);
void __dl__FPv(void *p);

/* Destructor of the one player recipe select screen: calls its release function, then the destructor of the
 * base class. Frees the memory too if destroy is above 0. */
void *CDekkiSelectMainCpu_dtor(DekkiSelectMainCpu *self, s16 destroy) {
    if (self != NULL) {
        *(void **) self = __vt__CDekkiSelectMainCpu;
        self->release();
        dtor_800C96C8(self, 0);
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}
#pragma cplusplus reset
