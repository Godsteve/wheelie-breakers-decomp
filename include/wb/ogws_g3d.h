/* Gives a file the public NW4R headers of libs/ogws (doldecomp/ogws, CC0).
 *
 * The tools always put include/types.h in front of a file, where u32 and s32 are "int" types. The library was
 * written with "long" types, and the compiler writes the difference into every C++ function name. So the two
 * names are switched to the long versions here, before the library headers are read.
 *
 * The file that includes this needs the include paths and version numbers in its wb-flags line,
 * see src_hand/8022A7C4.c. */
#ifndef WB_OGWS_G3D_H
#define WB_OGWS_G3D_H

#undef TYPES_H
#undef NULL
#define u32 library_u32
#define s32 library_s32
#include "libs/ogws/include/types.h"
#include <nw4r/g3d.h>

#endif
