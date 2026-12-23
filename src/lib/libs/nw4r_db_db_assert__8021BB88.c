/* lib/libs/nw4r_db_db_assert__8021BB88.c: Warning__Q24nw4r2dbFPCciPCce. Belongs to lib/libs/nw4r_db_db_assert.c, kept apart because its declarations differ from its neighbours'. */
/* 8021BB88 size 0x19C proven: string %s:%d Warning: */
#include "wb/libs.h"

/* wb-flags: -inline auto -ipa file -fp_contract off -use_lmw_stmw off */
#pragma cplusplus on
#include "types.h"

typedef struct {
    char gpr;
    char fpr;
    char *input_arg_area;
    char *reg_save_area;
} va_list[1];
#define va_start(list, last) ((void)last, __builtin_va_info(&list))
#define va_end(list) ((void)0)

typedef u32 OSTick;
typedef s64 OSTime;
struct OSContext;
struct OSAlarm { /* size 0x30 */
    /* 0x00 */ u8 unk00[8];
    /* 0x08 */ OSTime fire;
    /* 0x10 */ u8 unk10[8];
    /* 0x18 */ OSTime period;
    /* 0x20 */ OSTime start;
    /* 0x28 */ void *userData;
};
typedef void (*OSAlarmHandler)(OSAlarm *alarm, OSContext *context);

extern "C" {
void OSReport(const char *format, ...);
void OSVReport(const char *format, va_list args);
void OSCreateAlarm(OSAlarm *alarm);
void OSCancelAlarm(OSAlarm *alarm);
void OSSetAlarm(OSAlarm *alarm, OSTime delay, OSAlarmHandler handler);
}

namespace nw4r {
namespace db {
namespace detail {

struct ConsoleHead { /* size 0x2C */
    /* 0x00 */ u8 *textBuffer;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ u16 priority;
    /* 0x0A */ u16 attributes;
    /* 0x0C */ u16 printTop;
    /* 0x0E */ u16 printX;
    /* 0x10 */ u16 printTopUsed;
    /* 0x12 */ u16 ringTop;
    /* 0x14 */ s32 ringTopLineCount;
    /* 0x18 */ s32 viewTopLine;
    /* 0x1C */ s16 viewX;
    /* 0x1E */ s16 viewY;
    /* 0x20 */ u16 viewLines;
    /* 0x22 */ bool isVisible;
    /* 0x24 */ void *writer;
    /* 0x28 */ ConsoleHead *next;
};

}
typedef detail::ConsoleHead *ConsoleHandle;

void Console_Printf(ConsoleHandle console, const char *format, ...);
s32 Console_GetTotalLines(ConsoleHandle console);
/* prints nothing in this version of the library */
inline void Console_VPrintf(ConsoleHandle console, const char *format, va_list args) {}

inline u16 Console_GetViewHeight(ConsoleHandle console) { return console->viewLines; }
inline s32 Console_ShowLatestLine(ConsoleHandle console) {
    s32 line = Console_GetTotalLines(console) - Console_GetViewHeight(console);
    if (line < 0) {
        line = 0;
    }
    console->viewTopLine = line;
    return line;
}
inline bool Console_SetVisible(ConsoleHandle console, bool isVisible) {
    bool before = console->isVisible;
    console->isVisible = isVisible;
    return before;
}

extern "C" ConsoleHandle nw4r_db_sConsoleHandle; /* sAssertionConsole */
extern OSTick sWarningTime;
extern bool sDispWarningAuto;
void WarningAlarmFunc_(OSAlarm *alarm, OSContext *context);

static OSAlarm &GetWarningAlarm() {
    static bool isInitialized = false;
    static OSAlarm alarm;

    if (!isInitialized) {
        OSCreateAlarm(&alarm);
        isInitialized = true;
    }
    return alarm;
}

static void Assertion_ShowConsole(OSTick time) {
    if (nw4r_db_sConsoleHandle != NULL) {
        OSAlarm &alarm = GetWarningAlarm();

        OSCancelAlarm(&alarm);
        Console_SetVisible(nw4r_db_sConsoleHandle, true);
        if (time != 0) {
            OSSetAlarm(&alarm, time, WarningAlarmFunc_);
        }
    }
}

static inline void VWarning(const char *file, int line, const char *format, va_list args) {
    if (nw4r_db_sConsoleHandle != NULL) {
        Console_Printf(nw4r_db_sConsoleHandle, "%s:%d Warning:", file, line);
        Console_VPrintf(nw4r_db_sConsoleHandle, format, args);
        Console_Printf(nw4r_db_sConsoleHandle, "\n");
        Console_ShowLatestLine(nw4r_db_sConsoleHandle);
        if (sDispWarningAuto) {
            Assertion_ShowConsole(sWarningTime);
        }
    } else {
        OSReport("%s:%d Warning:", file, line);
        OSVReport(format, args);
        OSReport("\n");
    }
}

/* Prints a warning with file name and line number. It goes to the debug console on the screen, or to the debug
 * output when there is no console. */
void Warning(const char *file, int line, const char *format, ...) {
    va_list args;
    va_start(args, format);
    VWarning(file, line, format, args);
    va_end(args);
}

}
}

#pragma cplusplus reset
