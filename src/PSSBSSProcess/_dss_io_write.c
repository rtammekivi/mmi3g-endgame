/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef int __attribute__((__may_alias__)) mint;
struct dss_ev {
    int type;
    mint a;
    mint b;
};

struct dss_svc {
    int pad0;
    int busy;
    int pending;
    int open;
};

struct dss_srv {
    void *owner;
    char pad004[0x50 - 0x004];
    int codec;
    char pad054[0xc8 - 0x054];
    int state;
    char padcc[0xd8 - 0xcc];
    int handle;
    int mode;
    char pade0[0xf8 - 0xe0];
    int (*fbusCb)(struct dss_ev *ev, void *ctx);
    void *fbusCtx;
    int (*l2cCb)(struct dss_ev *ev, void *ctx);
    void *l2cCtx;
    char pad108[0x114 - 0x108];
    const char *fbusWrite;
    const char *fbusRead;
    char pad11c[0x120 - 0x11c];
    const char *l2cWrite;
    const char *l2cRead;
    char pad128[0x14c - 0x128];
    struct dss_svc *fbus;
    struct dss_svc *l2c;
};

struct dss_owner {
    char pad00[0x0c];
    struct dss_srv *srv;
};

struct dss_cmd {
    unsigned int op;
    int len;
    const char *data;
};

extern char dss_io[] __asm__("d_083d4df8");
extern const char msg_fbusData[] __asm__("s_082ddac0");
extern const char msg_fbusSuppressed[] __asm__("s_082ddaf4");
extern const char msg_fbusRead[] __asm__("s_082ddb30");
extern const char msg_l2cData[] __asm__("s_082ddb78");
extern const char msg_l2cWrite[] __asm__("s_082ddbac");
extern const char msg_l2cSuppressed[] __asm__("s_082ddbf0");
extern const char msg_l2cRead[] __asm__("s_082ddc30");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int DataAccess_BssServiceRead_SendCall(struct dss_srv *da, int codec, const char *pSysCallName) __asm__("FUN_080bad5c");
int DataAccess_BssFBusServiceWrite_SendCall(struct dss_srv *da, int handle, int codec, const char *pData,
                                            int len, const char *pSysCallName) __asm__("FUN_080bafd0");

int _dss_io_write(struct dss_owner *o, void *io, void *buf, int flags) __asm__("FUN_080bd1a8");

int _dss_io_write(struct dss_owner *o, void *io, void *buf, int flags)
{
    struct dss_srv *s = 0;
    struct dss_cmd *irmcCmd;
    struct dss_cmd *fbusCmd;
    struct dss_cmd *fbl2cCmd;
    struct dss_ev ev;
    struct dss_ev ev2;
    char msg[100];

    if (o != 0)
    if (io == dss_io)
    if (buf != 0)
    if (flags == 0)
        s = o->srv;
    if (s != 0) {
        if (s->mode == 0 && (irmcCmd = buf) != 0) {
        } else if (s->mode == 1 && (fbusCmd = buf) != 0) {
            switch (fbusCmd->op) {
            case 0:
                if (fbusCmd->data == 0)
                    CDispatcher_SendError2Router(s->owner, msg_fbusData);
                if (s->fbus->pending != 1 && s->state != 13) {
                    if (DataAccess_BssFBusServiceWrite_SendCall(s, s->handle, s->codec, fbusCmd->data, fbusCmd->len,
                                                                       s->fbusWrite) != 0)
                        CDispatcher_SendError2Router(s->owner, msg_l2cWrite);
                } else {
                    StarRec_PAL_sprintf(msg, msg_fbusSuppressed);
                    CDispatcher_SendInfo2Router(s->owner, msg);
                }
                break;
            case 1:
                ev.type = 0;
                ev.a = 0;
                ev.b = 0;
                s->fbusCb(&ev, s->fbusCtx);
                break;
            case 2:
                ev.type = 2;
                ev.a = 0;
                ev.b = 0;
                s->fbusCb(&ev, s->fbusCtx);
                break;
            case 3:
                if (s->fbus->open == 1 && s->fbus->busy == 0 && s->fbus->pending == 0) {
                    if (DataAccess_BssServiceRead_SendCall(s, s->codec, s->fbusRead) != 0)
                        CDispatcher_SendError2Router(s->owner, msg_fbusRead);
                    else
                        s->fbus->busy = 1;
                }
                break;
            }
        } else if (s->mode == 2 && (fbl2cCmd = buf) != 0) {
            switch (fbl2cCmd->op) {
            case 0:
                if (fbl2cCmd->data == 0)
                    CDispatcher_SendError2Router(s->owner, msg_l2cData);
                if (s->l2c->pending != 1 && s->state != 13) {
                    if (DataAccess_BssFBusServiceWrite_SendCall(s, s->handle, s->codec, fbl2cCmd->data, fbl2cCmd->len,
                                                                       s->l2cWrite) != 0)
                        CDispatcher_SendError2Router(s->owner, msg_l2cWrite);
                } else {
                    StarRec_PAL_sprintf(msg, msg_l2cSuppressed);
                    CDispatcher_SendInfo2Router(s->owner, msg);
                }
                break;
            case 1:
                ev2.type = 0;
                ev2.a = 0;
                ev2.b = 0;
                s->l2cCb(&ev2, s->l2cCtx);
                break;
            case 2:
                ev2.type = 2;
                ev2.a = 0;
                ev2.b = 0;
                s->l2cCb(&ev2, s->l2cCtx);
                break;
            case 3:
                if (s->l2c->open == 1 && s->l2c->busy == 0 && s->l2c->pending == 0) {
                    if (DataAccess_BssServiceRead_SendCall(s, s->codec, s->l2cRead) != 0)
                        CDispatcher_SendError2Router(s->owner, msg_l2cRead);
                    else
                        s->l2c->busy = 1;
                }
                break;
            }
        }
    }
    return 0;
}
