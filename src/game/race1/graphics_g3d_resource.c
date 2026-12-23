/* game/race1/graphics_g3d_resource.c  0x8005B2B0-0x8005B48C. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void G3dResource_GetResAnmChrByIndex(s32 *arg0);
void G3dResource_GetResAnmChrByName(s32 *arg0);
s32 G3dResource_GetResAnmChrNumEntries(s32 *arg0);
void G3dResource_GetResAnmClrByIndex(s32 *arg0);
void G3dResource_GetResAnmClrByName(s32 *arg0);
s32 G3dResource_GetResAnmClrNumEntries(s32 *arg0);
void G3dResource_GetResAnmScnByIndex(s32 *arg0);
void G3dResource_GetResAnmScnByName(s32 *arg0);
s32 G3dResource_GetResAnmScnNumEntries(s32 *arg0);
void G3dResource_GetResAnmShpByIndex(s32 *arg0);
void G3dResource_GetResAnmShpByName(s32 *arg0);
void G3dResource_GetResAnmTexPatByIndex(s32 *arg0);
void G3dResource_GetResAnmTexPatByName(s32 *arg0);
void G3dResource_GetResAnmTexSrtByIndex(s32 *arg0);
void G3dResource_GetResAnmTexSrtByName(s32 *arg0);
void G3dResource_GetResAnmVisByIndex(s32 *arg0);
void G3dResource_GetResAnmVisByName(s32 *arg0);
void G3dResource_GetResMdlByIndex(s32 *arg0);
void G3dResource_GetResMdlByName(s32 *arg0);
s32 G3dResource_GetResMdlNumEntries(s32 *arg0);
void G3dResource_GetResTexByIndex(s32 *arg0);
void G3dResource_GetResTexByName(s32 *arg0);
s32 G3dResource_GetResTexNumEntries(s32 *arg0);
s32 G3dResource_IsValid(s32 *arg0);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
s32 GetResAnmScnNumEntries__Q34nw4r3g3d7ResFileCFv(s32 *arg0);
M2C_UNK GetResTex__Q34nw4r3g3d7ResFileCFi(s32);
void __dl__FPv(s32 arg0);
s32 nw4r_g3d_ResFile_GetResAnmChrNumEntries(s32 *arg0);
M2C_UNK nw4r_g3d_ResFile_GetResAnmChr_idx(s32);
M2C_UNK nw4r_g3d_ResFile_GetResAnmChr_str(s32);
s32 nw4r_g3d_ResFile_GetResAnmClrNumEntries(s32 *arg0);
M2C_UNK nw4r_g3d_ResFile_GetResAnmClr_idx(s32);
M2C_UNK nw4r_g3d_ResFile_GetResAnmClr_str(s32);
M2C_UNK nw4r_g3d_ResFile_GetResAnmScn_idx(s32);
M2C_UNK nw4r_g3d_ResFile_GetResAnmScn_str(s32);
M2C_UNK nw4r_g3d_ResFile_GetResAnmShp_idx(s32);
M2C_UNK nw4r_g3d_ResFile_GetResAnmShp_str(s32);
M2C_UNK nw4r_g3d_ResFile_GetResAnmTexPat_idx(s32);
M2C_UNK nw4r_g3d_ResFile_GetResAnmTexPat_str(s32);
M2C_UNK nw4r_g3d_ResFile_GetResAnmTexSrt_idx(s32);
M2C_UNK nw4r_g3d_ResFile_GetResAnmTexSrt_str(s32);
M2C_UNK nw4r_g3d_ResFile_GetResAnmVis_idx(s32);
M2C_UNK nw4r_g3d_ResFile_GetResAnmVis_str(s32);
s32 nw4r_g3d_ResFile_GetResMdlNumEntries(s32 *arg0);
M2C_UNK nw4r_g3d_ResFile_GetResMdl_idx(s32);
M2C_UNK nw4r_g3d_ResFile_GetResMdl_str(s32);
s32 nw4r_g3d_ResFile_GetResTexNumEntries(s32 *arg0);
M2C_UNK nw4r_g3d_ResFile_GetResTex_str(s32);

/* 8005B2B0 size 0xA8 proven: builds a ResFile, assert from g3d_resfile_ac.h */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, s32 line, const char *msg, ...);
void *operator_new(u32 size, s32 fill);
extern const char lbl_80268310[];
extern const char lbl_80268338[];

typedef struct ResFile {
    void *data;
} ResFile;

void Init__Q34nw4r3g3d7ResFileFv(ResFile *file);
void Bind__Q34nw4r3g3d7ResFileFQ34nw4r3g3d7ResFile(ResFile *file, ResFile other);

typedef struct G3dResourceEx {
    ResFile *file;
} G3dResourceEx;

/* Makes a resource object for a loaded graphics file and prepares the file for use. The data must lie at an
 * address that is a multiple of 32. */
G3dResourceEx *G3dResource_ctor(G3dResourceEx *self, void *data) {
    ResFile *file = operator_new(sizeof(ResFile), 0);

    if (file != NULL) {
        file->data = data;
        /* Stop with an error message when the address is wrong. */
        if ((u32)data & 0x1F) {
            Panic__Q24nw4r2dbFPCciPCce(lbl_80268338, 0x3C, lbl_80268310);
        }
    }
    self->file = file;
    if (file != NULL) {
        /* Prepare the file and connect the models in it with its textures. */
        Init__Q34nw4r3g3d7ResFileFv(file);
        file = self->file;
        Bind__Q34nw4r3g3d7ResFileFQ34nw4r3g3d7ResFile(file, *file);
    }
    return self;
}

/* 8005B358 size 0x68 proven: releases and frees */
s32 *G3dResource_dtor(s32 *arg0, s32 arg1) {
    s32 temp_r3;

    if (arg0 != NULL) {
        temp_r3 = *arg0;
        if (temp_r3 != 0) {
            __dl__FPv(temp_r3);
            *arg0 = 0;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}

/* 8005B3C0 size 0x14 proven: tests the stored pointer */
s32 G3dResource_IsValid(s32 *arg0) {
    return *arg0 != 0;
}

/* 8005B3D4 size 0x8 proven: calls the ResFile getter using group 3DModels(NW4R) */
void G3dResource_GetResMdlByIndex(s32 *arg0) {
    nw4r_g3d_ResFile_GetResMdl_idx(*arg0);
}

/* 8005B3DC size 0x8 proven: calls the ResFile getter using group 3DModels(NW4R) */
void G3dResource_GetResMdlByName(s32 *arg0) {
    nw4r_g3d_ResFile_GetResMdl_str(*arg0);
}

/* 8005B3E4 size 0x8 proven: group AnmChr(NW4R) */
void G3dResource_GetResAnmChrByIndex(s32 *arg0) {
    nw4r_g3d_ResFile_GetResAnmChr_idx(*arg0);
}

/* 8005B3EC size 0x8 proven: group AnmChr(NW4R) */
void G3dResource_GetResAnmChrByName(s32 *arg0) {
    nw4r_g3d_ResFile_GetResAnmChr_str(*arg0);
}

/* 8005B3F4 size 0x8 proven: group AnmVis(NW4R) */
void G3dResource_GetResAnmVisByIndex(s32 *arg0) {
    nw4r_g3d_ResFile_GetResAnmVis_idx(*arg0);
}

/* 8005B3FC size 0x8 proven: group AnmVis(NW4R) */
void G3dResource_GetResAnmVisByName(s32 *arg0) {
    nw4r_g3d_ResFile_GetResAnmVis_str(*arg0);
}

/* 8005B404 size 0x8 proven: group AnmClr(NW4R) */
void G3dResource_GetResAnmClrByIndex(s32 *arg0) {
    nw4r_g3d_ResFile_GetResAnmClr_idx(*arg0);
}

/* 8005B40C size 0x8 proven: group AnmClr(NW4R) */
void G3dResource_GetResAnmClrByName(s32 *arg0) {
    nw4r_g3d_ResFile_GetResAnmClr_str(*arg0);
}

/* 8005B414 size 0x8 proven: group AnmTexPat(NW4R) */
void G3dResource_GetResAnmTexPatByIndex(s32 *arg0) {
    nw4r_g3d_ResFile_GetResAnmTexPat_idx(*arg0);
}

/* 8005B41C size 0x8 proven: group AnmTexPat(NW4R) */
void G3dResource_GetResAnmTexPatByName(s32 *arg0) {
    nw4r_g3d_ResFile_GetResAnmTexPat_str(*arg0);
}

/* 8005B424 size 0x8 proven: group AnmTexSrt(NW4R) */
void G3dResource_GetResAnmTexSrtByIndex(s32 *arg0) {
    nw4r_g3d_ResFile_GetResAnmTexSrt_idx(*arg0);
}

/* 8005B42C size 0x8 proven: group AnmTexSrt(NW4R) */
void G3dResource_GetResAnmTexSrtByName(s32 *arg0) {
    nw4r_g3d_ResFile_GetResAnmTexSrt_str(*arg0);
}

/* 8005B434 size 0x8 proven: group AnmShp(NW4R) */
void G3dResource_GetResAnmShpByIndex(s32 *arg0) {
    nw4r_g3d_ResFile_GetResAnmShp_idx(*arg0);
}

/* 8005B43C size 0x8 proven: group AnmShp(NW4R) */
void G3dResource_GetResAnmShpByName(s32 *arg0) {
    nw4r_g3d_ResFile_GetResAnmShp_str(*arg0);
}

/* 8005B444 size 0x8 proven: group AnmScn(NW4R) */
void G3dResource_GetResAnmScnByIndex(s32 *arg0) {
    nw4r_g3d_ResFile_GetResAnmScn_idx(*arg0);
}

/* 8005B44C size 0x8 proven: group AnmScn(NW4R) */
void G3dResource_GetResAnmScnByName(s32 *arg0) {
    nw4r_g3d_ResFile_GetResAnmScn_str(*arg0);
}

/* 8005B454 size 0x8 proven: group Textures(NW4R) */
void G3dResource_GetResTexByIndex(s32 *arg0) {
    GetResTex__Q34nw4r3g3d7ResFileCFi(*arg0);
}

/* 8005B45C size 0x8 proven: group Textures(NW4R) */
void G3dResource_GetResTexByName(s32 *arg0) {
    nw4r_g3d_ResFile_GetResTex_str(*arg0);
}

/* 8005B464 size 0x8 proven: group 3DModels(NW4R) */
s32 G3dResource_GetResMdlNumEntries(s32 *arg0) {
    return nw4r_g3d_ResFile_GetResMdlNumEntries((s32 *) *arg0);
}

/* 8005B46C size 0x8 proven: group AnmChr(NW4R) */
s32 G3dResource_GetResAnmChrNumEntries(s32 *arg0) {
    return nw4r_g3d_ResFile_GetResAnmChrNumEntries((s32 *) *arg0);
}

/* 8005B474 size 0x8 proven: group AnmClr(NW4R) */
s32 G3dResource_GetResAnmClrNumEntries(s32 *arg0) {
    return nw4r_g3d_ResFile_GetResAnmClrNumEntries((s32 *) *arg0);
}

/* 8005B47C size 0x8 proven: group AnmScn(NW4R) */
s32 G3dResource_GetResAnmScnNumEntries(s32 *arg0) {
    return GetResAnmScnNumEntries__Q34nw4r3g3d7ResFileCFv((s32 *) *arg0);
}

/* 8005B484 size 0x8 proven: group Textures(NW4R) */
s32 G3dResource_GetResTexNumEntries(s32 *arg0) {
    return nw4r_g3d_ResFile_GetResTexNumEntries((s32 *) *arg0);
}
