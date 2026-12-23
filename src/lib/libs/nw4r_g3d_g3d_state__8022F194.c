/* lib/libs/nw4r_g3d_g3d_state__8022F194.c: nw4r_g3d_G3DState_LoadResShpPrimitives. Belongs to lib/libs/nw4r_g3d_g3d_state.c, kept apart because its declarations differ from its neighbours'. */
/* 8022F194 size 0x2F0 likely: skips the load when the cached resource is unchanged */
#include "wb/libs.h"

/* wb-flags: -inline auto -ipa file -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
#pragma cplusplus on
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

struct MTX33 {
    f32 m[3][3];
    MTX33() {}
};
struct MTX34 {
    f32 m[3][4];
};

namespace nw4r {
namespace g3d {
struct ResShpData {
    /* 0x00 */ u32 size;
    /* 0x04 */ s32 toResMdlData;
    /* 0x08 */ int curMtxIdx; /* highest bit: the shape uses an envelope and sets its own matrices */
    /* 0x0C */ u8 unk0C[0x24];
    /* 0x30 */ u32 vcdBitmap;

    bool ExistVtxDesc(int attr) const { return (vcdBitmap & (1 << attr)) != 0; }
};
} // namespace g3d
} // namespace nw4r
enum { ID_FLAG_ENVELOPE = 0x80000000 };
enum { GX_VA_NRM = 10, GX_MAX_TEXMAP = 8, GX_MAX_TEXCOORD = 8, GX_TEXMAP_NULL = 0xFF };
enum { GX_PNMTX0 = 0, GX_TEXMTX0 = 30, GX_IDENTITY = 60 };
enum { NUM_TEX_MTX = 8 };

extern "C" {
void GXLoadPosMtxImm(const MTX34* mtx, u32 id);
void GXLoadNrmMtxImm(const MTX34* mtx, u32 id);
void GXLoadPosMtxIndx(u16 index, u32 id);
void GXLoadNrmMtxIndx3x3(u16 index, u32 id);
void GDSetTexCoordScale2__Q34nw4r3g3d4fifoF13_GXTexCoordIDUsUcUcUsUcUc(int coord, u16 scaleS, u8 biasS, u8 wrapS, u16 scaleT, u8 biasT, u8 wrapT);
void GDSetGenMode2__Q34nw4r3g3d4fifoFUcUcUcUc11_GXCullMode(u8 numTexGens, u8 numChans, u8 numTevs, u8 numInds, int cullMode);
void GDLoadTexMtxImm3x3__Q34nw4r3g3d4fifoFRCQ34nw4r4math5MTX33Ul(const MTX33& mtx, u32 id);
void GDSetCurrentMtx__Q34nw4r3g3d4fifoFPCUl(const u32* ids);
void GDResetCurrentMtx__Q34nw4r3g3d4fifoFv(void);
void CalcViewNrmMtx__Q34nw4r3g3d6detailFPQ34nw4r4math5MTX33PCQ34nw4r4math5MTX34(MTX33* normal, const MTX34* position);
void CallPrimitiveDisplayList__Q34nw4r3g3d6ResShpCFb(const ResShp* self, bool sync);
}

/* The state kept by the library so that nothing is sent to the graphics processor twice. */

/* the graphics processor has to be synchronised before the next display list */
struct SyncGX {
    /* 0x0 */ bool needSync;

    bool Get() {
        bool result = needSync;
        needSync = false;
        return result;
    }
};
namespace {
/* force_export: the other functions of the file use these variables too; alone, the compiler would leave out the unused ones and place the rest differently. Not needed once the file is whole. */
__declspec(force_export) SyncGX sSyncGX;
}

/* number of texture coordinates, colour channels and TEV stages */
struct GenMode2 {
    enum { FLAG_BP_LOADED = 1 << 0, FLAG_XF_LOADED = 1 << 1, FLAG_FIRST_SET = 1 << 2, FLAG_ALL_LOADED = FLAG_BP_LOADED | FLAG_XF_LOADED };

    /* 0x0 */ u8 numTexGens;
    /* 0x1 */ u8 numChans;
    /* 0x2 */ u8 numTevs;
    /* 0x3 */ u8 numInds;
    /* 0x4 */ int cullMode;
    /* 0x8 */ u32 flag;

    u8 GetNumTexGens() const { return numTexGens; }
    void LoadXF() {
        if ((flag & FLAG_FIRST_SET) && (flag & FLAG_ALL_LOADED) != FLAG_ALL_LOADED) {
            GDSetGenMode2__Q34nw4r3g3d4fifoFUcUcUcUc11_GXCullMode(numTexGens, numChans, numTevs, numInds, cullMode);
            flag |= FLAG_ALL_LOADED;
        }
    }
};
namespace {
__declspec(force_export) GenMode2 sGenMode2;
}

/* size of the texture that belongs to each texture coordinate */
struct TexCoordScaleState { /* size 0x6C */
    enum { FLAG_TEXCOORD = 1 << 0, FLAG_TEXMAP = 1 << 1 };
    struct TexMapSize {
        u16 width;
        u16 height;
    };
    struct TexCoordScale {
        u16 width;
        u16 height;
        u32 opt;
    };

    /* 0x00 */ u32 upToDate;
    /* 0x04 */ TexMapSize mapSize[GX_MAX_TEXMAP];
    /* 0x24 */ TexCoordScale scale[GX_MAX_TEXCOORD];
    /* 0x64 */ u8 table[GX_MAX_TEXCOORD]; /* texture used with each coordinate */

    void LoadTexCoordScale(u8 texGens) {
        if ((upToDate & FLAG_TEXMAP) && !(upToDate & FLAG_TEXCOORD) && texGens != 0) {
            LoadTexCoordScale_(texGens);
        }
    }
    void LoadTexCoordScale_(u8 texGens);
};
namespace {
__declspec(force_export) TexCoordScaleState sTexCoordScale;
}
void TexCoordScaleState::LoadTexCoordScale_(u8 texGens) {
    for (u8 i = 0; i < texGens; i++) {
        if (table[i] == GX_TEXMAP_NULL) {
            continue;
        }
        scale[i].width = mapSize[table[i]].width;
        scale[i].height = mapSize[table[i]].height;
        GDSetTexCoordScale2__Q34nw4r3g3d4fifoF13_GXTexCoordIDUsUcUcUsUcUc(i, scale[i].width, false, false, scale[i].height, false, false);
    }
    upToDate |= FLAG_TEXCOORD;
}

/* the last textures and palettes that were loaded */
struct TexState { /* size 0x104 */
    /* 0x000 */ u32 texObj[GX_MAX_TEXMAP][8];
    /* 0x100 */ u8 validFlag;
};
namespace {
__declspec(force_export) TexState sTex __attribute__((aligned(32)));
}
struct TlutState { /* size 0x70 */
    /* 0x00 */ u32 tlutObj[8][3];
    /* 0x60 */ u16 flag;
    /* 0x64 */ u32 unk64[3];
};
namespace {
__declspec(force_export) TlutState sTlut __attribute__((aligned(32)));
}

/* the matrix registers contain the current matrices */
struct CurrMtxState {
    /* 0x0 */ bool isUpToDate;

    void Invalidate() { isUpToDate = false; }
    void SetCurrMtx() {
        if (isUpToDate) {
            return;
        }
        GDResetCurrentMtx__Q34nw4r3g3d4fifoFv();
        isUpToDate = true;
    }
};
namespace {
__declspec(force_export) CurrMtxState sCurrMtx;
}

/* the view matrices of the model that is drawn now */
struct PosNrmArrayState {
    /* 0x0 */ const MTX34* viewPosMtxArray;
    /* 0x4 */ const MTX33* viewNrmMtxArray;
    /* 0x8 */ const MTX34* viewTexMtxArray;

    const MTX34* GetViewPosMtxPtr(u32 id) const {
        if (viewPosMtxArray != NULL) {
            return &viewPosMtxArray[id];
        }
        return NULL;
    }
    const MTX33* GetViewNrmMtxPtr(u32 id) const {
        if (viewNrmMtxArray != NULL) {
            return &viewNrmMtxArray[id];
        }
        static MTX33 normal;
        CalcViewNrmMtx__Q34nw4r3g3d6detailFPQ34nw4r4math5MTX33PCQ34nw4r4math5MTX34(&normal, GetViewPosMtxPtr(id));
        return &normal;
    }
};

/* texture matrices that are calculated from the position or the normal */
struct PreTexMtxState {
    enum FuncType { FUNCTYPE_NOT_EXIST, FUNCTYPE_SRC_NRM, FUNCTYPE_SRC_POS };

    /* 0x00 */ FuncType type[NUM_TEX_MTX];

    void SetCurrentMtx(int id) const;
};
namespace {
__declspec(force_export) PreTexMtxState sPreTexMtxState;
}
namespace {
__declspec(force_export) PosNrmArrayState sPosNrmArrayState;
}

inline const MTX33* GetViewNrmMtxPtr(u32 id) {
    return sPosNrmArrayState.GetViewNrmMtxPtr(id);
}
inline void PreTexMtxState::SetCurrentMtx(int id) const {
    bool allIdent = true;
    u32 idArray[NUM_TEX_MTX];
    if (id < 0) {
        return;
    }
    for (u32 i = 0; i < NUM_TEX_MTX; i++) {
        if (type[i] == FUNCTYPE_SRC_NRM) {
            idArray[i] = i * 3 + GX_TEXMTX0;
            GDLoadTexMtxImm3x3__Q34nw4r3g3d4fifoFRCQ34nw4r4math5MTX33Ul(*GetViewNrmMtxPtr(static_cast<u16>(id)), idArray[i]);
            allIdent = false;
        } else if (type[i] == FUNCTYPE_SRC_POS) {
            idArray[i] = GX_PNMTX0;
            allIdent = false;
        } else {
            idArray[i] = GX_IDENTITY;
        }
    }
    if (allIdent) {
        sCurrMtx.SetCurrMtx();
    } else {
        GDSetCurrentMtx__Q34nw4r3g3d4fifoFPCUl(idArray);
        sCurrMtx.Invalidate();
    }
}

/* draws a shape; its vertex format was sent before by LoadResShpPrePrimitive */
extern "C" void nw4r_g3d_G3DState_LoadResShpPrimitives(const ResShp shp, const MTX34* viewPos, const MTX34* viewNrm) {
    if (!shp.IsValid()) {
        return;
    }

    sTexCoordScale.LoadTexCoordScale(sGenMode2.GetNumTexGens());

    int id = shp.ref().curMtxIdx;
    bool envelope = (id & ID_FLAG_ENVELOPE) != 0;

    if (!envelope) {
        if (viewPos != NULL) {
            GXLoadPosMtxImm(viewPos, GX_PNMTX0);
            if (shp.ref().ExistVtxDesc(GX_VA_NRM)) {
                if (viewNrm != NULL) {
                    GXLoadNrmMtxImm(viewNrm, GX_PNMTX0);
                } else {
                    GXLoadNrmMtxImm(viewPos, GX_PNMTX0);
                }
            }
        } else {
            GXLoadPosMtxIndx(id, GX_PNMTX0);
            if (shp.ref().ExistVtxDesc(GX_VA_NRM)) {
                GXLoadNrmMtxIndx3x3(id, GX_PNMTX0);
            }
        }
        sPreTexMtxState.SetCurrentMtx(id);
    } else {
        sCurrMtx.SetCurrMtx();
    }

    sGenMode2.LoadXF();
    CallPrimitiveDisplayList__Q34nw4r3g3d6ResShpCFb(&shp, sSyncGX.Get());

    if (envelope) {
        sCurrMtx.Invalidate();
    }
}

#pragma cplusplus reset
