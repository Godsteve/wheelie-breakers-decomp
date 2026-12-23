#include "types.h"
#include "m2c_macros.h"
/* Library range 0x80184000-0x80243400: WUD, Bluetooth, USB, KPAD, particle engine,
 * HOME menu, MIX/SYN/SEQ, sdy sound driver, WD/MP, and NW4R snd, ut, g3d.
 * Offsets come from the disassembly. unkXX arrays are gaps nobody has explained yet.
 * u8 u16 u32 s8 s16 s32 f32 f64 are defined elsewhere. Pointers are 4 bytes.
 * Struct sizes are proven only where the comment says so; else they end at the last known field. */
#ifndef DOCS_STRUCTS_LIBS_H
#define DOCS_STRUCTS_LIBS_H

typedef struct LibVec2 LibVec2;
typedef struct LibVec3 LibVec3;
typedef struct LibMtx34 LibMtx34;
typedef struct LibMtx44 LibMtx44;
typedef struct NwListNode NwListNode;
typedef struct NwLinkList NwLinkList;
typedef struct KPADObject KPADObject;
typedef struct KPADInside KPADInside;
typedef struct BpcCurveDef BpcCurveDef;
typedef struct BpcCurve BpcCurve;
typedef struct BpcDef BpcDef;
typedef struct BpcEmitter BpcEmitter;
typedef struct BpcVertex BpcVertex;
typedef struct BpcInstance BpcInstance;
typedef struct HBMRemoteSpkChan HBMRemoteSpkChan;
typedef struct HBMRemoteSpk HBMRemoteSpk;
typedef struct HBMController HBMController;
typedef struct HBMFrameController HBMFrameController;
typedef struct SYNVoice SYNVoice;
typedef struct SYNSynth SYNSynth;
typedef struct SdyCommand SdyCommand;
typedef struct SdyRequest SdyRequest;
typedef struct NwEnvGenerator NwEnvGenerator;
typedef struct NwLfo NwLfo;
typedef struct NwMoveValue NwMoveValue;
typedef struct NwChannel NwChannel;
typedef struct NwBasicSound NwBasicSound;
typedef struct NwSoundPlayer NwSoundPlayer;
typedef struct NwVoiceChannel NwVoiceChannel;
typedef struct NwVoice NwVoice;
typedef struct NwAxManager NwAxManager;
typedef struct NwSoundThread NwSoundThread;
typedef struct NwSound3DListener NwSound3DListener;
typedef struct NwSoundArchivePlayer NwSoundArchivePlayer;
typedef struct NwStrmTrack NwStrmTrack;
typedef struct NwStrmPlayer NwStrmPlayer;
typedef struct NwFontInfo NwFontInfo;
typedef struct NwColor NwColor;
typedef struct NwTextWriter NwTextWriter;
typedef struct NwResMdlData NwResMdlData;
typedef struct NwResMatData NwResMatData;
typedef struct NwG3dObj NwG3dObj;
typedef struct NwAnmObjRes NwAnmObjRes;
typedef struct NwAnmObjNode NwAnmObjNode;
typedef struct NwScnObj NwScnObj;
typedef struct NwScnGroup NwScnGroup;
typedef struct NwCameraData NwCameraData;
typedef struct NwFogData NwFogData;
typedef struct NwLightObj NwLightObj;
typedef struct NwLightSetData NwLightSetData;
typedef struct NwLightSetting NwLightSetting;
typedef struct NwScnRoot NwScnRoot;
typedef struct NwScnMdlSimple NwScnMdlSimple;
typedef struct NwScnMdl NwScnMdl;
typedef struct NwScnLOD NwScnLOD;

/* ---------- shared small types ---------- */

struct LibVec2 { /* size 0x8 */
    /* 0x000 */ f32 x;
    /* 0x004 */ f32 y;
};

struct LibVec3 { /* size 0xC */
    /* 0x000 */ f32 x;
    /* 0x004 */ f32 y;
    /* 0x008 */ f32 z;
};

struct LibMtx34 { /* size 0x30 */
    /* 0x000 */ f32 m[3][4];
};

struct LibMtx44 { /* size 0x40 */
    /* 0x000 */ f32 m[4][4];
};

/* intrusive list link of nw4r ut LinkList */
struct NwListNode { /* size 0x8 */
    /* 0x000 */ NwListNode *next;
    /* 0x004 */ NwListNode *prev;
};

/* nw4r ut LinkListImpl; an empty list points at its own node */
struct NwLinkList { /* size 0xC */
    /* 0x000 */ s32 count;
    /* 0x004 */ NwListNode node;
};

/* ---------- RVL_SDK KPAD (80309818, one per channel) ---------- */

/* one infrared point */
struct KPADObject { /* size 0xC */
    /* 0x000 */ u8 unk0[0xC];
};

/* stride 0x538, 4 channels */
struct KPADInside { /* size 0x538 */
    /* 0x000 */ u32 hold;
    /* 0x004 */ u32 trig;
    /* 0x008 */ u32 release;
    /* 0x00C */ LibVec3 acc;
    /* 0x018 */ u8 unk18[0x3C];
    /* 0x054 */ LibVec2 acc_vertical;
    /* 0x05C */ u8 unk5C[0x4];
    /* 0x060 */ s32 ex_status;
    /* 0x064 */ u8 unk64[0x38];
    /* 0x09C */ f32 acc_play_radius;
    /* 0x0A0 */ f32 acc_play_sensitivity;
    /* 0x0A4 */ u8 unkA4[0x4];
    /* 0x0A8 */ LibVec2 acc_horizon;
    /* 0x0B0 */ LibVec2 dpd_horizon;
    /* 0x0B8 */ u8 unkB8[0xC];
    /* 0x0C4 */ KPADObject kpobj[4];
    /* 0x0F4 */ KPADObject kpobj2[4]; /* length 4 assumed from kpobj */
    /* 0x124 */ u8 unk124[0x380];
    /* 0x4A4 */ LibVec3 hard_acc;
    /* 0x4B0 */ u8 unk4B0[0x8];
    /* 0x4B8 */ LibVec2 acc_horizon_vec;
    /* 0x4C0 */ u8 unk4C0[0xC];
    /* 0x4CC */ u16 repeat_count; /* width likely */
    /* 0x4CE */ u8 unk4CE[0x2];
    /* 0x4D0 */ u16 repeat_delay;
    /* 0x4D2 */ u16 repeat_pulse;
    /* 0x4D4 */ u8 unk4D4[0x4];
    /* 0x4D8 */ void *callback;
    /* 0x4DC */ u8 unk4DC[0x42];
    /* 0x51E */ u8 flags51E[6]; /* boolean options, 0x520 is set and cleared by 801B6C44 / 801B6C28 */
    /* 0x524 */ u8 unk524[0x14];
};

/* ---------- particle engine (Bpc) ---------- */

/* key-frame curve in the effect file */
struct BpcCurveDef { /* size 0x80 */
    /* 0x000 */ s32 type;
    /* 0x004 */ u8 unk4[0x58];
    /* 0x05C */ s32 key_count;
    /* 0x060 */ void *keys;
    /* 0x064 */ u8 unk64[0x1C];
};

/* running curve */
struct BpcCurve { /* size 0x60 */
    /* 0x000 */ u8 unk0[0x40];
    /* 0x040 */ f32 value[4]; /* 1 to 4 components in use */
    /* 0x050 */ u8 unk50[0x4];
    /* 0x054 */ s32 life; /* copied from the instance */
    /* 0x058 */ u8 unk58[0x8];
};

/* effect definition node */
struct BpcDef { /* size 0x7E0 */
    /* 0x000 */ s32 type;
    /* 0x004 */ u32 flags;
    /* 0x008 */ u8 unk8[0xC];
    /* 0x014 */ BpcDef *next;
    /* 0x018 */ BpcDef *child;
    /* 0x01C */ u8 unk1C[0x64];
    /* 0x080 */ BpcCurveDef position;
    /* 0x100 */ BpcCurveDef rotation;
    /* 0x180 */ BpcCurveDef scale;
    /* 0x200 */ LibVec3 gravity;
    /* 0x20C */ u8 unk20C[0x4];
    /* 0x210 */ s32 life;
    /* 0x214 */ s32 life_random; /* times a random number, added to life */
    /* 0x218 */ u8 unk218[0x8];
    /* 0x220 */ BpcCurveDef alpha;
    /* 0x2A0 */ u8 unk2A0[0x20];
    /* 0x2C0 */ BpcCurveDef corners[4];
    /* 0x4C0 */ BpcCurveDef colours[4]; /* only the first is used with flag 0x200000 */
    /* 0x6C0 */ BpcCurveDef uv0;
    /* 0x740 */ BpcCurveDef uv1;
    /* 0x7C0 */ BpcDef *next_free;
    /* 0x7C4 */ u8 unk7C4[0x1C];
};

struct BpcEmitter { /* size 0x40 */
    /* 0x000 */ s32 type;
    /* 0x004 */ u32 flags;
    /* 0x008 */ u8 unk8[0x8];
    /* 0x010 */ s32 cycles_left;
    /* 0x014 */ s32 emitted;
    /* 0x018 */ f32 delay;
    /* 0x01C */ u8 unk1C[0x4];
    /* 0x020 */ BpcDef *def;
    /* 0x024 */ u8 unk24[0x4];
    /* 0x028 */ f32 timer;
    /* 0x02C */ BpcEmitter *next;
    /* 0x030 */ u8 unk30[0x10];
};

/* quad corner; stride proven by the initialiser */
struct BpcVertex { /* size 0x24 */
    /* 0x000 */ LibVec3 position; /* likely */
    /* 0x00C */ LibVec3 normal; /* starts as 0, 0, 1 */
    /* 0x018 */ u8 unk18[0xC];
};

/* particle layout; effects and groups reuse 0x208 and later for draw data */
struct BpcInstance { /* size 0x700 */
    /* 0x000 */ s32 type; /* index into the destroy table 803B5E38 */
    /* 0x004 */ u32 flags; /* 0x4000 finished, 0x8000 frees its emitters */
    /* 0x008 */ u8 unk8[0x8];
    /* 0x010 */ BpcInstance *parent;
    /* 0x014 */ BpcInstance *next;
    /* 0x018 */ BpcInstance *child;
    /* 0x01C */ u8 unk1C[0x4];
    /* 0x020 */ LibMtx44 parent_mtx;
    /* 0x060 */ LibMtx44 world_mtx;
    /* 0x0A0 */ BpcCurve position;
    /* 0x100 */ BpcCurve rotation;
    /* 0x160 */ BpcCurve scale;
    /* 0x1C0 */ LibVec3 vec1C0;
    /* 0x1CC */ u8 unk1CC[0x4];
    /* 0x1D0 */ LibVec3 offset; /* added to the translation of world_mtx */
    /* 0x1DC */ u8 unk1DC[0x4];
    /* 0x1E0 */ BpcDef *def;
    /* 0x1E4 */ s32 life;
    /* 0x1E8 */ s32 age;
    /* 0x1EC */ LibVec3 parent_scale;
    /* 0x1F8 */ u8 unk1F8[0x8];
    /* 0x200 */ BpcEmitter *emitters;
    /* 0x204 */ u8 unk204[0x4];
    /* 0x208 */ s32 vertex_stride; /* 0x24 */
    /* 0x20C */ u8 unk20C[0x14];
    /* 0x220 */ BpcCurve alpha; /* definition flag 0x40 */
    /* 0x280 */ BpcCurve corners[4];
    /* 0x400 */ BpcCurve colours[4];
    /* 0x580 */ BpcCurve uv0;
    /* 0x5E0 */ BpcCurve uv1;
    /* 0x640 */ BpcVertex vertices[4];
    /* 0x6D0 */ u8 unk6D0[0x10];
    /* 0x6E0 */ BpcInstance *next_free;
    /* 0x6E4 */ u8 unk6E4[0x1C];
};

/* ---------- HOME button menu ---------- */

/* speaker stream of one remote */
struct HBMRemoteSpkChan { /* size 0x68 */
    /* 0x000 */ u8 alarm[0x30]; /* OSAlarm */
    /* 0x030 */ u8 encoder[0x20]; /* WENC state */
    /* 0x050 */ void *pcm;
    /* 0x054 */ s32 length;
    /* 0x058 */ s32 id;
    /* 0x05C */ u8 active;
    /* 0x05D */ u8 volume;
    /* 0x05E */ u16 count;
    /* 0x060 */ u8 unk60[0x2];
    /* 0x062 */ u8 ready;
    /* 0x063 */ u8 unk63[0x5];
};

struct HBMRemoteSpk { /* size 0x1A0 */
    /* 0x000 */ HBMRemoteSpkChan chan[4];
};

struct HBMController { /* size 0x48 */
    /* 0x000 */ s32 chan;
    /* 0x004 */ s32 volume;
    /* 0x008 */ LibVec2 pos;
    /* 0x010 */ u32 trig;
    /* 0x014 */ u32 hold;
    /* 0x018 */ u32 release;
    /* 0x01C */ u8 motor;
    /* 0x01D */ u8 unk1D[0x3];
    /* 0x020 */ HBMRemoteSpk *speaker;
    /* 0x024 */ void *old_connect_cb;
    /* 0x028 */ void *old_ext_cb;
    /* 0x02C */ u8 unk2C[0x14];
    /* 0x040 */ u8 flags[5];
    /* 0x045 */ u8 unk45[0x3];
};

struct HBMFrameController { /* size 0x28 */
    /* 0x000 */ void *vtable;
    /* 0x004 */ f32 max_frame;
    /* 0x008 */ f32 min_frame;
    /* 0x00C */ f32 frame;
    /* 0x010 */ f32 delta;
    /* 0x014 */ s32 state;
    /* 0x018 */ s32 anm_type;
    /* 0x01C */ u8 unk1C[0x4];
    /* 0x020 */ void *group;
    /* 0x024 */ void *anm;
};

/* ---------- SYN ---------- */

/* size proven by the voice array stride */
struct SYNVoice { /* size 0x4C */
    /* 0x000 */ u8 unk0[0x4C];
};

struct SYNSynth { /* size 0x454 */
    /* 0x000 */ u8 unk0[0xFC];
    /* 0x0FC */ u8 input[0x300];
    /* 0x3FC */ u8 *input_pos;
    /* 0x400 */ u32 input_count;
    /* 0x404 */ u32 voice_count;
    /* 0x408 */ SYNVoice voices[1]; /* count at +0x404 */
};

/* ---------- sdy sound driver ---------- */

/* slot of the 0x20-entry command ring */
struct SdyCommand { /* size 0x144 */
    /* 0x000 */ s32 cmd; /* 0 empty, 4 stop */
    /* 0x004 */ s32 handle;
    /* 0x008 */ u8 player_no;
    /* 0x009 */ u8 unk9[0x3];
    /* 0x00C */ u32 sound_id;
    /* 0x010 */ s32 arg;
    /* 0x014 */ f32 volume;
    /* 0x018 */ u8 byte18;
    /* 0x019 */ u8 unk19[0xFF];
    /* 0x118 */ LibVec3 position;
    /* 0x124 */ u8 unk124[0x18];
    /* 0x13C */ s32 arg13C;
    /* 0x140 */ u8 byte140;
    /* 0x141 */ u8 unk141[0x3];
};

/* 0x100 slots at 803697C8 */
struct SdyRequest { /* size 0x50 */
    /* 0x000 */ s32 cmd;
    /* 0x004 */ s32 handle;
    /* 0x008 */ u32 sound_id;
    /* 0x00C */ u8 player_no;
    /* 0x00D */ u8 state; /* 1 new, 2 started, 3 and 4 playing, 5 failed */
    /* 0x00E */ u8 unkE[0x2];
    /* 0x010 */ s32 arg;
    /* 0x014 */ f32 volume;
    /* 0x018 */ u8 byte18;
    /* 0x019 */ u8 unk19[0x3];
    /* 0x01C */ void *sound; /* nw4r snd SoundHandle */
    /* 0x020 */ struct NwSound3DActor *actor;
    /* 0x024 */ LibVec3 position;
    /* 0x030 */ LibVec3 vec30;
    /* 0x03C */ LibVec3 vec3C;
    /* 0x048 */ u32 flags;
    /* 0x04C */ u8 unk4C[0x4];
};

/* ---------- nw4r snd ---------- */

struct NwEnvGenerator { /* size 0x18 */
    /* 0x000 */ s32 status;
    /* 0x004 */ f32 value;
    /* 0x008 */ f32 decay;
    /* 0x00C */ f32 release;
    /* 0x010 */ f32 attack;
    /* 0x014 */ u8 sustain;
    /* 0x015 */ u8 unk15[0x1];
    /* 0x016 */ u16 hold;
};

struct NwLfo { /* size 0x18 */
    /* 0x000 */ f32 depth;
    /* 0x004 */ f32 speed;
    /* 0x008 */ s32 delay;
    /* 0x00C */ u8 range;
    /* 0x00D */ u8 unkD[0x3];
    /* 0x010 */ s32 counter;
    /* 0x014 */ f32 phase;
};

/* value that moves to a target over a time */
struct NwMoveValue { /* size 0x10 */
    /* 0x000 */ f32 origin;
    /* 0x004 */ f32 target;
    /* 0x008 */ s32 frame;
    /* 0x00C */ s32 counter;
};

struct NwChannel { /* size 0xF4 */
    /* 0x000 */ NwEnvGenerator env;
    /* 0x018 */ u8 unk18[0x4];
    /* 0x01C */ NwLfo lfo;
    /* 0x034 */ u8 unk34[0x1];
    /* 0x035 */ u8 pause;
    /* 0x036 */ u8 active;
    /* 0x037 */ u8 unk37[0x69];
    /* 0x0A0 */ f32 sweep_pitch;
    /* 0x0A4 */ s32 sweep_length;
    /* 0x0A8 */ s32 sweep_counter;
    /* 0x0AC */ u8 unkAC[0x20];
    /* 0x0CC */ s32 length;
    /* 0x0D0 */ u8 unkD0[0xC];
    /* 0x0DC */ void *callback;
    /* 0x0E0 */ void *callback_arg;
    /* 0x0E4 */ u8 unkE4[0x8];
    /* 0x0EC */ struct NwVoice *voice;
    /* 0x0F0 */ NwChannel *next;
};

/* vtable 802A2E60 */
struct NwBasicSound { /* size 0x100 */
    /* 0x000 */ void *vtable;
    /* 0x004 */ void *player_heap;
    /* 0x008 */ void *general_handle;
    /* 0x00C */ void *temp_handle;
    /* 0x010 */ struct NwSoundPlayer *player;
    /* 0x014 */ void *actor;
    /* 0x018 */ void *external_player;
    /* 0x01C */ u8 unk1C[0x3C];
    /* 0x058 */ NwMoveValue fade_volume;
    /* 0x068 */ u8 unk68[0x10];
    /* 0x078 */ u8 flags[4];
    /* 0x07C */ s32 pause_state;
    /* 0x080 */ u8 unk80[0x4];
    /* 0x084 */ s32 auto_stop_counter;
    /* 0x088 */ u8 unk88[0x4];
    /* 0x08C */ u8 priority;
    /* 0x08D */ u8 voice_out_count;
    /* 0x08E */ u8 unk8E[0x2];
    /* 0x090 */ u32 id; /* -1 when unset */
    /* 0x094 */ NwMoveValue ext_volume;
    /* 0x0A4 */ f32 init_volume;
    /* 0x0A8 */ f32 pitch;
    /* 0x0AC */ u8 unkAC[0x18];
    /* 0x0C4 */ f32 fx_send[3];
    /* 0x0D0 */ u8 unkD0[0x18];
    /* 0x0E8 */ NwListNode player_link;
    /* 0x0F0 */ NwListNode priority_link;
    /* 0x0F8 */ NwListNode ext_player_link;
};

/* size proven by the array stride */
struct NwSoundPlayer { /* size 0x5C */
    /* 0x000 */ NwLinkList sound_list;
    /* 0x00C */ NwLinkList priority_list;
    /* 0x018 */ NwLinkList heap_list;
    /* 0x024 */ s32 playable_count;
    /* 0x028 */ s32 playable_limit;
    /* 0x02C */ f32 volume;
    /* 0x030 */ u8 unk30[0xC];
    /* 0x03C */ f32 fx_send[3];
    /* 0x048 */ u8 unk48[0x14];
};

struct NwVoiceChannel { /* size 0x10 */
    /* 0x000 */ void *ax_voice[4];
};

/* vtable 802A34BC, size proven by the manager's allocation */
struct NwVoice { /* size 0x11C */
    /* 0x000 */ NwListNode link;
    /* 0x008 */ void *vtable;
    /* 0x00C */ NwVoiceChannel channels[2];
    /* 0x02C */ u8 unk2C[0x60];
    /* 0x08C */ s32 channel_count;
    /* 0x090 */ s32 voice_out_count;
    /* 0x094 */ void *callback;
    /* 0x098 */ void *callback_arg;
    /* 0x09C */ u8 active;
    /* 0x09D */ u8 start;
    /* 0x09E */ u8 started;
    /* 0x09F */ u8 pause;
    /* 0x0A0 */ u8 unkA0[0x2];
    /* 0x0A2 */ u8 dirty;
    /* 0x0A3 */ u8 remote_filter;
    /* 0x0A4 */ s32 priority;
    /* 0x0A8 */ f32 pan;
    /* 0x0AC */ f32 surround_pan;
    /* 0x0B0 */ u8 unkB0[0x4];
    /* 0x0B4 */ s32 output_line_flag;
    /* 0x0B8 */ u8 unkB8[0x44];
    /* 0x0FC */ f32 pitch;
    /* 0x100 */ f32 ve_volume;
    /* 0x104 */ u8 unk104[0x8];
    /* 0x10C */ s32 pan_mode;
    /* 0x110 */ s32 pan_curve;
    /* 0x114 */ NwListNode manager_link;
};

struct NwAxManager { /* size 0xF0 */
    /* 0x000 */ u8 unk0[0x4];
    /* 0x004 */ void *zero_buffer; /* 0x100 bytes at 80377A00 */
    /* 0x008 */ NwLinkList callback_list;
    /* 0x014 */ void *old_ax_callback;
    /* 0x018 */ u8 initialized;
    /* 0x019 */ u8 unk19[0x3];
    /* 0x01C */ NwMoveValue output_volume;
    /* 0x02C */ u8 unk2C[0x88];
    /* 0x0B4 */ NwLinkList fx_list[3];
    /* 0x0D8 */ void *old_aux_callback[3];
    /* 0x0E4 */ void *old_aux_context[3];
};

struct NwSoundThread { /* size 0x398 */
    /* 0x000 */ u8 unk0[0x320];
    /* 0x320 */ u8 msg_queue[0x20]; /* OSMessageQueue */
    /* 0x340 */ u8 unk340[0x14];
    /* 0x354 */ u8 mutex[0x18]; /* OSMutex */
    /* 0x36C */ NwListNode ax_callback_node;
    /* 0x374 */ u8 unk374[0x4];
    /* 0x378 */ NwLinkList player_list;
    /* 0x384 */ NwLinkList player_callback_list;
    /* 0x390 */ u8 unk390[0x4];
    /* 0x394 */ u8 created;
    /* 0x395 */ u8 unk395[0x3];
};

struct NwSound3DListener { /* size 0x54 */
    /* 0x000 */ LibMtx34 mtx;
    /* 0x030 */ LibVec3 position;
    /* 0x03C */ LibVec3 velocity;
    /* 0x048 */ f32 interior_size;
    /* 0x04C */ f32 max_volume_distance;
    /* 0x050 */ f32 unit_distance;
};

/* vtable 802A3340 */
struct NwSoundArchivePlayer { /* size 0x44 */
    /* 0x000 */ u8 unk0[0x10];
    /* 0x010 */ void *archive;
    /* 0x014 */ void *group_table;
    /* 0x018 */ void *external_file_callback;
    /* 0x01C */ u8 unk1C[0x1C];
    /* 0x038 */ s32 player_count;
    /* 0x03C */ NwSoundPlayer *players;
    /* 0x040 */ u8 unk40[0x4];
};

struct NwStrmTrack { /* size 0x38 */
    /* 0x000 */ u8 unk0[0x38];
};

/* vtable 802A33E8 */
struct NwStrmPlayer { /* size 0xBAC */
    /* 0x000 */ u8 unk0[0x11C];
    /* 0x11C */ u8 flags[10];
    /* 0x126 */ u8 unk126[0x702];
    /* 0x828 */ s32 channel_count;
    /* 0x82C */ u8 unk82C[0x348];
    /* 0xB74 */ NwStrmTrack tracks[1]; /* number of tracks not worked out */
};

/* ---------- nw4r ut ---------- */

/* FINF block of a BRFNT file */
struct NwFontInfo { /* size 0x18 */
    /* 0x000 */ u8 font_type;
    /* 0x001 */ s8 linefeed;
    /* 0x002 */ u16 alter_char_index;
    /* 0x004 */ s8 left;
    /* 0x005 */ u8 glyph_width;
    /* 0x006 */ s8 char_width;
    /* 0x007 */ u8 encoding;
    /* 0x008 */ void *glyph;
    /* 0x00C */ void *width;
    /* 0x010 */ void *map;
    /* 0x014 */ u8 height;
    /* 0x015 */ u8 width_max;
    /* 0x016 */ u8 ascent;
    /* 0x017 */ u8 unk17[0x1];
};

struct NwColor { /* size 0x4 */
    /* 0x000 */ u8 r;
    /* 0x001 */ u8 g;
    /* 0x002 */ u8 b;
    /* 0x003 */ u8 a;
};

/* CharWriter up to 0x4C, TextWriterBase after it */
struct NwTextWriter { /* size 0x64 */
    /* 0x000 */ NwColor map_min;
    /* 0x004 */ NwColor map_max;
    /* 0x008 */ NwColor vertex_colours[4];
    /* 0x018 */ NwColor text_start;
    /* 0x01C */ NwColor text_end;
    /* 0x020 */ s32 gradation;
    /* 0x024 */ LibVec2 scale;
    /* 0x02C */ LibVec3 cursor;
    /* 0x038 */ u8 unk38[0xB];
    /* 0x043 */ u8 fixed_width_on;
    /* 0x044 */ f32 fixed_width;
    /* 0x048 */ void *font;
    /* 0x04C */ f32 width_limit;
    /* 0x050 */ f32 char_space;
    /* 0x054 */ f32 line_space;
    /* 0x058 */ s32 tab_width; /* starts as 4 */
    /* 0x05C */ u32 draw_flags;
    /* 0x060 */ void *tag_processor;
};

/* ---------- nw4r g3d file data (offsets are self-relative) ---------- */

struct NwResMdlData { /* size 0x3C */
    /* 0x000 */ u8 unk0[0x10];
    /* 0x010 */ s32 ofs_bytecode;
    /* 0x014 */ s32 ofs_node;
    /* 0x018 */ s32 ofs_pos;
    /* 0x01C */ s32 ofs_nrm;
    /* 0x020 */ s32 ofs_clr;
    /* 0x024 */ s32 ofs_texcoord;
    /* 0x028 */ u8 unk28[0x4];
    /* 0x02C */ s32 ofs_furpos;
    /* 0x030 */ s32 ofs_mat;
    /* 0x034 */ u8 unk34[0x4];
    /* 0x038 */ s32 ofs_shp;
};

struct NwResMatData { /* size 0x40 */
    /* 0x000 */ u8 unk0[0x4];
    /* 0x004 */ s32 ofs_parent;
    /* 0x008 */ s32 ofs_name;
    /* 0x00C */ u8 unkC[0x8];
    /* 0x014 */ u8 genmode[8];
    /* 0x01C */ u8 misc[0xC];
    /* 0x028 */ s32 ofs_tev;
    /* 0x02C */ s32 ofs_texpltt_info;
    /* 0x030 */ u32 texpltt_count;
    /* 0x034 */ s32 ofs_fur;
    /* 0x038 */ u8 unk38[0x4];
    /* 0x03C */ s32 ofs_dl;
};

/* ---------- nw4r g3d scene ---------- */

/* vtable 802A4048 */
struct NwG3dObj { /* size 0xC */
    /* 0x000 */ void *vtable;
    /* 0x004 */ struct NwScnObj *parent;
    /* 0x008 */ void *heap;
};

/* common start of every AnmObj...Res */
struct NwAnmObjRes { /* size 0x30 */
    /* 0x000 */ NwG3dObj base;
    /* 0x00C */ u32 flags;
    /* 0x010 */ s32 binding_count;
    /* 0x014 */ u16 *bindings; /* top two bits set means not bound */
    /* 0x018 */ f32 frame;
    /* 0x01C */ f32 update_rate;
    /* 0x020 */ f32 start_frame;
    /* 0x024 */ f32 end_frame;
    /* 0x028 */ void *play_policy; /* entry of 803B1E28 */
    /* 0x02C */ void *resource;
};

/* AnmObj...Node, Override and Blend */
struct NwAnmObjNode { /* size 0x24 */
    /* 0x000 */ NwG3dObj base;
    /* 0x00C */ u32 flags;
    /* 0x010 */ s32 binding_count;
    /* 0x014 */ u16 *bindings;
    /* 0x018 */ s32 child_count;
    /* 0x01C */ void *children;
    /* 0x020 */ f32 *weights; /* Chr Blend only */
};

/* vtable 802A4120 */
struct NwScnObj { /* size 0xDC */
    /* 0x000 */ NwG3dObj base;
    /* 0x00C */ LibMtx34 mtx[3]; /* local, world, view */
    /* 0x09C */ f32 bounds[2][6]; /* boxes, local then world */
    /* 0x0CC */ u32 flags; /* 0x80000000 local matrix is identity */
    /* 0x0D0 */ u8 priority_opa;
    /* 0x0D1 */ u8 priority_xlu;
    /* 0x0D2 */ u8 unkD2[0x2];
    /* 0x0D4 */ void *callback;
    /* 0x0D8 */ u8 callback_timing; /* width likely */
    /* 0x0D9 */ u8 unkD9[0x1];
    /* 0x0DA */ u16 callback_task_mask;
};

/* vtable 802A40E0 */
struct NwScnGroup { /* size 0xE8 */
    /* 0x000 */ NwScnObj base;
    /* 0x0DC */ NwScnObj * *children;
    /* 0x0E0 */ u32 capacity;
    /* 0x0E4 */ u32 count;
};

/* size proven by the ScnRoot array stride */
struct NwCameraData { /* size 0x10C */
    /* 0x000 */ LibMtx34 camera_mtx;
    /* 0x030 */ LibMtx44 projection;
    /* 0x070 */ u32 flags;
    /* 0x074 */ LibVec3 position;
    /* 0x080 */ LibVec3 up;
    /* 0x08C */ LibVec3 target;
    /* 0x098 */ u8 unk98[0x10];
    /* 0x0A8 */ s32 projection_type; /* GX: 0 perspective, 1 ortho */
    /* 0x0AC */ f32 fovy;
    /* 0x0B0 */ f32 aspect;
    /* 0x0B4 */ f32 near_z;
    /* 0x0B8 */ f32 far_z;
    /* 0x0BC */ f32 top;
    /* 0x0C0 */ f32 bottom;
    /* 0x0C4 */ f32 left;
    /* 0x0C8 */ f32 right;
    /* 0x0CC */ LibVec2 tex_scale;
    /* 0x0D4 */ LibVec2 tex_trans;
    /* 0x0DC */ LibVec2 viewport_origin;
    /* 0x0E4 */ LibVec2 viewport_size;
    /* 0x0EC */ f32 viewport_near;
    /* 0x0F0 */ f32 viewport_far;
    /* 0x0F4 */ u32 scissor[4]; /* x, y, width, height */
    /* 0x104 */ s32 scissor_offset_x;
    /* 0x108 */ s32 scissor_offset_y;
};

/* size proven by the ScnRoot array stride */
struct NwFogData { /* size 0x30 */
    /* 0x000 */ s32 type;
    /* 0x004 */ f32 start_z;
    /* 0x008 */ f32 end_z;
    /* 0x00C */ f32 near_z;
    /* 0x010 */ f32 far_z;
    /* 0x014 */ NwColor colour;
    /* 0x018 */ u8 range_adj_on;
    /* 0x019 */ u8 unk19[0x1];
    /* 0x01A */ u16 range_adj_centre;
    /* 0x01C */ u16 range_adj_table[10];
};

struct NwLightObj { /* size 0x44 */
    /* 0x000 */ u32 flags;
    /* 0x004 */ u8 gx_light[0x40]; /* GXLightObj */
};

struct NwLightSetData { /* size 0xC */
    /* 0x000 */ s8 light_idx[8];
    /* 0x008 */ s8 amb_light_idx;
    /* 0x009 */ u8 unk9[0x3];
};

struct NwLightSetting { /* size 0x10 */
    /* 0x000 */ u16 light_count;
    /* 0x002 */ u16 light_set_count;
    /* 0x004 */ NwLightObj *lights;
    /* 0x008 */ NwColor *amb_lights;
    /* 0x00C */ NwLightSetData *light_sets;
};

/* vtable 802A4188, child array follows */
struct NwScnRoot { /* size 0x288C */
    /* 0x000 */ NwScnGroup base;
    /* 0x0E8 */ void *gather; /* G3DScnObjGather */
    /* 0x0EC */ u32 draw_mode_opa;
    /* 0x0F0 */ u32 draw_mode_xlu;
    /* 0x0F4 */ s32 current_camera;
    /* 0x0F8 */ NwCameraData cameras[32];
    /* 0x2278 */ NwFogData fogs[32];
    /* 0x2878 */ NwLightSetting light_setting;
    /* 0x2888 */ void *anm_scn;
};

/* vtable 802A41F0 */
struct NwScnMdlSimple { /* size 0x138 */
    /* 0x000 */ NwScnObj base;
    /* 0x0DC */ LibVec3 scale; /* ScnLeaf member */
    /* 0x0E8 */ NwResMdlData *res_mdl;
    /* 0x0EC */ void *world_mtx_array;
    /* 0x0F0 */ void *mtx_flags;
    /* 0x0F4 */ void *view_pos_mtx;
    /* 0x0F8 */ void *view_nrm_mtx;
    /* 0x0FC */ void *view_tex_mtx;
    /* 0x100 */ u8 view_count;
    /* 0x101 */ u8 current_view;
    /* 0x102 */ u16 matrix_count;
    /* 0x104 */ u8 unk104[0x4];
    /* 0x108 */ void *bytecode_nodetree;
    /* 0x10C */ void *bytecode_nodemix;
    /* 0x110 */ void *bytecode_drawopa; /* set when present, else flag 0x20000000 */
    /* 0x114 */ void *bytecode_drawxlu; /* set when present, else flag 0x40000000 */
    /* 0x118 */ u8 unk118[0xC];
    /* 0x124 */ void *anm_chr;
    /* 0x128 */ void *anm_vis;
    /* 0x12C */ void *anm_mat_clr;
    /* 0x130 */ void *anm_tex_pat;
    /* 0x134 */ void *anm_tex_srt;
};

/* vtable 802A4238 */
struct NwScnMdl { /* size 0x144 */
    /* 0x000 */ NwScnMdlSimple base;
    /* 0x138 */ void *anm_shp;
    /* 0x13C */ u32 buffer_flags;
    /* 0x140 */ u32 *mat_buffer_flags;
};

/* vtable 802A4280, child array follows */
struct NwScnLOD { /* size 0xF4 */
    /* 0x000 */ NwScnGroup base;
    /* 0x0E8 */ void *lod_func;
    /* 0x0EC */ s32 current;
    /* 0x0F0 */ s32 view;
};

#endif
