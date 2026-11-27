/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    char pad4[24];
    void *shm;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SharedMemAccess_Get(void *shm, int *value) __asm__("FUN_0805c8e8");

extern const char msg_getFailed[] __asm__("s_0824cdc8");

int Phonebook_GetControlMode(struct PB *m) __asm__("FUN_08053858");

int Phonebook_GetControlMode(struct PB *m)
{
    int mode = 5;

    if (m != 0 && SharedMemAccess_Get(m->shm, &mode) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getFailed);
    return mode;
}
