/* The drawing settings of a material in the Home Button menu's layout library.
 *
 * A material keeps its settings in one piece of memory (mpGXMem). The parts follow each other in the
 * order of the functions below, and a part that a material does not need takes no room. mGXMemCap says
 * how many entries of each kind there is room for, so the start of a part is the sum of everything
 * in front of it.
 *
 * A file that defines WB_HBM_MATERIAL_OFFSETS_ONLY before the include writes the access functions itself. */
#ifndef WB_HBM_MATERIAL_H
#define WB_HBM_MATERIAL_H

#include "wb/hbm_lyt.h"

namespace {
using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* the textures stand at the very beginning */
u32 OffsetOfTexSRT(const detail::BitGXNums &room) {
    return sizeof(GXTexObj) * room.texMap;
}
u32 OffsetOfTexCoordGen(const detail::BitGXNums &room) {
    return OffsetOfTexSRT(room) + sizeof(TexSRT) * room.texSRT;
}
u32 OffsetOfChanCtrl(const detail::BitGXNums &room) {
    return OffsetOfTexCoordGen(room) + sizeof(TexCoordGen) * room.texCoordGen;
}
u32 OffsetOfMatColor(const detail::BitGXNums &room) {
    return OffsetOfChanCtrl(room) + sizeof(ChanCtrl) * room.chanCtrl;
}
u32 OffsetOfTevSwap(const detail::BitGXNums &room) {
    return OffsetOfMatColor(room) + sizeof(ut::Color) * room.matCol;
}
/* the colour swap tables only come as a complete set of four */
u32 OffsetOfAlphaCompare(const detail::BitGXNums &room) {
    return OffsetOfTevSwap(room) + sizeof(TevSwapMode) * GX_MAX_TEVSWAP * room.tevSwap;
}
u32 OffsetOfBlendMode(const detail::BitGXNums &room) {
    return OffsetOfAlphaCompare(room) + sizeof(AlphaCompare) * room.alpComp;
}
u32 OffsetOfIndirectStage(const detail::BitGXNums &room) {
    return OffsetOfBlendMode(room) + sizeof(BlendMode) * room.blendMode;
}
u32 OffsetOfIndTexSRT(const detail::BitGXNums &room) {
    return OffsetOfIndirectStage(room) + sizeof(IndirectStage) * room.indStage;
}
u32 OffsetOfTevStage(const detail::BitGXNums &room) {
    return OffsetOfIndTexSRT(room) + sizeof(TexSRT) * room.indSRT;
}
}

#ifndef WB_HBM_MATERIAL_OFFSETS_ONLY

/* the colours a material starts with */
static const GXColorS10 sWhite = {255, 255, 255, 255};
static const GXColorS10 sBlack = {0, 0, 0, 0};

namespace nw4hbm {
namespace lyt {

inline GXTexObj *Material::GetTexMapAry() {
    return detail::ConvertOffsToPtr<GXTexObj>(mpGXMem, 0);
}
inline TexSRT *Material::GetTexSRTAry() {
    return detail::ConvertOffsToPtr<TexSRT>(mpGXMem, OffsetOfTexSRT(mGXMemCap));
}
inline TexCoordGen *Material::GetTexCoordGenAry() {
    return detail::ConvertOffsToPtr<TexCoordGen>(mpGXMem, OffsetOfTexCoordGen(mGXMemCap));
}
inline ChanCtrl *Material::GetChanCtrlAry() {
    return detail::ConvertOffsToPtr<ChanCtrl>(mpGXMem, OffsetOfChanCtrl(mGXMemCap));
}
inline ut::Color *Material::GetMatColAry() {
    return detail::ConvertOffsToPtr<ut::Color>(mpGXMem, OffsetOfMatColor(mGXMemCap));
}
inline TevSwapMode *Material::GetTevSwapAry() {
    return detail::ConvertOffsToPtr<TevSwapMode>(mpGXMem, OffsetOfTevSwap(mGXMemCap));
}
inline AlphaCompare *Material::GetAlphaComparePtr() {
    return detail::ConvertOffsToPtr<AlphaCompare>(mpGXMem, OffsetOfAlphaCompare(mGXMemCap));
}
inline BlendMode *Material::GetBlendModePtr() {
    return detail::ConvertOffsToPtr<BlendMode>(mpGXMem, OffsetOfBlendMode(mGXMemCap));
}
inline IndirectStage *Material::GetIndirectStageAry() {
    return detail::ConvertOffsToPtr<IndirectStage>(mpGXMem, OffsetOfIndirectStage(mGXMemCap));
}
inline TexSRT *Material::GetIndTexSRTAry() {
    return detail::ConvertOffsToPtr<TexSRT>(mpGXMem, OffsetOfIndTexSRT(mGXMemCap));
}
inline TevStage *Material::GetTevStageAry() {
    return detail::ConvertOffsToPtr<TevStage>(mpGXMem, OffsetOfTevStage(mGXMemCap));
}

/* No settings at all. The numbers are bit fields, so each one is cleared by itself. */
inline void Material::InitBitGXNums(detail::BitGXNums *numbers) {
    numbers->texMap = 0;
    numbers->texSRT = 0;
    numbers->texCoordGen = 0;
    numbers->indSRT = 0;
    numbers->indStage = 0;
    numbers->tevSwap = 0;
    numbers->tevStage = 0;
    numbers->chanCtrl = 0;
    numbers->matCol = 0;
    numbers->alpComp = 0;
    numbers->blendMode = 0;
}

}
}

#endif
#endif
