/* lib/libs/middleware_particle_bpc_device__801C33B8.c: BpcTexture_CreateFromTpl. Belongs to lib/libs/middleware_particle_bpc_device.c, kept apart because its declarations differ from its neighbours'. */
/* 801C33B8 size 0xEC likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

typedef struct GXTexObj {
    u32 dummy[8];
} GXTexObj;

typedef struct TPLHeader {
    /* 0x00 */ u16 height;
    /* 0x02 */ u16 width;
    /* 0x04 */ u32 format;
    /* 0x08 */ void *data;
} TPLHeader;

typedef struct TPLDescriptor {
    TPLHeader *textureHeader;
    void *clutHeader;
} TPLDescriptor;

typedef struct _TPLPalette {
    u32 versionNumber;
    u32 numDescriptors;
    TPLDescriptor *descriptorArray;
} TPLPalette;

void TPLGetGXTexObjFromPalette(TPLPalette *palette, GXTexObj *texObj, u32 index);
void GXInitTexObj(GXTexObj *obj, void *data, u16 width, u16 height, u32 format, u32 wrapS, u32 wrapT, u8 mipmap);
void GXInitTexObjFilter(GXTexObj *obj, u32 minFilter, u32 magFilter);

/* Makes a texture record for one image of a TPL file and returns it through out. The record moves from the free
 * list to the used list. Returns BPC_ERR_MEMORY when none is free. */
s32 BpcTexture_CreateFromTpl(BpcViewSlot *view, BpcTexture **out, TPLPalette *palette, u32 index) {
    GXTexObj texObj;
    TPLHeader *header;
    BpcTexture *texture = view->freeTextures;

    /* move the record from the free list to the used list */
    if (texture != NULL) {
        view->freeTextures = texture->next;
        texture->next = view->usedTextures;
        view->usedTextures = texture;
    } else {
        return BPC_ERR_MEMORY;
    }
    TPLGetGXTexObjFromPalette(palette, &texObj, index);
    header = palette->descriptorArray[index].textureHeader;
    /* repeat in both directions, no smaller versions of the image, linear filter */
    GXInitTexObj(&texObj, header->data, header->width, header->height, header->format, 1, 1, 0);
    GXInitTexObjFilter(&texObj, 1, 1);
    texture->palette = palette;
    /* address of a local variable, so it is not valid after the return */
    texture->texObj = (struct _GXTexObj *) &texObj;
    texture->index = index;
    texture->tevStage = 0;
    texture->texMap = 0;
    texture->texCoord = 0;
    *out = texture;
    return BPC_OK;
}
