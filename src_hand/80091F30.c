#pragma cplusplus on
extern "C" {
/* scene task base: the vtable pointer sits behind the task's list fields */
class CTask {
public:
    s32 link[4];
    virtual ~CTask();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void Start(); /* +1C */
    virtual void v20();
    virtual void v24();
    virtual void Finish(); /* +28 */
};
void CRaceGameTask_SetupRace(void *self);
s32 CRaceGameTask_OnLoad(CTask *self);

/* Prepares the race from the game settings and starts the task. */
s32 CRaceGameTask_OnLoad(CTask *self) {
    CRaceGameTask_SetupRace(self);
    self->Start();
    return 0;
}
}
