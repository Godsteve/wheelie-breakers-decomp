/* game/engine/math_bezier__8001EF90.c. Whole file, kept in src_hand/units/math_bezier.c */
#include "wb/engine.h"

/* wb-unit: 8001EF90 8002105C */
/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct BezierCurve {
    VEC3 points[4];
};
void Bezier_SetPoints(BezierCurve *self, const VEC3 *points);
VEC3 Bezier_GetPoint(const BezierCurve *self, f32 t);
VEC3 Bezier_GetTangent(const BezierCurve *self, f32 t);
f32 Bezier_GetLength(const BezierCurve *self);
f32 Bezier_GetLengthTo(const BezierCurve *self, f32 t);
f32 Bezier_FindParamByLength(const BezierCurve *self, f32 length);
f32 Bezier_FindNearestPoint(const BezierCurve *self, VEC3 pos, f32 *distance, VEC3 *nearest);
#define MAX_DEGREE 5
#define MAX_CROSSINGS 15
extern const f32 lbl_80267A60[4]; /* nodes of the Gauss-Legendre integration */
extern const f32 s_gaussWeights[4];
s32 Bezier_FindRoots(f32 *w, s32 degree, f32 *roots);
s32 Bezier_FindExtrema(f32 *w, s32 degree, f32 *extrema);
f32 Bezier_ClipRoots(f32 *w, f32 *range, s32 degree, s32 depth);

static inline f32 Length(VEC3 self) {
    return FSqrt(self.LenSq());
}

/* point of the curve, from the Bernstein weights */
static inline VEC3 GetPoint(const BezierCurve *self, f32 t) {
    f32 t3 = t * t * t;
    f32 t2 = t * t;

    return self->points[0] * (-t3 + 3.0f * t2 - 3.0f * t + 1.0f) + self->points[1] * (3.0f * t3 - 6.0f * t2 + 3.0f * t) +
           self->points[2] * (-3.0f * t3 + 3.0f * t2) + self->points[3] * t3;
}

/* first derivative of the curve */
static inline VEC3 GetTangent(const BezierCurve *self, f32 t) {
    f32 t2 = t * t;

    return self->points[0] * (-3.0f * t2 + 6.0f * t - 3.0f) + self->points[1] * (9.0f * t2 - 12.0f * t + 3.0f) +
           self->points[2] * (-9.0f * t2 + 6.0f * t) + self->points[3] * (3.0f * t2);
}

/* arc length from the start to t, four-point Gauss-Legendre integration of the speed */
static inline f32 GetLengthTo(const BezierCurve *self, f32 t) {
    f32 sum = 0.0f;
    s32 i;

    for (i = 0; i < 4; i++) {
        VEC3 tangent = GetTangent(self, t * (1.0f + lbl_80267A60[i]) / 2.0f);

        sum += s_gaussWeights[i] * Length(tangent);
    }
    sum = sum * t / 2.0f;
    return sum;
}

static inline f32 GetLength(const BezierCurve *self) {
    return GetLengthTo(self, 1.0f);
}

void Bezier_SetPoints(BezierCurve *self, const VEC3 *points) {
    s32 i;

    for (i = 0; i < 4; i++) {
        self->points[i] = points[i];
    }
}

/* point of the curve, from the Bernstein weights */
VEC3 Bezier_GetPoint(const BezierCurve *self, f32 t) {
    f32 t3 = t * t * t;
    f32 t2 = t * t;

    return self->points[0] * (-t3 + 3.0f * t2 - 3.0f * t + 1.0f) + self->points[1] * (3.0f * t3 - 6.0f * t2 + 3.0f * t) +
           self->points[2] * (-3.0f * t3 + 3.0f * t2) + self->points[3] * t3;
}

/* first derivative of the curve */
VEC3 Bezier_GetTangent(const BezierCurve *self, f32 t) {
    f32 t2 = t * t;

    return self->points[0] * (-3.0f * t2 + 6.0f * t - 3.0f) + self->points[1] * (9.0f * t2 - 12.0f * t + 3.0f) +
           self->points[2] * (-9.0f * t2 + 6.0f * t) + self->points[3] * (3.0f * t2);
}

f32 Bezier_GetLength(const BezierCurve *self) {
    return GetLengthTo(self, 1.0f);
}

/* arc length from the start to t, four-point Gauss-Legendre integration of the speed */
f32 Bezier_GetLengthTo(const BezierCurve *self, f32 t) {
    f32 sum = 0.0f;
    s32 i;

    for (i = 0; i < 4; i++) {
        VEC3 tangent = GetTangent(self, t * (1.0f + lbl_80267A60[i]) / 2.0f);

        sum += s_gaussWeights[i] * Length(tangent);
    }
    sum = sum * t / 2.0f;
    return sum;
}

/* parameter at which the arc length from the start reaches length: at most ten secant steps */
f32 Bezier_FindParamByLength(const BezierCurve *self, f32 length) {
    f32 total;
    f32 t;
    f32 lastError;
    f32 lastT;
    s32 i;

    if (length <= 0.0f) {
        return 0.0f;
    }
    total = GetLength(self);
    if (length >= total) {
        return 1.0f;
    }
    t = length / total;
    lastError = 0.0f;
    lastT = t;
    for (i = 0; i < 10; i++) {
        f32 error = length - GetLengthTo(self, t);

        if (error > -0.1f && error < 1.0f) {
            break;
        }
        if (i == 0) {
            lastT = t;
            t += error / total;
        } else if (error * lastError > 0.0f) {
            lastT = t;
            t += error / total;
        } else {
            f32 step = error * ((t - lastT) / (lastError - error));

            lastT = t;
            t += step;
        }
        lastError = error;
    }
    return t;
}

/* Parameter of the point nearest to pos, seen from above (y is ignored). The dot product of the tangent and the way to pos is
   a polynomial of degree five, and its roots are the candidates. Without a root the nearer end counts, with a parameter just
   outside the curve. (Graphics Gems, "Solving the nearest-point-on-curve problem") */
f32 Bezier_FindNearestPoint(const BezierCurve *self, VEC3 pos, f32 *distance, VEC3 *nearest) {
    VEC3 control[8];
    f32 w[6];
    f32 z0[6] = { 1.0f, 3.0f, 3.0f, 1.0f, 0.0f, 0.0f };
    f32 z1[6] = { 0.0f, 2.0f, 6.0f, 6.0f, 2.0f, 0.0f };
    f32 z2[6] = { 0.0f, 0.0f, 1.0f, 3.0f, 3.0f, 1.0f };
    f32 z3[6] = { 1.0f, 5.0f, 10.0f, 10.0f, 5.0f, 1.0f };
    f32 roots[6];
    f32 result = -1.0f;
    s32 count;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (i > 1 && i < 6) {
            control[i] = self->points[i - 2];
        } else {
            control[i] = pos;
        }
    }
    for (i = 0; i < 6; i++) {
        f32 z = (self->points[1].z - self->points[0].z) * (z0[i] * (pos.z - control[i + 2].z)) +
                (self->points[2].z - self->points[1].z) * (z1[i] * (pos.z - control[i + 1].z)) +
                (self->points[3].z - self->points[2].z) * (z2[i] * (pos.z - control[i].z));
        f32 x = (self->points[1].x - self->points[0].x) * (z0[i] * (pos.x - control[i + 2].x)) +
                (self->points[2].x - self->points[1].x) * (z1[i] * (pos.x - control[i + 1].x)) +
                (self->points[3].x - self->points[2].x) * (z2[i] * (pos.x - control[i].x));
        w[i] = z + x;
        w[i] /= z3[i];
    }
    count = Bezier_FindRoots(w, 5, roots);
    if (count == 0) {
        f32 endDistance;
        VEC3 offset = self->points[0] - pos;

        offset.y = 0.0f;
        *distance = Length(offset);
        offset = self->points[3] - pos;
        offset.y = 0.0f;
        endDistance = Length(offset);
        if (*distance < endDistance) {
            if (nearest != NULL) {
                *nearest = self->points[0];
            }
            result = -0.000001f;
        } else {
            if (nearest != NULL) {
                *nearest = self->points[3];
            }
            *distance = endDistance;
            result = 1.000001f;
        }
    } else {
        VEC3 point;

        *distance = -1.0f;
        for (i = 0; i < count; i++) {
            f32 length;

            point = GetPoint(self, roots[i]);
            VEC3 offset = point - pos;
            offset.y = 0.0f;
            length = Length(offset);
            if (*distance < 0.0f || length < *distance) {
                *distance = length;
                result = roots[i];
            }
        }
        if (nearest != NULL) {
            *nearest = point; /* the last root's point, not the nearest one: looks like a mistake of the original */
        }
    }
    return result;
}

/* Roots of a Bernstein polynomial between 0 and 1. The extrema split it into parts with at most one root each; two de Casteljau
   subdivisions cut out every part (row 0 holds the coefficients before t, the diagonal those behind it) for the clipping search. */
s32 Bezier_FindRoots(f32 *w, s32 degree, f32 *roots) {
    f32 left[MAX_DEGREE + 1][MAX_DEGREE + 1];
    f32 right[MAX_DEGREE + 1][MAX_DEGREE + 1];
    f32 extrema[MAX_DEGREE + 1];
    f32 part[MAX_DEGREE + 1];
    f32 range[2];
    s32 rootCount = 0;
    s32 extremaCount = Bezier_FindExtrema(w, degree, extrema);
    s32 i;
    s32 row;
    s32 column;

    for (i = 0; i <= extremaCount; i++) {
        f32 t;
        f32 root;

        t = extrema[i];
        if (i == extremaCount) {
            t = 1.0f;
        }
        range[1] = t;
        for (row = 0; row <= degree; row++) {
            left[row][0] = w[row];
        }
        for (column = 1; column <= degree; column++) {
            for (row = 0; row <= degree - column; row++) {
                left[row][column] = (1.0f - t) * left[row][column - 1] + t * left[row + 1][column - 1];
            }
        }
        t = i == 0 ? 0.0f : extrema[i - 1] / t;
        range[0] = t;
        for (row = 0; row <= degree; row++) {
            right[row][0] = left[0][row];
        }
        for (column = 1; column <= degree; column++) {
            for (row = 0; row <= degree - column; row++) {
                right[row][column] = (1.0f - t) * right[row][column - 1] + t * right[row + 1][column - 1];
            }
        }
        for (row = 0; row <= degree; row++) {
            part[row] = right[row][degree - row];
        }
        root = Bezier_ClipRoots(part, range, degree, 10);
        if (-1.0 != root) {
            roots[rootCount++] = root;
        }
    }
    return rootCount;
}

/* Extrema of a Bernstein polynomial between 0 and 1: solved directly for degree three, else as the roots of the derivative. */
s32 Bezier_FindExtrema(f32 *w, s32 degree, f32 *extrema) {
    s32 count = 0;

    if (degree == 3) {
        f32 a = -w[0] + 3.0f * w[1] - 3.0f * w[2] + w[3];
        f32 b = 2.0f * w[0] - 4.0f * w[1] + 2.0f * w[2];
        f32 c = -w[0] + w[1];

        if (0.0f != a || 0.0f != b || 0.0f != c) {
            if (0.0f == a) {
                if (0.0f != b) {
                    f32 t = -c / b;

                    if (t > 0.0f && t < 1.0f) {
                        extrema[count++] = t;
                    }
                }
            } else {
                f32 d = b * b - 4.0f * a * c;

                if (d > 0.0f) {
                    f32 t;

                    if (a > 0.0f) {
                        t = (-b - FSqrt(d)) / (2.0f * a);
                        if (t > 0.0f && t < 1.0f) {
                            extrema[count++] = t;
                        }
                        t = (-b + FSqrt(d)) / (2.0f * a);
                        if (t > 0.0f && t < 1.0f) {
                            extrema[count++] = t;
                        }
                    } else {
                        t = (-b + FSqrt(d)) / (2.0f * a);
                        if (t > 0.0f && t < 1.0f) {
                            extrema[count++] = t;
                        }
                        t = (-b - FSqrt(d)) / (2.0f * a);
                        if (t > 0.0f && t < 1.0f) {
                            extrema[count++] = t;
                        }
                    }
                }
            }
        }
    } else {
        f32 derivative[MAX_DEGREE];
        s32 i;

        for (i = 0; i < degree; i++) {
            derivative[i] = w[i + 1] - w[i];
        }
        count = Bezier_FindRoots(derivative, degree - 1, extrema);
    }
    return count;
}

/* Bezier clipping. The control polygon has the points (i / degree, w[i]); the root lies between the first and the last crossing of
   the axis by a line through two of them. Cuts w and range down to that part, at most depth times, and returns the middle once it is
   narrow enough, or -1 without a crossing. */
f32 Bezier_ClipRoots(f32 *w, f32 *range, s32 degree, s32 depth) {
    f32 left[MAX_DEGREE + 1][MAX_DEGREE + 1];
    f32 right[MAX_DEGREE + 1][MAX_DEGREE + 1];
    f32 crossings[MAX_CROSSINGS];
    s32 count = 0;
    s32 i;
    s32 j;
    f32 min;
    f32 max;
    f32 width;
    f32 t;
    f32 result = -1.0f;

    for (i = 0; i < degree; i++) {
        for (j = i + 1; j < degree + 1; j++) {
            if ((w[i] > 0.0f && w[j] > 0.0f) || (w[i] < 0.0f && w[j] < 0.0f)) {
                crossings[count++] = -1.0f;
            } else if (0.0f == w[i]) {
                crossings[count++] = (f32)i / (f32)degree;
            } else if (0.0f == w[j]) {
                crossings[count++] = (f32)j / (f32)degree;
            } else {
                t = (f32)(j - i) / (f32)degree * (w[i] / (w[i] - w[j])) + (f32)i / (f32)degree;
                if (t < 0.0f) {
                    t = -t;
                }
                if (t > 1.0f) {
                    t = -1.0f;
                }
                crossings[count++] = t;
            }
        }
    }
    min = 1.0f;
    max = 0.0f;
    for (i = 0; i < count; i++) {
        if (-1.0f != crossings[i]) {
            if (crossings[i] < min) {
                min = crossings[i];
            }
            if (crossings[i] > max) {
                max = crossings[i];
            }
        }
    }
    if (max < min) {
        return result;
    }
    width = range[1] - range[0];
    if (width * (max - min) > 0.001f) {
        f32 start;
        f32 end;

        if (depth - 1 < 0) {
            return range[0] + width * ((min + max) / 2.0f);
        }
        for (i = 0; i <= degree; i++) {
            left[i][0] = w[i];
        }
        for (j = 1; j <= degree; j++) {
            for (i = 0; i <= degree - j; i++) {
                left[i][j] = (1.0f - max) * left[i][j - 1] + max * left[i + 1][j - 1];
            }
        }
        t = min / max;
        for (i = 0; i <= degree; i++) {
            right[i][0] = left[0][i];
        }
        for (j = 1; j <= degree; j++) {
            for (i = 0; i <= degree - j; i++) {
                right[i][j] = (1.0f - t) * right[i][j - 1] + t * right[i + 1][j - 1];
            }
        }
        for (i = 0; i <= degree; i++) {
            w[i] = right[i][degree - i];
        }
        start = min * width + range[0];
        end = max * width + range[0];
        range[0] = start;
        range[1] = end;
        return Bezier_ClipRoots(w, range, degree, depth - 1);
    }
    return range[0] + width * ((min + max) / 2.0f);
}
}
#pragma cplusplus reset
