/* game/race1/race_bike_param_part2.c  0x800704D0-0x80071B2C. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"


/* 800704D0 size 0x165C proven: compares 102 key names from MaxSteerAng to BackInt1Rev */
#pragma pool_strings on
#pragma readonly_strings on

s32 stricmp(const char *a, const char *b);
s32 sscanf(const char *str, const char *format, ...);
f64 atof(const char *str);
s32 atoi(const char *str);

#define DEG_TO_RAD(x) (3.1415927f * (x) / 180.0f)

/* stores one line of the bike parameter file in its field.
   The original compares the value, not the key, with "TuroboSize", so that field is never read from the file. */
void BikeParam_ParseLine(BikeParam *param, const char *key, const char *value) {
    if (stricmp(key, "MaxSteerAng") == 0) {
        param->maxSteerAng = DEG_TO_RAD((f32)atof(value));
    } else if (stricmp(key, "MinSteerAng") == 0) {
        param->minSteerAng = DEG_TO_RAD((f32)atof(value));
    } else if (stricmp(key, "Center") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->center.x = vec.x;
        param->center.y = vec.y;
        param->center.z = vec.z;
    } else if (stricmp(key, "Weight") == 0) {
        param->weight = atof(value);
    } else if (stricmp(key, "IMoment") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->iMoment.x = vec.x;
        param->iMoment.y = vec.y;
        param->iMoment.z = vec.z;
    } else if (stricmp(key, "RearCamPos") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->rearCamPos.x = vec.x;
        param->rearCamPos.y = vec.y;
        param->rearCamPos.z = vec.z;
    } else if (stricmp(key, "MonsterPos") == 0) {
        param->monsterPos = atof(value);
    } else if (stricmp(key, "EngineSE") == 0) {
        param->engineSE = atoi(value);
    } else if (stricmp(key, "Scale") == 0) {
        param->scale = atof(value);
    } else if (stricmp(key, "TurboPos0") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->turboPos0.x = vec.x;
        param->turboPos0.y = vec.y;
        param->turboPos0.z = vec.z;
    } else if (stricmp(key, "TurboPos1") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->turboPos1.x = vec.x;
        param->turboPos1.y = vec.y;
        param->turboPos1.z = vec.z;
    } else if (stricmp(key, "TurboPos2") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->turboPos2.x = vec.x;
        param->turboPos2.y = vec.y;
        param->turboPos2.z = vec.z;
    } else if (stricmp(key, "TurboPos3") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->turboPos3.x = vec.x;
        param->turboPos3.y = vec.y;
        param->turboPos3.z = vec.z;
    } else if (stricmp(key, "TurboPos4") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->turboPos4.x = vec.x;
        param->turboPos4.y = vec.y;
        param->turboPos4.z = vec.z;
    } else if (stricmp(key, "TurboPos5") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->turboPos5.x = vec.x;
        param->turboPos5.y = vec.y;
        param->turboPos5.z = vec.z;
    } else if (stricmp(key, "TurboPos6") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->turboPos6.x = vec.x;
        param->turboPos6.y = vec.y;
        param->turboPos6.z = vec.z;
    } else if (stricmp(key, "TuboType") == 0) {
        param->tuboType = (s16)atoi(value);
    } else if (stricmp(value, "TuroboSize") == 0) {
        param->turoboSize = atof(value);
    } else if (stricmp(key, "SusType") == 0) {
        param->susType = atoi(value);
    } else if (stricmp(key, "MaxBikeAng") == 0) {
        param->maxBikeAng = (s16)atoi(value);
    } else if (stricmp(key, "Torque") == 0) {
        param->torque = atof(value);
    } else if (stricmp(key, "MaxRPM") == 0) {
        param->maxRPM = atof(value);
    } else if (stricmp(key, "GearCnt") == 0) {
        param->gearCnt = atoi(value);
    } else if (stricmp(key, "GearRatio0") == 0) {
        param->gearRatio0 = atof(value);
    } else if (stricmp(key, "GearRatio2") == 0) {
        param->gearRatio2 = atof(value);
    } else if (stricmp(key, "GearRatio3") == 0) {
        param->gearRatio3 = atof(value);
    } else if (stricmp(key, "GearRatio4") == 0) {
        param->gearRatio4 = atof(value);
    } else if (stricmp(key, "GearRatio5") == 0) {
        param->gearRatio5 = atof(value);
    } else if (stricmp(key, "GearRatio6") == 0) {
        param->gearRatio6 = atof(value);
    } else if (stricmp(key, "GearRatio7") == 0) {
        param->gearRatio7 = atof(value);
    } else if (stricmp(key, "GearRatio8") == 0) {
        param->gearRatio8 = atof(value);
    } else if (stricmp(key, "GearRatio9") == 0) {
        param->gearRatio9 = atof(value);
    } else if (stricmp(key, "GearRatio10") == 0) {
        param->gearRatio10 = atof(value);
    } else if (stricmp(key, "GearRatio11") == 0) {
        param->gearRatio11 = atof(value);
    } else if (stricmp(key, "GearRatio12") == 0) {
        param->gearRatio12 = atof(value);
    } else if (stricmp(key, "GearRatio13") == 0) {
        param->gearRatio13 = atof(value);
    } else if (stricmp(key, "GearRatio14") == 0) {
        param->gearRatio14 = atof(value);
    } else if (stricmp(key, "GearRatio15") == 0) {
        param->gearRatio15 = atof(value);
    } else if (stricmp(key, "GearRatio1") == 0) {
        param->gearRatio1 = atof(value);
    } else if (stricmp(key, "TireRadiusF") == 0) {
        param->tireRadiusF = atof(value);
    } else if (stricmp(key, "TireGndPosF") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->tireGndPosF.x = vec.x;
        param->tireGndPosF.y = vec.y;
        param->tireGndPosF.z = vec.z;
    } else if (stricmp(key, "TireSpringF") == 0) {
        param->tireSpringF = atof(value);
    } else if (stricmp(key, "TireBuDumperF") == 0) {
        param->tireBuDumperF = atof(value);
    } else if (stricmp(key, "TireRebuDumperF") == 0) {
        param->tireRebuDumperF = atof(value);
    } else if (stricmp(key, "TireStaticStrokeF") == 0) {
        param->tireStaticStrokeF = atof(value);
    } else if (stricmp(key, "TireBoundLmtF") == 0) {
        param->tireBoundLmtF = atof(value);
    } else if (stricmp(key, "TireRebundLmtF") == 0) {
        param->tireRebundLmtF = atof(value);
    } else if (stricmp(key, "TireGripMuF") == 0) {
        param->tireGripMuF = atof(value);
    } else if (stricmp(key, "TireGripPowerF") == 0) {
        param->tireGripPowerF = atof(value);
    } else if (stricmp(key, "TireStandardLoadF") == 0) {
        param->tireStandardLoadF = atof(value);
    } else if (stricmp(key, "TireSpaceF") == 0) {
        param->tireSpaceF = atof(value);
    } else if (stricmp(key, "TireRadiusR") == 0) {
        param->tireRadiusR = atof(value);
    } else if (stricmp(key, "TireGndPosR") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->tireGndPosR.x = vec.x;
        param->tireGndPosR.y = vec.y;
        param->tireGndPosR.z = vec.z;
    } else if (stricmp(key, "TireSpringR") == 0) {
        param->tireSpringR = atof(value);
    } else if (stricmp(key, "TireBuDumperR") == 0) {
        param->tireBuDumperR = atof(value);
    } else if (stricmp(key, "TireRebuDumperR") == 0) {
        param->tireRebuDumperR = atof(value);
    } else if (stricmp(key, "TireStaticStrokeR") == 0) {
        param->tireStaticStrokeR = atof(value);
    } else if (stricmp(key, "TireBoundLmtR") == 0) {
        param->tireBoundLmtR = atof(value);
    } else if (stricmp(key, "TireRebundLmtR") == 0) {
        param->tireRebundLmtR = atof(value);
    } else if (stricmp(key, "TireGripMuR") == 0) {
        param->tireGripMuR = atof(value);
    } else if (stricmp(key, "TireGripPowerR") == 0) {
        param->tireGripPowerR = atof(value);
    } else if (stricmp(key, "TireStandardLoadR") == 0) {
        param->tireStandardLoadR = atof(value);
    } else if (stricmp(key, "TireSpaceR") == 0) {
        param->tireSpaceR = atof(value);
    } else if (stricmp(key, "TireSlipDump") == 0) {
        param->tireSlipDumpF = atof(value);
        param->tireSlipDumpR = atof(value);
    } else if (stricmp(key, "CollOffset") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->collOffset.x = vec.x;
        param->collOffset.y = vec.y;
        param->collOffset.z = vec.z;
    } else if (stricmp(key, "CollSize") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->collSize.x = vec.x;
        param->collSize.y = vec.y;
        param->collSize.z = vec.z;
    } else if (stricmp(key, "CollPOFCnt") == 0) {
        param->collPOFCnt = atoi(value);
    } else if (stricmp(key, "CollDefPowCoeff") == 0) {
        param->collDefPowCoeff = atof(value);
    } else if (stricmp(key, "CollDumpCoeff") == 0) {
        param->collDumpCoeff = atof(value);
    } else if (stricmp(key, "CollFricCoff") == 0) {
        param->collFricCoff = atof(value);
    } else if (stricmp(key, "CollPofPos0") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->collPofPos0.x = vec.x;
        param->collPofPos0.y = vec.y;
        param->collPofPos0.z = vec.z;
    } else if (stricmp(key, "CollPofPos1") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->collPofPos1.x = vec.x;
        param->collPofPos1.y = vec.y;
        param->collPofPos1.z = vec.z;
    } else if (stricmp(key, "CollPofPos2") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->collPofPos2.x = vec.x;
        param->collPofPos2.y = vec.y;
        param->collPofPos2.z = vec.z;
    } else if (stricmp(key, "CollPofPos3") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->collPofPos3.x = vec.x;
        param->collPofPos3.y = vec.y;
        param->collPofPos3.z = vec.z;
    } else if (stricmp(key, "CollPofPos4") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->collPofPos4.x = vec.x;
        param->collPofPos4.y = vec.y;
        param->collPofPos4.z = vec.z;
    } else if (stricmp(key, "CollPofPos5") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->collPofPos5.x = vec.x;
        param->collPofPos5.y = vec.y;
        param->collPofPos5.z = vec.z;
    } else if (stricmp(key, "CollPofPos6") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->collPofPos6.x = vec.x;
        param->collPofPos6.y = vec.y;
        param->collPofPos6.z = vec.z;
    } else if (stricmp(key, "CollPofPos7") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->collPofPos7.x = vec.x;
        param->collPofPos7.y = vec.y;
        param->collPofPos7.z = vec.z;
    } else if (stricmp(key, "CollPofPos8") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->collPofPos8.x = vec.x;
        param->collPofPos8.y = vec.y;
        param->collPofPos8.z = vec.z;
    } else if (stricmp(key, "CollPofPos9") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->collPofPos9.x = vec.x;
        param->collPofPos9.y = vec.y;
        param->collPofPos9.z = vec.z;
    } else if (stricmp(key, "S_CollOffset") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->s_collOffset.x = vec.x;
        param->s_collOffset.y = vec.y;
        param->s_collOffset.z = vec.z;
    } else if (stricmp(key, "S_CollSize") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->s_collSize.x = vec.x;
        param->s_collSize.y = vec.y;
        param->s_collSize.z = vec.z;
    } else if (stricmp(key, "S_CollPOFCnt") == 0) {
        param->s_collPOFCnt = atoi(value);
    } else if (stricmp(key, "S_CollDefPowCoeff") == 0) {
        param->s_collDefPowCoeff = atof(value);
    } else if (stricmp(key, "S_CollDumpCoeff") == 0) {
        param->s_collDumpCoeff = atof(value);
    } else if (stricmp(key, "S_CollFricCoff") == 0) {
        param->s_collFricCoff = atof(value);
    } else if (stricmp(key, "S_CollPofPos0") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->s_collPofPos0.x = vec.x;
        param->s_collPofPos0.y = vec.y;
        param->s_collPofPos0.z = vec.z;
    } else if (stricmp(key, "S_CollPofPos1") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->s_collPofPos1.x = vec.x;
        param->s_collPofPos1.y = vec.y;
        param->s_collPofPos1.z = vec.z;
    } else if (stricmp(key, "S_CollPofPos2") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->s_collPofPos2.x = vec.x;
        param->s_collPofPos2.y = vec.y;
        param->s_collPofPos2.z = vec.z;
    } else if (stricmp(key, "S_CollPofPos3") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->s_collPofPos3.x = vec.x;
        param->s_collPofPos3.y = vec.y;
        param->s_collPofPos3.z = vec.z;
    } else if (stricmp(key, "S_CollPofPos4") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->s_collPofPos4.x = vec.x;
        param->s_collPofPos4.y = vec.y;
        param->s_collPofPos4.z = vec.z;
    } else if (stricmp(key, "S_CollPofPos5") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->s_collPofPos5.x = vec.x;
        param->s_collPofPos5.y = vec.y;
        param->s_collPofPos5.z = vec.z;
    } else if (stricmp(key, "S_CollPofPos6") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->s_collPofPos6.x = vec.x;
        param->s_collPofPos6.y = vec.y;
        param->s_collPofPos6.z = vec.z;
    } else if (stricmp(key, "S_CollPofPos7") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->s_collPofPos7.x = vec.x;
        param->s_collPofPos7.y = vec.y;
        param->s_collPofPos7.z = vec.z;
    } else if (stricmp(key, "BackPos0") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->backPos0.x = vec.x;
        param->backPos0.y = vec.y;
        param->backPos0.z = vec.z;
    } else if (stricmp(key, "BackPos1") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->backPos1.x = vec.x;
        param->backPos1.y = vec.y;
        param->backPos1.z = vec.z;
    } else if (stricmp(key, "BackInt0") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->backInt0.x = vec.x;
        param->backInt0.y = vec.y;
        param->backInt0.z = vec.z;
    } else if (stricmp(key, "BackInt1") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->backInt1.x = vec.x;
        param->backInt1.y = vec.y;
        param->backInt1.z = vec.z;
    } else if (stricmp(key, "BackPos0Rev") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->backPos0Rev.x = vec.x;
        param->backPos0Rev.y = vec.y;
        param->backPos0Rev.z = vec.z;
    } else if (stricmp(key, "BackPos1Rev") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->backPos1Rev.x = vec.x;
        param->backPos1Rev.y = vec.y;
        param->backPos1Rev.z = vec.z;
    } else if (stricmp(key, "BackInt0Rev") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->backInt0Rev.x = vec.x;
        param->backInt0Rev.y = vec.y;
        param->backInt0Rev.z = vec.z;
    } else if (stricmp(key, "BackInt1Rev") == 0) {
        RaceVec3 vec;

        sscanf(value, "(%f, %f, %f)", &vec.x, &vec.y, &vec.z);
        param->backInt1Rev.x = vec.x;
        param->backInt1Rev.y = vec.y;
        param->backInt1Rev.z = vec.z;
    }
}
