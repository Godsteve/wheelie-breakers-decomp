/* game/engine/system_motion__80025B2C.c: g3d_IsDerivedFrom. Belongs to game/engine/system_motion.c, kept apart because its declarations differ from its neighbours'. */
/* 80025B2C size 0x1C likely: compares type name objects | live: ran only where expected */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
struct TypeObj {
    const void *name;
    TypeObj() {}
    TypeObj(const TypeObj &other) : name(other.name) {}
    TypeObj(const void *n) : name(n) {}
    const void *GetTypeID() const { return name; }
};
struct TypeName { u32 length; char text[8]; };
extern const TypeName TYPE_NAME__Q34nw4r3g3d6G3dObj;
static inline bool operator==(TypeObj a, TypeObj b) { return a.name == b.name; }

/* Returns true only when type is the G3dObj type itself. It is the last step of the type test of the g3d
 * library. */
bool g3d_IsDerivedFrom(const void *self, const TypeObj *type) {
    return type->name == &TYPE_NAME__Q34nw4r3g3d6G3dObj;
}
}
#pragma cplusplus reset
