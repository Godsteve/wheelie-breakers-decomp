/* assembly in the original source: only paired single instructions, which C has no operators for */
typedef struct Vec {
    f32 x, y, z;
} Vec;

/* Returns the squared length of a vector, x*x + y*y + z*z.
   Leaving out the square root makes it the cheap choice for comparing distances. */
asm f32 PSVECSquareMag(const register Vec *vec) {
#define xy fp0
#define sum fp1
    nofralloc
    psq_l   xy, 0(vec), 0, 0        /* x and y together */
    lfs     sum, 8(vec)             /* z */
    ps_mul  xy, xy, xy              /* x*x, y*y */
    ps_madd sum, sum, sum, xy       /* z*z + x*x */
    ps_sum0 sum, sum, xy, xy        /* ... + y*y */
    blr
#undef xy
#undef sum
}
