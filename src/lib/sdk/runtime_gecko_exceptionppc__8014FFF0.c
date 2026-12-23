/* lib/sdk/runtime_gecko_exceptionppc__8014FFF0.c: __unexpected. Belongs to lib/sdk/runtime_gecko_exceptionppc.c, kept apart because its declarations differ from its neighbours'. */
/* 8014FFF0 size 0x1B8 proven: string !bad_exception!! */
#include "wb/sdk.h"

/* wb-cc: GC/3.0a5 */
/* wb-flags: -inline auto,level=8 -fp_contract off -Cpp_exceptions on -str reuse,pool,readonly */
/* Metrowerks C++ runtime: exception handling for PowerPC (Gecko_ExceptionPPC.cp) */
#pragma cplusplus on

typedef struct { u8 action; u8 pad; u16 specs; s32 pcOffset; s32 catchInfoOffset; char *spec[1]; } EHSpecification;

typedef struct CatchInfo {
    void *location;       /* 0x00 */
    void *typeInfo;       /* 0x04 */
    void *dtor;           /* 0x08 */
    void *sublocation;    /* 0x0C */
    s32 pointerCopy;      /* 0x10 */
    void *stackPointer;   /* 0x14 */
} CatchInfo;

extern "C" {
void terminate(void);
void unexpected(void);
s8 __throw_catch_compare(const char *throwType, const char *catchType, s32 *offset);
void __unexpected(CatchInfo *caught);
}


namespace std {

class exception {
public:
    virtual ~exception() {}
    virtual const char *what() const { return "exception"; }
};

class bad_exception : public exception {
public:
    virtual ~bad_exception() {}
    virtual const char *what() const { return "bad_exception"; }
};

} // namespace std

/* is the thrown type in the exception specification? */
static inline s32 IsInSpecification(const char *throwType, EHSpecification *specification) {
    s32 i;
    s32 offset;

    for (i = 0; i < specification->specs; ++i) {
        if (__throw_catch_compare(throwType, specification->spec[i], &offset)) {
            return 1;
        }
    }
    return 0;
}

/* an exception that is not in the exception specification of a function was thrown: calls unexpected().
   What that throws may only leave when the specification allows it. */
void __unexpected(CatchInfo *caught) {
    EHSpecification *specification = (EHSpecification *)caught->stackPointer;

#pragma exception_magic /* the catch block may use its CatchInfo: __exception_magic */

    try {
        unexpected();
    } catch (...) {
        if (IsInSpecification((char *)((CatchInfo *)&__exception_magic)->typeInfo, specification)) {
            throw;
        }
        if (IsInSpecification("!bad_exception!!", specification)) {
            throw std::bad_exception();
        }
        if (IsInSpecification("!std::bad_exception!!", specification)) {
            throw std::bad_exception();
        }
    }
    terminate();
}

#pragma cplusplus reset
