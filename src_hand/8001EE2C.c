void PSQUATNormalize(Quatf *src, Quatf *dst);

/* Scales the quaternion to length 1. */
void Quat_Normalize(Quatf *self) {
    PSQUATNormalize(self, self);
}
