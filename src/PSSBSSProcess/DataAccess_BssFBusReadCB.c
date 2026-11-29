/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DA_readState {
    int open;
    int busy;
    int pending;
    int done;
};

struct DA_readCmd {
    void *type;
    void *buf;
    void *len;
};

struct DataAccess {
    void *owner;
    char pad04[0x50 - 0x04];
    int codec;
    char pad54[0xf8 - 0x54];
    void *cb;
    void *userdata;
    char pad100[0x118 - 0x100];
    const char *readName;
    char pad11c[0x14c - 0x11c];
    struct DA_readState *read;
};

extern const char msg_noCb[] __asm__("s_082db85c");
extern const char msg_noUserdata[] __asm__("s_082db894");
extern const char msg_noBuf[] __asm__("s_082db8d4");
extern const char msg_sendFailed[] __asm__("s_082db910");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int DataAccess_BssServiceRead_SendCall(struct DataAccess *da, int codec, const char *pSysCallName) __asm__("FUN_080bad5c");

int DataAccess_BssFBusReadCB(struct DataAccess *m, const int status, void *buf, int len) __asm__("FUN_080bb7ec");

int DataAccess_BssFBusReadCB(struct DataAccess *m, const int status, void *buf, int len)
{
    int ret = 0;
    struct DA_readCmd cmd;
    int done;
    int (*fn)(struct DA_readCmd *, void *);

    if (m == 0)
        ret = 1;
    else if (m->cb == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCb);
    } else if (m->userdata == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noUserdata);
    } else if (m->read->open == 1) {
        m->read->busy = ret;
        StarRec_PAL_memset(&cmd, 0, sizeof(cmd));
        if (status == 0) {
            if (buf == 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_noBuf);
            } else if (len != 0) {
                cmd.buf = buf;
                cmd.len = (void *)len;
                fn = (int (*)(struct DA_readCmd *, void *))m->cb;
                cmd.type = (void *)5;
                fn(&cmd, m->userdata);
                done = m->read->done;
                if (done == 1 && m->read->busy == 0 && m->read->pending == 0) {
                    if (DataAccess_BssServiceRead_SendCall(m, m->codec, m->readName) != 0)
                        CDispatcher_SendError2Router(m->owner, msg_sendFailed);
                    else
                        m->read->busy = done;
                }
            }
        }
    }
    return ret;
}
