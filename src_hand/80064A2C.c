void BikeWheel_CalcTireForce(void *wheel, void *param, s32 upVec);

/* Calculates the tyre force of the wheel with its own matrix at +0xD0. */
void BikeWheel_UpdateTire(s32 wheel, s32 param) {
    BikeWheel_CalcTireForce((void *) wheel, wheel + 0xD0, param);
}
