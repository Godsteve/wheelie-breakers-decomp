/* Layout library (lyt) of the Home Button menu.
 *
 * The menu carries a private copy of the public NW4R layout library. Only the namespace differs: nw4hbm instead of nw4r.
 * The class declarations therefore come from the CC0 project "wii-ipl" (libs/ipl, by koopthekoopa and contributors),
 * whose version of the library is the one closest to this game, and are renamed here.
 *
 * A file that uses this header names the include folders of libs/ipl in its wb-flags line. */
#ifndef WB_NW4HBM_LYT_H
#define WB_NW4HBM_LYT_H

/* build settings the library headers ask for */
#define _REVOLUTION
#define TARGET_RVL
#define NDEBUG 1
#define BUILD_VERSION 0
#define VERSION_43U

/* The tools put include/types.h in front of every file, where s32 and u32 are "int". The library was written with "long"
 * types, and the compiler writes the difference into the names of C++ functions. So the library's own types take over. */
#undef NULL
#define s32 library_s32
#define u32 library_u32

/* constructors that are written out as plain functions reach the members directly */
#define protected public
#define private public

#define nw4r nw4hbm
#include <nw4r/db.h>
/* the game was built without the checks of the debug version */
#undef NW4R_ASSERT
#define NW4R_ASSERT(condition) ((void)0)
#include <nw4r/lyt.h>
#include <nw4r/ut.h>

#include <cstring>
#include <new>

#undef protected
#undef private

#endif
