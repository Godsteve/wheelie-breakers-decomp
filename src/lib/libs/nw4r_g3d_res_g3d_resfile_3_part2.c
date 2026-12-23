/* lib/libs/nw4r_g3d_res_g3d_resfile_3_part2.c  0x8021C9E4-0x8021CC58. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 8021C9E4 size 0x6C proven: own dictionary-name string (3DModels / Textures / Anm...) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A3940);   /* "AnmTexSrt(NW4R)" */

/* Finds a texture movement animation in the resource file by its name. The result is empty when the file has
 * none. */
extern "C" ResAnmTexSrt nw4r_g3d_ResFile_GetResAnmTexSrt_str(const ResFile *self, const char *name) {
    /* the main list of the file has one folder for each kind of data */
    void *anmTexSrt = ResDic(&self->ref().topLevel)[ResName(&lbl_802A3940)];

    if (anmTexSrt != NULL) {
        return ResAnmTexSrt(ResDic(anmTexSrt)[name]);
    }
    return ResAnmTexSrt(NULL);
}

}
}
#pragma cplusplus reset
#pragma pop

/* 8021CA50 size 0x98 proven: own dictionary-name string (3DModels / Textures / Anm...) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A3940);   /* "AnmTexSrt(NW4R)" */

/* Finds a texture movement animation in the resource file by its number. The result is empty when the file has
 * none. */
extern "C" ResAnmTexSrt nw4r_g3d_ResFile_GetResAnmTexSrt_idx(const ResFile *self, int index) {
    /* the main list of the file has one folder for each kind of data */
    void *anmTexSrt = ResDic(&self->ref().topLevel)[ResName(&lbl_802A3940)];

    if (anmTexSrt != NULL) {
        return ResAnmTexSrt(ResDic(anmTexSrt)[index]);
    }
    return ResAnmTexSrt(NULL);
}

}
}
#pragma cplusplus reset
#pragma pop

/* 8021CAE8 size 0x6C proven: own dictionary-name string (3DModels / Textures / Anm...) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A3960);   /* "AnmShp(NW4R)" */

/* Finds a shape change animation in the resource file by its name. The result is empty when the file has none. */
extern "C" ResAnmShp nw4r_g3d_ResFile_GetResAnmShp_str(const ResFile *self, const char *name) {
    /* the main list of the file has one folder for each kind of data */
    void *anmShp = ResDic(&self->ref().topLevel)[ResName(&lbl_802A3960)];

    if (anmShp != NULL) {
        return ResAnmShp(ResDic(anmShp)[name]);
    }
    return ResAnmShp(NULL);
}

}
}
#pragma cplusplus reset
#pragma pop

/* 8021CB54 size 0x98 proven: own dictionary-name string (3DModels / Textures / Anm...) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A3960);   /* "AnmShp(NW4R)" */

/* Finds a shape change animation in the resource file by its number. The result is empty when the file has
 * none. */
extern "C" ResAnmShp nw4r_g3d_ResFile_GetResAnmShp_idx(const ResFile *self, int index) {
    /* the main list of the file has one folder for each kind of data */
    void *anmShp = ResDic(&self->ref().topLevel)[ResName(&lbl_802A3960)];

    if (anmShp != NULL) {
        return ResAnmShp(ResDic(anmShp)[index]);
    }
    return ResAnmShp(NULL);
}

}
}
#pragma cplusplus reset
#pragma pop

/* 8021CBEC size 0x6C proven: own dictionary-name string (3DModels / Textures / Anm...) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

WB_RES_NAME_DEF(ResNameData_AnmScn, "AnmScn(NW4R)");

/* Finds a scene animation (lights, fog and cameras) by its name. The result is empty when the file has none. */
extern "C" ResAnmScn nw4r_g3d_ResFile_GetResAnmScn_str(const ResFile *self, const char *name) {
    /* the main list of the file has one folder for each kind of data */
    void *anmScn = ResDic(&self->ref().topLevel)[ResName(&ResNameData_AnmScn)];

    if (anmScn != NULL) {
        return ResAnmScn(ResDic(anmScn)[name]);
    }
    return ResAnmScn(NULL);
}

}
}
#pragma cplusplus reset
#pragma pop
