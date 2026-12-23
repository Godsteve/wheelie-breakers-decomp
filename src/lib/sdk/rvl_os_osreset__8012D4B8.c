/* lib/sdk/rvl_os_osreset__8012D4B8.c: OSReturnToSetting. Belongs to lib/sdk/rvl_os_osreset.c, kept apart because its declarations differ from its neighbours'. */
/* 8012D4B8 size 0xBC proven: string OSReturnToSetting(): You can't specify %d */
#include "wb/sdk.h"

void OSReturnToDataManager(void);
void OSReturnToMenu(void);
void __OSHotResetForError(void);
/* wb-flags: -ipa file -use_lmw_stmw off -inline auto,level=8 -fp_contract off -Cpp_exceptions off */
/* source: libs/petari/src/RVL_SDK/os/OSReset.c (branch VERSION == RMGK01) */
/* The strings of all functions stand in one table, so the functions in front, which are not part of this file, are here as static copies. */
void OSReport(const char *format, ...);
void OSPanic(const char *file, int line, const char *format, ...);
void __OSReturnToMenu(u8 menuMode);
extern s32 __OSInNandBoot;
extern s32 __OSInReboot;

s32 __OSInitSTM(void);
void __OSHotReset(void);
#define OS_SETTING_CALENDAR 1u
#define OS_SETTING_DISPLAY 2u
#define OS_SETTING_SOUND 3u
#define OS_SETTING_PARENTAL 4u
#define OS_SETTING_INTERNET 5u
#define OS_SETTING_WC24 6u
#define OS_SETTING_UPDATE 7u

#define OS_SYSLAUNCH_URL_CALENDAR "Calendar/Calendar_index.html"
#define OS_SYSLAUNCH_URL_DISPLAY "Display/Display_index.html"
#define OS_SYSLAUNCH_URL_SOUND "Sound/Sound_index.html"
#define OS_SYSLAUNCH_URL_PARENTAL "Parental_Control/Parental_Control_index.html"
#define OS_SYSLAUNCH_URL_INTERNET "Internet/Internet_index.html"
#define OS_SYSLAUNCH_URL_WC24 "WiiConnect24/Wiiconnect24_index.html"
#define OS_SYSLAUNCH_URL_UPDATE "Update/Update_index.html"


void __OSReturnToMenul(u32 menuMode, const char *url, ...);

/* force_export: functions of OSReset.c that come first; kept so that their texts stand first in the string pool. Not needed once the file is whole. */
__declspec(force_export) static void __OSHotResetForError(void) {
    if (__OSInNandBoot || __OSInReboot) {
        __OSInitSTM();
    }

    __OSHotReset();
    OSPanic("OSReset.c", 0x3D3, "__OSHotReset(): Falied to reset system.\n");
}

__declspec(force_export) static void OSReturnToMenu(void) {
    __OSReturnToMenu(0);
    OSPanic("OSReset.c", 0x348, "OSReturnToMenu(): Falied to boot system menu.\n");
}

__declspec(force_export) static void OSReturnToDataManager(void) {
    __OSReturnToMenu(1);
    OSPanic("OSReset.c", 858, "OSReturnToDataManager(): Falied to boot system menu.\n");
}

/* Leaves the game and opens one page of the Wii settings, such as calendar, screen or internet. */
void OSReturnToSetting(u8 setting) {
    char* url;

    /* each page has its own address inside the settings program */
    switch (setting) {
    case OS_SETTING_CALENDAR: {
        url = OS_SYSLAUNCH_URL_CALENDAR;
        break;
    }
    case OS_SETTING_DISPLAY: {
        url = OS_SYSLAUNCH_URL_DISPLAY;
        break;
    }
    case OS_SETTING_SOUND: {
        url = OS_SYSLAUNCH_URL_SOUND;
        break;
    }
    case OS_SETTING_PARENTAL: {
        url = OS_SYSLAUNCH_URL_PARENTAL;
        break;
    }
    case OS_SETTING_INTERNET: {
        url = OS_SYSLAUNCH_URL_INTERNET;
        break;
    }
    case OS_SETTING_WC24: {
        url = OS_SYSLAUNCH_URL_WC24;
        break;
    }
    case OS_SETTING_UPDATE: {
        url = OS_SYSLAUNCH_URL_UPDATE;
        break;
    }
    default: {
        OSReport("OSReturnToSetting(): You can't specify %d.  \n", setting);
        OSPanic("OSReset.c", 0x394, "");
        // NOT REACHED
    }
    }

    /* this is another function than __OSReturnToMenu; the name ends with an l */
    __OSReturnToMenul(1, url, NULL);
}
