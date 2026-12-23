/* game/menu/race_race_camera_course__8012251C.c: CRaceCameraCourse_UpdateMain. Belongs to game/menu/race_race_camera_course.c, kept apart because its declarations differ from its neighbours'. */
/* 8012251C size 0xAD0 proven: collision and turn limits, moves along course */
#include "wb/menu.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
struct Mtx34 {
    f32 m[3][4];
    Mtx34() {}
};
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flags);
void Warning__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
f32 FrSqrt__Q24nw4r4mathFf(f32 x);
extern const char lbl_80267AA4[]; /* "arithmetic.h" */
extern const char lbl_80267A80[]; /* "FSqrt: Input is out of the domain." */
}

/* math_arithmetic.h: FSqrt with the domain check of the library build the game used */
inline f32 FSqrt(f32 x) {
    if (!(x >= 0.0f)) {
        Warning__Q24nw4r2dbFPCciPCce(lbl_80267AA4, 0x273, lbl_80267A80);
    }
    return x <= 0.0f ? 0.0f : x * FrSqrt__Q24nw4r4mathFf(x);
}

extern "C" {
typedef struct CourseStage {
    u8 unk0[0x430];
    void *hitGroup;             /* 0x430 */
} CourseStage;

/* collision query, in units of the collision mesh (ten per metre) */
typedef struct StageHit {
    VEC3 start;
    VEC3 end;                   /* 0x0C */
    s32 mask;                   /* 0x18 */
    s32 unk1C;                  /* 0x1C */
    VEC3 hitPos;                /* 0x20 */
    VEC3 hitNormal;             /* 0x2C */
    u8 unk38[8];
    u8 isHit;                   /* 0x40 */
    s32 unk44;                  /* 0x44 */
} StageHit;

typedef struct CourseCamera {
    void *vtable;
    CourseStage *stage;
    void *racer;                /* 0x08 */
    VEC3 eye;                   /* 0x0C */
    VEC3 target;                /* 0x18 */
    u8 unk24[0x24];
    f32 coursePosition;         /* 0x48 */
    VEC3 move;                  /* 0x4C: direction * speed */
    VEC3 direction;             /* 0x58 */
    f32 speed;                  /* 0x64 */
    f32 rise;                   /* 0x68: speed up or down that keeps the height above the ground */
    VEC3 targetFromEye;         /* 0x6C */
} CourseCamera;

struct Quat { f32 x, y, z, w; };

VEC3 Vec3_Normalize(VEC3 v);
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Mtx34_MultVec(const Mtx34 *self, const VEC3 *in);
void Mtx34_SetRotXYZRadV(Mtx34 *self, const VEC3 &degrees);
Quat *Quat_Set(Quat *self, f32 x, f32 y, f32 z, f32 w);
void dtor_8001EDEC(Quat *self, s32 mode);
void C_QUATSlerp(const Quat *a, const Quat *b, Quat *out, f32 t);
int __fpclassifyf(f32 x);
double acos(double x);
f32 Stage_FindCoursePosition(CourseStage *self, const VEC3 *pos, VEC3 *direction, f32 start);
VEC3 Stage_GetCoursePoint(CourseStage *self, f32 position);
s32 Stage_CheckHit(CourseStage *self, StageHit *hit);
s32 HitGroup_CheckRays(void *self, s32 count, StageHit *hits);

#define IS_NAN(x) (__fpclassifyf(x) == 1)

extern f32 lbl_803B1870; /* 10: full speed of the camera */
extern f32 lbl_803B2090; /* largest turn of the way per frame */
extern f32 lbl_803B2094; /* largest turn of the view per frame */

/* Moves the course camera one frame: it flies along the course by itself, turns towards a point ahead, stays
 * out of walls, looks along the course and keeps about 2.4 m above the ground. */
void CRaceCameraCourse_UpdateMain(CourseCamera *self) {
    VEC3 courseDir;
    /* nearest point of the course and its direction there */
    f32 position = Stage_FindCoursePosition(self->stage, &self->eye, &courseDir, self->coursePosition);
    VEC3 coursePoint = Stage_GetCoursePoint(self->stage, position);

    self->coursePosition = position;
    courseDir.y = 0.0f;
    courseDir = Vec3_Normalize(courseDir);

    /* turn towards a point ten metres ahead on the course */
    VEC3 toPoint = coursePoint + courseDir * 10.0f - self->eye;

    toPoint.y = 0.0f;
    if (Vec3_Length(toPoint) < 0.01f) {
        toPoint = courseDir;
    }
    toPoint = Vec3_Normalize(toPoint);

    f32 dot = Vec3_Dot(toPoint, self->direction);
    f32 turnScale = 2.0f;

    /* the camera moves away from that point: turn 45 degrees (0.785 rad) to the nearer side, and faster */
    if (dot < 0.0f) {
        VEC3 ahead = coursePoint + courseDir * 10.0f - self->eye;
        f32 side = ahead.x * self->direction.z - ahead.z * self->direction.x;
        Mtx34 mtx;

        Mtx34_ctor(&mtx);
        if (side > 0.0f) {
            Mtx34_SetRotXYZRadV(&mtx, VEC3(0.0f, 0.7853982f, 0.0f));
        } else {
            Mtx34_SetRotXYZRadV(&mtx, VEC3(0.0f, -0.7853982f, 0.0f));
        }
        toPoint = Mtx34_MultVec(&mtx, &self->direction);
        turnScale = 6.0f;
        Mtx34_dtor(&mtx, -1);
    }
    f32 angle = acos(dot);
    f32 maxAngle = lbl_803B2090 * turnScale;
    f32 t = 1.0f;

    /* limit the turn of one frame */
    if (angle > maxAngle) {
        t = maxAngle / angle;
    }
    {
        Quat from;
        Quat to;

        /* slerp is used on the two directions as if they were rotations; a result that is not a number is thrown away */
        Quat_Set(&from, self->direction.x, self->direction.y, self->direction.z, 1.0f);
        Quat_Set(&to, toPoint.x, toPoint.y, toPoint.z, 1.0f);
        C_QUATSlerp(&from, &to, &from, t);
        if (!IS_NAN(from.x) && !IS_NAN(from.y) && !IS_NAN(from.z)) {
            self->direction.x = from.x;
            self->direction.y = from.y;
            self->direction.z = from.z;
        }
        dtor_8001EDEC(&to, -1);
        dtor_8001EDEC(&from, -1);
    }

    /* wanted speed, or 0 when flying the wrong way */
    f32 speed = lbl_803B1870;

    if (Vec3_Dot(courseDir, self->direction) < 0.0f) {
        speed = 0.0f;
    }
    speed -= self->speed;

    f32 change;

    if (speed > 0.0f) {
        /* come closer to the wanted speed, faster when the difference is large */
        change = FSqrt(speed / 20.0f) / 4.0f;
    } else {
        change = -FSqrt(-speed / 20.0f) / 4.0f;
    }
    self->speed += change;

    VEC3 lastEye = self->eye;

    self->move = self->direction * self->speed;
    /* 60 frames a second */
    self->eye += self->move / 60.0f;
    self->eye.y += self->rise / 10.0f;
    /* keep out of the walls; the second pass handles a corner */
    for (s32 i = 0; i < 2; i++) {
        StageHit hit;

        hit.start = lastEye * 10.0f;
        hit.end = self->eye * 10.0f;
        hit.mask = 2;
        hit.unk1C = 0;
        hit.unk44 = 0;
        if (!Stage_CheckHit(self->stage, &hit)) {
            break;
        }
        VEC3 normal = hit.hitNormal;
        VEC3 hitPos = hit.hitPos * 0.1f;

        normal = Vec3_Normalize(normal);
        /* stay ten centimetres in front of the wall */
        f32 planeDist = -Vec3_Dot(normal, hitPos);
        f32 eyeDist = planeDist + (normal.x * self->eye.x + normal.y * self->eye.y + normal.z * self->eye.z);

        self->eye = self->eye + normal * (0.1f - eyeDist);
    }

    /* turn the line of sight slowly towards the course direction; its length stays */
    f32 distance = Vec3_Length(self->targetFromEye);
    VEC3 view = Vec3_Normalize(self->targetFromEye);

    dot = Vec3_Dot(courseDir, view);
    if (dot < 0.0f) {
        f32 side = view.x * courseDir.z - view.z * courseDir.x;
        Mtx34 mtx;

        Mtx34_ctor(&mtx);
        if (side > 0.0f) {
            Mtx34_SetRotXYZRadV(&mtx, VEC3(0.0f, 0.7853982f, 0.0f));
        } else {
            Mtx34_SetRotXYZRadV(&mtx, VEC3(0.0f, -0.7853982f, 0.0f));
        }
        courseDir = Mtx34_MultVec(&mtx, &courseDir);
        dot = Vec3_Dot(courseDir, view);
        Mtx34_dtor(&mtx, -1);
    }
    angle = acos(dot);
    t = 1.0f;
    if (angle > lbl_803B2094) {
        t = lbl_803B2094 / angle;
    }
    {
        Quat from;
        Quat to;

        Quat_Set(&from, view.x, view.y, view.z, 1.0f);
        Quat_Set(&to, courseDir.x, courseDir.y, courseDir.z, 1.0f);
        C_QUATSlerp(&from, &to, &from, t);
        if (!IS_NAN(from.x) && !IS_NAN(from.y) && !IS_NAN(from.z)) {
            view.x = from.x;
            view.y = from.y;
            view.z = from.z;
            self->targetFromEye = view * distance;
        }
        self->target = self->eye + self->targetFromEye;
        dtor_8001EDEC(&to, -1);
        dtor_8001EDEC(&from, -1);
    }

    /* follow the ground */
    StageHit ground[2];

    ground[0].end = ground[0].start = self->eye * 10.0f;
    /* look for the ground up to 200 m below */
    ground[0].end.y -= 2000.0f;
    ground[0].mask = 2;
    ground[0].unk1C = 0;
    ground[0].unk44 = 0;
    HitGroup_CheckRays(self->stage->hitGroup, 1, ground);
    if (ground[0].isHit) {
        /* how far the camera is below its wanted height */
        f32 height = 0.1f * ground[0].hitPos.y + 2.4f - self->eye.y;

        if (height > 0.0f) {
            if (height < 1.0f) {
                self->rise = height;
            } else {
                self->rise = height * height;
            }
        } else if (height > -1.0f) {
            self->rise = height;
        } else {
            self->rise = -1.0f * height * height;
        }
    }
}
}
#pragma cplusplus reset
