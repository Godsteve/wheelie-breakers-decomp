extern RaceVec3 gRaceHudScale;

/* Sets the shared scale of the race display to 1 on all axes. */
void RaceHud_ResetScale(void) {
    gRaceHudScale.x = 1.0f;
    gRaceHudScale.y = 1.0f;
    gRaceHudScale.z = 1.0f;
}
