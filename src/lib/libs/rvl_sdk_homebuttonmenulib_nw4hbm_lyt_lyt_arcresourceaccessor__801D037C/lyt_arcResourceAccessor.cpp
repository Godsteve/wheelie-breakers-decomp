/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_arcresourceaccessor__801D037C/lyt_arcResourceAccessor.cpp. Whole file, kept in src_hand/units/lyt_arcResourceAccessor.cpp */
/* wb-unit: 801D037C 801D0458 */
/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* wb-raw: library file, needs nothing in front of it */
/* Finding files in the layout archive of the Home Button menu: the two helpers of nw4hbm::lyt::ArcResourceAccessor.
 * Based on lyt_arcResourceAccessor.cpp of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt).
 *
 * The class itself follows right behind (801D05A0 and on) and is the same as in the public library, so it is built
 * from there. "force_export" keeps the helpers although nothing in this file calls them. */
#include "wb/nw4hbm_lyt.h"

#include <revolution/arc.h>

extern "C" int stricmp(const char* pText1, const char* pText2);

namespace {

/* Looks for a file name in the current folder of the archive and in all folders below it.
 * Returns the number of the entry, or -1 when there is no such file. Upper and lower case count as equal. */
s32 FindNameResource(ARCHandle* pArchive, const char* pName) {
    s32 entry = -1;

    ARCDir dir;
    ARCOpenDir(pArchive, ".", &dir);

    ARCDirEntry item;
    while (ARCReadDir(&dir, &item)) {
        if (item.isDir) {
            /* search the folder, then come back */
            ARCChangeDir(pArchive, item.name);
            entry = FindNameResource(pArchive, pName);
            ARCChangeDir(pArchive, "..");

            if (entry != -1) {
                break;
            }
        } else if (stricmp(pName, item.name) == 0) {
            entry = item.entryNum;
            break;
        }
    }

    ARCCloseDir(&dir);
    return entry;
}

/* Returns the address of a file in the archive, or NULL. "type" is the four letter name of the folder for that kind of
 * file, such as 'timg' for textures; with 0 the file may be anywhere. The size goes to "pSize" if the caller wants it. */
__declspec(force_export) void* GetResourceSub(ARCHandle* pArchive, const char* pRootFolder, u32 type, const char* pName,
                                              u32* pSize) {
    s32 entry = -1;

    if (ARCConvertPathToEntrynum(pArchive, pRootFolder) != -1 && ARCChangeDir(pArchive, pRootFolder)) {
        if (type == 0) {
            entry = FindNameResource(pArchive, pName);
        } else {
            char folder[5];
            folder[0] = type >> 24;
            folder[1] = type >> 16;
            folder[2] = type >> 8;
            folder[3] = type;
            folder[4] = '\0';

            if (ARCConvertPathToEntrynum(pArchive, folder) != -1 && ARCChangeDir(pArchive, folder)) {
                entry = ARCConvertPathToEntrynum(pArchive, pName);
                ARCChangeDir(pArchive, "..");
            }
        }

        ARCChangeDir(pArchive, "..");
    }

    if (entry != -1) {
        ARCFileInfo file;
        ARCFastOpen(pArchive, entry, &file);

        /* the archive lies in memory as a whole, so the address stays valid after closing the file */
        void* pResource = ARCGetStartAddrInMem(&file);

        if (pSize != NULL) {
            *pSize = ARCGetLength(&file);
        }

        ARCClose(&file);
        return pResource;
    }

    return NULL;
}

} // namespace
