/* lib/libs/rvl_sdk_homebuttonmenulib_hbmaxsound__801C6664/HBMAxSound.cpp. Whole file, kept in src_hand/units/HBMAxSound.cpp */
/* wb-unit: 801C6664 801C7054 */
/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -i include */
/* wb-raw: the compiler puts the name of this file into the names of the functions in the unnamed namespace,
   so it has to be called HBMAxSound.cpp and is compiled as it is */

/* Sound of the Home Button menu.
 *
 * Every sound of the menu is a short MIDI file that is played with one set of instruments. All files lie
 * in an archive the game loads for the menu. The menu brings its own small MIDI player (the HBMSEQ, HBMSYN
 * and HBMMIX functions), so it works no matter which sound library the game uses.
 *
 * The player has to be fed once per audio frame. That is too much work for the audio interrupt, so the
 * interrupt only sends a message and a thread of its own does the rest. */
#include "types.h"

typedef void (*AXCallback)(void);
typedef void *OSMessage;

struct OSThread { /* size 0x318 */
    u32 data[0xC6];
};
struct OSMessageQueue { /* size 0x20 */
    u32 data[8];
};
struct ARCHandle { /* size 0x1C */
    u32 data[7];
};
struct ARCFileInfo { /* size 0xC */
    ARCHandle *handle;
    u32 offset;
    u32 length;
};

struct MIDISequence { /* size 0x2E1C, all that the player remembers about one playing file */
    u32 data[0xB87];
};

extern "C" {
void AIInit(u8 *stack);
int AICheckInit(void);
void AXInit(void);
AXCallback AXRegisterCallback(AXCallback callback);

int ARCInitHandle(void *archive, ARCHandle *handle);
int ARCOpen(ARCHandle *handle, const char *path, ARCFileInfo *info);
void *ARCGetStartAddrInMem(ARCFileInfo *info);

void OSInitMessageQueue(OSMessageQueue *queue, OSMessage *buffer, int count);
int OSSendMessage(OSMessageQueue *queue, OSMessage message, int flags);
int OSJamMessage(OSMessageQueue *queue, OSMessage message, int flags);
int OSReceiveMessage(OSMessageQueue *queue, OSMessage *message, int flags);
int OSCreateThread(OSThread *thread, void *(*function)(void *), void *argument, void *stackTop, u32 stackSize,
                   int priority, u16 attributes);
int OSJoinThread(OSThread *thread, void **result);
int OSResumeThread(OSThread *thread);

void HBMMIXInit(void);
void HBMMIXQuit(void);
void HBMMIXUpdateSettings(void);
void HBMSYNInit(void);
void HBMSYNQuit(void);
void HBMSYNRunAudioFrame(void);
void HBMSEQInit(void);
void HBMSEQQuit(void);
void HBMSEQRunAudioFrame(void);
void HBMSEQAddSequence(MIDISequence *sequence, void *midi, void *instruments, void *samples, void *unused);
void HBMSEQRemoveSequence(MIDISequence *sequence);
void HBMSEQSetState(MIDISequence *sequence, u32 state);
u32 HBMSEQGetState(MIDISequence *sequence);
void HBMSEQSetVolume(MIDISequence *sequence, int decibelTenths);

double log10(double x);
}

enum { SEQUENCE_STOPPED = 0, SEQUENCE_RUNNING = 1 };
enum { MESSAGE_NO_WAIT = 0, MESSAGE_WAIT = 1 };

/* messages for the thread */
#define MESSAGE_AUDIO_FRAME ((OSMessage)1)
#define MESSAGE_QUIT ((OSMessage)8)

/* The sound that is heard when the pointer moves over something. These can follow each other quickly,
   so they have players of their own and cannot cut off the more important sounds. */
#define CASE_FOCUS_SOUND \
    case 4:              \
    case 23:             \
    case 25

#define PLAYER_COUNT 4
#define FOCUS_PLAYER_COUNT 3
#define LOWEST_VOLUME -904          /* in tenths of a decibel */
#define HIGHEST_VOLUME 60

struct Player { /* size 0x2E2C */
    /* 0x0000 */ MIDISequence sequence;
    /* 0x2E1C */ bool used;
    /* 0x2E20 */ Player *next;
    /* 0x2E24 */ Player *previous;
    /* 0x2E28 */ int sound;
};

/* players that are at work, the oldest first */
struct PlayerList {
    Player *first;
    Player *last;
};

/* The start of the memory the game provides. What is left behind it is the stack of the thread. */
struct SoundWork { /* size 0x14700 */
    /* 0x00000 */ Player players[PLAYER_COUNT];
    /* 0x0B8B0 */ Player focusPlayers[FOCUS_PLAYER_COUNT];
    /* 0x14334 */ PlayerList list;
    /* 0x1433C */ PlayerList focusList;
    /* 0x14344 */ u32 unk14344;
    /* 0x14348 */ AXCallback gameCallback;      /* the game's own audio callback, called after the one of this file */
    /* 0x1434C */ ARCHandle archive;
    /* 0x14368 */ OSThread thread;
    /* 0x14680 */ OSMessageQueue queue;
    /* 0x146A0 */ OSMessage messages[4];
    /* 0x146B0 */ u8 *stack;
    /* 0x146B4 */ void *instruments;
    /* 0x146B8 */ void *samples;
    /* 0x146BC */ u8 unk146BC[0x44];
};
#define STACK_SIZE 0x4000                       /* the least that has to be left */

/* the files in the archive: the instruments, the samples they are made of, and the sounds */
static const char instrumentsName[] = "wt\\HomeButtonSe.wt";
static const char samplesName[] = "wt\\HomeButtonSe.pcm";

static const char *soundNames[] = {
    "midi\\00_home_button.mid",
    "midi\\01_return_app.mid",
    "midi\\02_goto_menu.mid",
    "midi\\03_reset_app.mid",
    "midi\\04_focus.mid",
    "midi\\05_select.mid",
    "midi\\06_cancel.mid",
    "midi\\07_open_controller.mid",
    "midi\\08_close_controller.mid",
    "midi\\09_volume_plus.mid",
    "midi\\10_volume_minus.mid",
    "midi\\11_volume_plus_limit.mid",
    "midi\\12_volume_minus_limit.mid",
    "midi\\13_nothing_done.mid",
    "midi\\14_vibe_on.mid",
    "midi\\15_vibe_off.mid",
    "midi\\16_start_connect_window.mid",
    "midi\\17_connected1.mid",
    "midi\\18_connected2.mid",
    "midi\\19_connected3.mid",
    "midi\\20_connected4.mid",
    "midi\\21_end_connect_window.mid",
    "midi\\22_manual_open.mid",
    "midi\\23_manual_focus.mid",
    "midi\\24_manual_select.mid",
    "midi\\25_manual_scroll.mid",
    "midi\\26_manual_cancel.mid",
    "midi\\27_manual_return_app.mid",
};

extern SoundWork *HBMAxSound_work;              /* NULL while the menu has no sound */

namespace homebutton {
void StopAllSeq();
}

namespace {

/* Returns the list that a sound belongs to while it is playing. */
inline PlayerList *GetList(int sound) {
    switch (sound) {
    CASE_FOCUS_SOUND:
        return &HBMAxSound_work->focusList;
    default:
        return &HBMAxSound_work->list;
    }
}

inline void AppendToList(PlayerList *list, Player *player) {
    if (list->last == NULL) {
        list->first = player;
        list->last = player;
        player->next = NULL;
        player->previous = NULL;
    } else {
        list->last->next = player;
        player->previous = list->last;
        player->next = NULL;
        list->last = player;
    }
}

inline void RemoveFromList(PlayerList *list, Player *player) {
    if (player->previous == NULL) {
        list->first = player->next;
    } else {
        player->previous->next = player->next;
    }
    if (player->next == NULL) {
        list->last = player->previous;
    } else {
        player->next->previous = player->previous;
    }
    player->next = NULL;
    player->previous = NULL;
}

/* Ends the sound of a player and makes the player free again. */
inline void StopPlayer(Player *player) {
    PlayerList *list = GetList(player->sound);

    HBMSEQSetState(&player->sequence, SEQUENCE_STOPPED);
    HBMSEQRemoveSequence(&player->sequence);
    player->used = false;
    RemoveFromList(list, player);
}

/* Finds a player for a new sound. If all of them are busy, the one that started first has to stop. */
Player *GetFreePlayer(int sound) {
    Player *players;
    int count;
    Player *player;

    switch (sound) {
    CASE_FOCUS_SOUND:
        count = FOCUS_PLAYER_COUNT;
        players = HBMAxSound_work->focusPlayers;
        break;
    default:
        count = PLAYER_COUNT;
        players = HBMAxSound_work->players;
        break;
    }
    player = NULL;
    for (int i = 0; i < count; i++) {
        if (!players[i].used) {
            player = &players[i];
            player->used = true;
            break;
        }
    }
    if (player == NULL) {
        player = GetList(sound)->first;
        StopPlayer(player);
        player->used = true;
    }
    return player;
}

/* Called by the audio interrupt when the next frame of sound is due. */
void AudioFrameCallback() {
    if (HBMAxSound_work != NULL) {
        OSSendMessage(&HBMAxSound_work->queue, MESSAGE_AUDIO_FRAME, MESSAGE_NO_WAIT);
        if (HBMAxSound_work->gameCallback != NULL) {
            HBMAxSound_work->gameCallback();
        }
    }
}

/* Frees the players of a list whose sound has come to its end. */
inline void StopFinishedPlayers(PlayerList *list) {
    Player *player = list->first;

    while (player != NULL) {
        Player *next = player->next;

        if (player->used && HBMSEQGetState(&player->sequence) == SEQUENCE_STOPPED) {
            StopPlayer(player);
        }
        player = next;
    }
}

/* The sound thread: computes one frame of sound for each message until it is told to quit. */
void *AudioSoundThreadProc(void *argument) {
    OSMessage message = NULL;

    while (true) {
        OSReceiveMessage(&HBMAxSound_work->queue, &message, MESSAGE_WAIT);
        if (message == MESSAGE_AUDIO_FRAME) {
            HBMSEQRunAudioFrame();
            HBMSYNRunAudioFrame();
            HBMMIXUpdateSettings();
            if (HBMAxSound_work != NULL) {
                StopFinishedPlayers(&HBMAxSound_work->list);
                StopFinishedPlayers(&HBMAxSound_work->focusList);
            }
        } else if (message == MESSAGE_QUIT) {
            break;
        }
    }
    return NULL;
}

/* Returns the address of a file in the archive, or NULL if there is no such file. */
inline void *FindFile(ARCHandle *archive, const char *path) {
    ARCFileInfo info;

    if (ARCOpen(archive, path, &info)) {
        return ARCGetStartAddrInMem(&info);
    }
    return NULL;
}

} // namespace

namespace homebutton {

/* Starts a sound; the numbers are those of soundNames. */
void PlaySeq(int sound) {
    void *midi = FindFile(&HBMAxSound_work->archive, soundNames[sound]);

    if (midi != NULL) {
        Player *player = GetFreePlayer(sound);

        HBMSEQAddSequence(&player->sequence, midi, HBMAxSound_work->instruments, HBMAxSound_work->samples, NULL);
        HBMSEQSetState(&player->sequence, SEQUENCE_RUNNING);
        player->sound = sound;
        AppendToList(GetList(sound), player);
    }
}

/* Sets everything up in the memory the game provides and starts the thread. If something is missing
   the menu simply stays silent. */
void InitAxSound(const void *archive, void *memory, unsigned long size) {
    SoundWork *work = (SoundWork *)memory;

    if (size < sizeof(SoundWork) + STACK_SIZE) {
        return;
    }
    /* the game may not have started the audio hardware yet */
    if (!AICheckInit()) {
        AIInit(NULL);
        AXInit();
    }
    HBMMIXInit();
    HBMSYNInit();
    HBMSEQInit();

    for (int i = 0; i < PLAYER_COUNT; i++) {
        work->players[i].used = false;
        work->players[i].next = NULL;
        work->players[i].previous = NULL;
    }
    for (int i = 0; i < FOCUS_PLAYER_COUNT; i++) {
        work->focusPlayers[i].used = false;
        work->focusPlayers[i].next = NULL;
        work->focusPlayers[i].previous = NULL;
    }
    work->instruments = NULL;
    work->samples = NULL;
    work->stack = (u8 *)memory + sizeof(SoundWork);
    work->list.first = NULL;
    work->list.last = NULL;
    work->focusList.first = NULL;
    work->focusList.last = NULL;

    if (!ARCInitHandle((void *)archive, &work->archive)) {
        return;
    }
    ARCFileInfo instruments;
    if (!ARCOpen(&work->archive, instrumentsName, &instruments)) {
        return;
    }
    work->instruments = ARCGetStartAddrInMem(&instruments);
    ARCFileInfo samples;
    if (!ARCOpen(&work->archive, samplesName, &samples)) {
        return;
    }
    work->samples = ARCGetStartAddrInMem(&samples);

    OSInitMessageQueue(&work->queue, work->messages, 4);
    /* a stack grows downwards, so the thread gets its end */
    if (!OSCreateThread(&work->thread, AudioSoundThreadProc, NULL, work->stack + size - sizeof(SoundWork),
                        size - sizeof(SoundWork), 4, 0)) {
        return;
    }
    HBMAxSound_work = work;
    OSResumeThread(&work->thread);
    work->gameCallback = AXRegisterCallback(AudioFrameCallback);
}

/* Stops all sounds and the thread and gives the audio callback back to the game. */
void ShutdownAxSound() {
    if (HBMAxSound_work != NULL) {
        StopAllSeq();
        AXRegisterCallback(HBMAxSound_work->gameCallback);
        OSJamMessage(&HBMAxSound_work->queue, MESSAGE_QUIT, MESSAGE_WAIT);
        OSJoinThread(&HBMAxSound_work->thread, NULL);
        HBMSEQQuit();
        HBMSYNQuit();
        HBMMIXQuit();
        HBMAxSound_work = NULL;
    }
}

/* Called once per frame by the menu; the thread does all the work, so there is nothing left to do here. */
void AxSoundMain() {}

/* Ends all sounds at once. */
void StopAllSeq() {
    if (HBMAxSound_work != NULL) {
        for (int i = 0; i < PLAYER_COUNT; i++) {
            Player *player = &HBMAxSound_work->players[i];
            if (player->used) {
                StopPlayer(player);
            }
        }
        for (int i = 0; i < FOCUS_PLAYER_COUNT; i++) {
            Player *player = &HBMAxSound_work->focusPlayers[i];
            if (player->used) {
                StopPlayer(player);
            }
        }
    }
}

/* the logarithm in single precision */
inline f32 Log10(f32 x) { return (f32)log10(x); }

/* 1.0 is 0 decibels, and a tenth of the volume is 20 decibels less. */
inline int ToDecibelTenths(f32 volume) {
    if (volume <= 0.0f) {
        return LOWEST_VOLUME;
    }
    return 10.0f * (20.0f * Log10(volume));
}

/* Sets the volume of all sounds, 0.0 (silent) to 1.0. The player wants tenths of a decibel. */
void SetVolumeAllSeq(f32 volume) {
    if (HBMAxSound_work != NULL) {
        int decibelTenths = ToDecibelTenths(volume);

        if (decibelTenths > HIGHEST_VOLUME) {
            decibelTenths = HIGHEST_VOLUME;
        }
        if (decibelTenths < LOWEST_VOLUME) {
            decibelTenths = LOWEST_VOLUME;
        }
        for (int i = 0; i < PLAYER_COUNT; i++) {
            Player *player = &HBMAxSound_work->players[i];
            if (player->used) {
                HBMSEQSetVolume(&player->sequence, decibelTenths);
            }
        }
        for (int i = 0; i < FOCUS_PLAYER_COUNT; i++) {
            Player *player = &HBMAxSound_work->focusPlayers[i];
            if (player->used) {
                HBMSEQSetVolume(&player->sequence, decibelTenths);
            }
        }
    }
}

} // namespace homebutton
