void CRaceCameraReplay_SetAutoZoom(void *camera, s32 limit);

/* Passes the setting for the automatic zoom on to the replay camera, if there is one. */
void RaceCamera_SetReplayAutoZoom(RaceCamera *self, s32 limit) {
    if (self->replay != NULL) {
        CRaceCameraReplay_SetAutoZoom(self->replay, limit);
    }
}
