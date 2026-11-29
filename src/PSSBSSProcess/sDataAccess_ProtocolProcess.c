/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int Protocol_process(void *protocol) __asm__("FUN_080ae818");

extern const char msg_processFailed[] __asm__("s_08265f0c");

struct DA_readState {
    int open;
    int busy;
    int pending;
    int done;
};

struct DataAccess {
    void *owner;
    int pad;
    void *protocol;
    char pad0c[0xbc - 0x0c];
    int opened;
    char padc0[0xdc - 0xc0];
    int type;
    char pade0[0x14c - 0xe0];
    struct DA_readState *fbus;
    struct DA_readState *fbusl2c;
};

int sDataAccess_ProtocolProcess(struct DataAccess *self) __asm__("FUN_08062b94");

int sDataAccess_ProtocolProcess(struct DataAccess *self)
{
    int ret = 0;
    struct DA_readState *r;

    if (self != 0 && self->owner != 0 && self->opened == 1) {
        if (self->type == 1 && self->fbus != 0)
            r = self->fbus;
        else if (self->type == 2 && self->fbusl2c != 0)
            r = self->fbusl2c;
        else
            return ret;
        if (r->done == 1) {
            if (Protocol_process(self->protocol) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(self->owner, msg_processFailed);
            }
        }
    }
    return ret;
}
