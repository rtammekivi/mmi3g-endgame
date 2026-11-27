/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[20];
    void *shm;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SharedMemAccess_Get(void *shm, int *value) __asm__("FUN_0805c8e8");

extern const char msg_getFailed[] __asm__("s_082a710c");

int SMS_GetControlMode(struct SMS *m) __asm__("FUN_080918e8");

int SMS_GetControlMode(struct SMS *m)
{
    int mode = 5;

    if (m != 0 && SharedMemAccess_Get(m->shm, &mode) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getFailed);
    return mode;
}
