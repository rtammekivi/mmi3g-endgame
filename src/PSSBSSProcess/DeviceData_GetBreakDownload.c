/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[24];
    void *shmBreakDownload;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SharedMemAccess_Get(void *shm, int *value) __asm__("FUN_0805c8e8");

extern const char msg_getFailed[] __asm__("s_08288c38");

int DeviceData_GetBreakDownload(struct DD *m) __asm__("FUN_0807be2c");

int DeviceData_GetBreakDownload(struct DD *m)
{
    int value = 0;

    if (m != 0 && SharedMemAccess_Get(m->shmBreakDownload, &value) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getFailed);
    return value;
}
