/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[28];
    void *shmFlowControl;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SharedMemAccess_Get(void *shm, int *value) __asm__("FUN_0805c8e8");

extern const char msg_getFailed[] __asm__("s_0828b544");

int DeviceData_GetFlowControl(struct DD *m) __asm__("FUN_0807e090");

int DeviceData_GetFlowControl(struct DD *m)
{
    int value = 0;

    if (m != 0 && SharedMemAccess_Get(m->shmFlowControl, &value) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getFailed);
    return value;
}
