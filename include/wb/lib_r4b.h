#ifndef WB_LIB_R4B_H
#define WB_LIB_R4B_H
/* include after wb/nw4r_vec3.h, inside "#pragma cplusplus on" */

/* nw4r::math::FAbs; the inline assembly keeps the order in which two results are calculated, __fabsf does not */
inline f32 FAbs(register f32 x) {
    register f32 ax;
    asm { fabs ax, x }
    return ax;
}

#endif
