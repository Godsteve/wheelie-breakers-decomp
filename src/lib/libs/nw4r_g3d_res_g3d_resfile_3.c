/* lib/libs/nw4r_g3d_res_g3d_resfile_3.c  0x8021C490-0x8021C94C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 8021C490 size 0x6C proven: own dictionary-name string (3DModels / Textures / Anm...) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_WITH_GX_TRANSFORM
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

WB_RES_NAME_DEF(ResNameData_Textures, "Textures(NW4R)");

/* Returns the number of textures in the file. */
extern "C" u32 nw4r_g3d_ResFile_GetResTexNumEntries(const ResFile *self) {
    /* the main list of the file has one folder for each kind of data */
    void *textures = ResDic(&self->ref().topLevel)[ResName(&ResNameData_Textures)];

    if (textures != NULL) {
        return ResDic(textures).GetNumData();
    }
    return 0;
}

}
}
#pragma cplusplus reset
#pragma pop

/* 8021C4FC size 0x6C proven: own dictionary-name string (3DModels / Textures / Anm...) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A38C0);   /* "AnmChr(NW4R)" */

/* Finds a bone animation in the resource file by its name. The result is empty when the file has none. */
extern "C" ResAnmChr nw4r_g3d_ResFile_GetResAnmChr_str(const ResFile *self, const char *name) {
    /* the main list of the file has one folder for each kind of data */
    void *anmChr = ResDic(&self->ref().topLevel)[ResName(&lbl_802A38C0)];

    if (anmChr != NULL) {
        return ResAnmChr(ResDic(anmChr)[name]);
    }
    return ResAnmChr(NULL);
}

}
}
#pragma cplusplus reset
#pragma pop

/* 8021C568 size 0x98 proven: own dictionary-name string (3DModels / Textures / Anm...) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A38C0);   /* "AnmChr(NW4R)" */

/* Finds a bone animation in the resource file by its number. The result is empty when the file has none. */
extern "C" ResAnmChr nw4r_g3d_ResFile_GetResAnmChr_idx(const ResFile *self, int index) {
    /* the main list of the file has one folder for each kind of data */
    void *anmChr = ResDic(&self->ref().topLevel)[ResName(&lbl_802A38C0)];

    if (anmChr != NULL) {
        return ResAnmChr(ResDic(anmChr)[index]);
    }
    return ResAnmChr(NULL);
}

}
}
#pragma cplusplus reset
#pragma pop

/* 8021C600 size 0x6C proven: own dictionary-name string (3DModels / Textures / Anm...) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_WITH_GX_TRANSFORM
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A38C0);   /* "AnmChr(NW4R)" */

/* Returns the number of bone animations in the file. */
extern "C" u32 nw4r_g3d_ResFile_GetResAnmChrNumEntries(const ResFile *self) {
    /* the main list of the file has one folder for each kind of data */
    void *anmChr = ResDic(&self->ref().topLevel)[ResName(&lbl_802A38C0)];

    if (anmChr != NULL) {
        return ResDic(anmChr).GetNumData();
    }
    return 0;
}

}
}
#pragma cplusplus reset
#pragma pop

/* 8021C66C size 0x6C proven: own dictionary-name string (3DModels / Textures / Anm...) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A38E0);   /* "AnmVis(NW4R)" */

/* Finds a visibility animation in the resource file by its name. The result is empty when the file has none. */
extern "C" ResAnmVis nw4r_g3d_ResFile_GetResAnmVis_str(const ResFile *self, const char *name) {
    /* the main list of the file has one folder for each kind of data */
    void *anmVis = ResDic(&self->ref().topLevel)[ResName(&lbl_802A38E0)];

    if (anmVis != NULL) {
        return ResAnmVis(ResDic(anmVis)[name]);
    }
    return ResAnmVis(NULL);
}

}
}
#pragma cplusplus reset
#pragma pop

/* 8021C6D8 size 0x98 proven: own dictionary-name string (3DModels / Textures / Anm...) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A38E0);   /* "AnmVis(NW4R)" */

/* Finds a visibility animation in the resource file by its number. The result is empty when the file has none. */
extern "C" ResAnmVis nw4r_g3d_ResFile_GetResAnmVis_idx(const ResFile *self, int index) {
    /* the main list of the file has one folder for each kind of data */
    void *anmVis = ResDic(&self->ref().topLevel)[ResName(&lbl_802A38E0)];

    if (anmVis != NULL) {
        return ResAnmVis(ResDic(anmVis)[index]);
    }
    return ResAnmVis(NULL);
}

}
}
#pragma cplusplus reset
#pragma pop

/* 8021C770 size 0x6C proven: own dictionary-name string (3DModels / Textures / Anm...) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A3900);   /* "AnmClr(NW4R)" */

/* Finds a material colour animation in the resource file by its name. The result is empty when the file has
 * none. */
extern "C" ResAnmClr nw4r_g3d_ResFile_GetResAnmClr_str(const ResFile *self, const char *name) {
    /* the main list of the file has one folder for each kind of data */
    void *anmClr = ResDic(&self->ref().topLevel)[ResName(&lbl_802A3900)];

    if (anmClr != NULL) {
        return ResAnmClr(ResDic(anmClr)[name]);
    }
    return ResAnmClr(NULL);
}

}
}
#pragma cplusplus reset
#pragma pop

/* 8021C7DC size 0x98 proven: own dictionary-name string (3DModels / Textures / Anm...) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A3900);   /* "AnmClr(NW4R)" */

/* Finds a material colour animation in the resource file by its number. The result is empty when the file has
 * none. */
extern "C" ResAnmClr nw4r_g3d_ResFile_GetResAnmClr_idx(const ResFile *self, int index) {
    /* the main list of the file has one folder for each kind of data */
    void *anmClr = ResDic(&self->ref().topLevel)[ResName(&lbl_802A3900)];

    if (anmClr != NULL) {
        return ResAnmClr(ResDic(anmClr)[index]);
    }
    return ResAnmClr(NULL);
}

}
}
#pragma cplusplus reset
#pragma pop

/* 8021C874 size 0x6C proven: own dictionary-name string (3DModels / Textures / Anm...) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_WITH_GX_TRANSFORM
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A3900);   /* "AnmClr(NW4R)" */

/* Returns the number of material colour animations in the file. */
extern "C" u32 nw4r_g3d_ResFile_GetResAnmClrNumEntries(const ResFile *self) {
    /* the main list of the file has one folder for each kind of data */
    void *anmClr = ResDic(&self->ref().topLevel)[ResName(&lbl_802A3900)];

    if (anmClr != NULL) {
        return ResDic(anmClr).GetNumData();
    }
    return 0;
}

}
}
#pragma cplusplus reset
#pragma pop

/* 8021C8E0 size 0x6C proven: own dictionary-name string (3DModels / Textures / Anm...) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

WB_RES_NAME_DEF(ResNameData_AnmTexPat, "AnmTexPat(NW4R)");

/* Finds a texture change animation in the resource file by its name. The result is empty when the file has
 * none. */
extern "C" ResAnmTexPat nw4r_g3d_ResFile_GetResAnmTexPat_str(const ResFile *self, const char *name) {
    /* the main list of the file has one folder for each kind of data */
    void *anmTexPat = ResDic(&self->ref().topLevel)[ResName(&ResNameData_AnmTexPat)];

    if (anmTexPat != NULL) {
        return ResAnmTexPat(ResDic(anmTexPat)[name]);
    }
    return ResAnmTexPat(NULL);
}

}
}
#pragma cplusplus reset
#pragma pop
