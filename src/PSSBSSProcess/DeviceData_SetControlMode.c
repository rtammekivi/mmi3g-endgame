/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[20];
    void *shm;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SharedMemAccess_Set(void *shm, int *value) __asm__("FUN_0805c884");

extern const char msg_setFailed[] __asm__("s_08288770");

int DeviceData_SetControlMode(struct DD *m, int mode) __asm__("FUN_0807ba70");

int DeviceData_SetControlMode(struct DD *m, int mode)
{
    int ret = 5;

    if (m != 0) {
        if (SharedMemAccess_Set(m->shm, &mode) != 0)
            CDispatcher_SendError2Router(m->owner, msg_setFailed);
        else
            ret = 1;
    }
    return ret;
}
