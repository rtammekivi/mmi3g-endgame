/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct NetAccess {
    void *owner;
    char pad04[0x5c - 0x04];
    void *io;
};

int writeNetAccessIO(void *io, const void *buf, int len, int *written) __asm__("FUN_08154600");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_writeFailed[] __asm__("s_0834bd6c");
extern const char msg_notEntire[] __asm__("s_0834bda4");

void sNetAccess_WriteFunction(struct NetAccess *n, const void *buf, int len) __asm__("FUN_08151a2c");

void sNetAccess_WriteFunction(struct NetAccess *n, const void *buf, int len)
{
    int written = 0;

    if (n != 0) {
        if (writeNetAccessIO(n->io, buf, len, &written) != 0)
            CDispatcher_SendError2Router(n->owner, msg_writeFailed);
        else if (len - written > 0)
            CDispatcher_SendError2Router(n->owner, msg_notEntire);
    }
}
