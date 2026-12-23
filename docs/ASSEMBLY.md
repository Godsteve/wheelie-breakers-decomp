# Library functions written as assembly
Only where a known source shows that the original is assembly too. No function of the game itself is written this way.
For a few no public source exists; there the machine code itself (paired-single or cache instructions that the compiler never produces) is the reason.
Small maths helpers in the vector headers and in the g3d_calcview files (FAbs, FInv, VEC3Scale) are assembly in the original library as well.

| Address | Name | Source |
|---|---|---|
| 8000403C | `__start` | `libs/petari/src/RVL_SDK/os/init/__start.c` |
| 800041A8 | `__init_registers` | `libs/petari/src/RVL_SDK/os/init/__start.c` |
| 800042E0 | `__init_hardware` | `libs/petari/src/RVL_SDK/os/init/__ppc_eabi_init.cpp` |
| 80004304 | `__flush_cache` | `libs/petari/src/RVL_SDK/os/init/__ppc_eabi_init.cpp` |
| 80133CD0 | `PSVECSubtract` | `libs/petari/src/RVL_SDK/mtx/vec.c` |
| 801632F4 | `TRK_flush_cache` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/flush_cache.c` |
| 80163400 | `__TRK_get_MSR` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c` |
| 80163408 | `__TRK_set_MSR` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c` |
| 80163410 | `TRK_ppc_memcpy` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c` |
| 8016344C | `TRKInterruptHandler` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c` |
| 801635E0 | `TRKExceptionHandler` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c` |
| 8016367C | `TRKSwapAndGo` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c` |
| 80163740 | `TRKInterruptHandlerEnableInterrupts` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c` |
| 80163794 | `ReadFPSCR` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c` |
| 801637B8 | `WriteFPSCR` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c` |
| 80164E20 | `TRKAccessFile` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Export/targsupp.s` |
| 80164E28 | `TRKOpenFile` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Export/targsupp.s` |
| 80164E30 | `TRKCloseFile` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Export/targsupp.s` |
| 80164E38 | `TRKPositionFile` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Export/targsupp.s` |
| 80164E40 | `TRKSaveExtended1Block` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/mpc_7xx_603e.c` |
| 80164FF8 | `TRKRestoreExtended1Block` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/mpc_7xx_603e.c` |
| 80165328 | `InitMetroTRK` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Os/dolphin/dolphin_trk.c` |
| 801653C0 | `InitMetroTRK_BBA` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Os/dolphin/dolphin_trk.c` |
| 80165688 | `TRKLoadContext` | `libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Os/dolphin/dolphin_trk_glue.c` |
| 80132F9C | `PSMTXConcatArray` | own version in `src_hand` |
| 80133C34 | `PSMTX44MultVec` | own version in `src_hand` |
| 80133D54 | `PSVECSquareMag` | own version in `src_hand` |
| 80133F0C | `PSQUATScale` | own version in `src_hand` |
| 8014EF54 | `__cvt_sll_flt` | own version in `src_hand` |
| 801501E8 | `ExPPC_LongJump` | own version in `src_hand` |
| 801506EC | `__throw` | own version in `src_hand` |
| 802245A0 | `CalcViewNrmMtx__Q34nw4r3g3d6detailFPQ34nw4r4math5MTX33PCQ34nw4r4math5MTX34` | own version in `src_hand` |
| 80224684 | `CalcViewTexMtx__Q34nw4r3g3d6detailFPQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34` | own version in `src_hand` |
| 8022478C | `CalcInvWorldMtx__Q34nw4r3g3d6detailFPQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34` | own version in `src_hand` |
| 80230F48 | `GetModelLocalAxisY2__Q34nw4r3g3d26@unnamed@g3d_calcview_cpp@FPQ34nw4r4math4VEC3PCQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34` | own version in `src_hand` |
| 80231008 | `GetModelLocalAxisY3__Q34nw4r3g3d26@unnamed@g3d_calcview_cpp@FPQ34nw4r4math4VEC3PCQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34` | own version in `src_hand` |
| 802425B0 | `MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff` | own version in `src_hand` |
