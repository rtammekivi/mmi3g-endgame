/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct resmgr_attr {
    unsigned int flags;
    unsigned int nparts_max;
    unsigned int msg_max_size;
    void *other_func;
    unsigned int reserved[4];
};

struct resmgr_context {
    char pad0[0x5c];
};

struct MediaRm_buf;

struct MediaRm_dev {
    char attr[0x58];
    char notify[0x70 - 0x58];
    void *dpp;
    void *ctpp;
    char connect_funcs[0x9c - 0x78];
    unsigned int nfuncs;
    void *read;
    void *write;
    void *close_ocb;
    void *stat;
    void *notify_func;
    void *devctl;
    void *unblock;
    char io_funcs_rest[0x108 - 0xbc];
    struct resmgr_attr rattr;
    int resid;
    struct MediaRm_buf *buf;
    void *thread;
    void *sema;
    int stop;
    void *mutex;
    int avail;
    int pending;
    struct resmgr_context ctp;
    int nbytes;
    void *wthread;
    void *wsema;
    int wstop;
    struct resmgr_context wctp;
    unsigned int wnbytes;
    unsigned int wdone;
    int woff;
    char pad21c[0x220 - 0x21c];
};

struct MediaRm_buf {
    char pad0[0x18];
    char name[0x118 - 0x18];
    char node[0x198 - 0x118];
    char dir[0x228 - 0x198];
    int prio;
    struct MediaRm_dev *dev;
    int ringIdx;
    void *ring;
    void *wring;
    char pad23c[0x244 - 0x23c];
    int writer;
};

extern const char s_slash[] __asm__("s_0838e660");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
int StarRec_PAL_SemaInit(void **sema, int value) __asm__("FUN_08047120");
int StarRec_PAL_SemaWait(void *sema) __asm__("FUN_08047dd0");
int StarRec_PAL_ThreadInit(void **t, const char *name, int prio) __asm__("FUN_08048770");
int StarRec_PAL_ThreadCreate(void *t, void *(*fn)(void *), void *arg) __asm__("FUN_08048984");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *d, const char *s) __asm__("FUN_080468b4");
void *dispatch_create(void) __asm__("FUN_080487fc");
void *dispatch_context_alloc(void *dpp) __asm__("FUN_08047f74");
void iofunc_func_init(unsigned int nconnect, void *connect, unsigned int nio, void *io) __asm__("FUN_08048bec");
void iofunc_attr_init(void *attr, unsigned int mode, void *dattr, void *info) __asm__("FUN_08046e64");
int resmgr_attach(void *dpp, struct resmgr_attr *attr, const char *path, int type, unsigned int flags, void *connect, void *io, void *handle) __asm__("FUN_08047094");
int MediaRm_RingCreate(void **out, int idx, void (*notify)(void *arg), void *arg) __asm__("FUN_0822f804");
int MediaRm_RingCreateW(void **out, int idx) __asm__("FUN_0822fdbc");
void MediaRm_ReplyPending(void *dev) __asm__("FUN_081fed0c");
void *MediaRm_WriterThread(void *dev) __asm__("FUN_081fee8c");
void *MediaRm_ResMgrThread(void *dev) __asm__("FUN_081fec1c");
int MediaRm_ResMgr_DeInit(struct MediaRm_buf *b) __asm__("FUN_081ff8e8");
int MediaRm_io_read() __asm__("FUN_081fedb0");
int MediaRm_io_write() __asm__("FUN_081fefb0");
int MediaRm_io_devctl() __asm__("FUN_081ff080");
int MediaRm_io_notify() __asm__("FUN_081ff7f4");
int MediaRm_io_close_ocb() __asm__("FUN_081ff894");
int MediaRm_io_unblock();
void MediaRm_FollowLink(void **open, void **stat);
void a2dp_absvol_init(void *dev);

int MediaRm_ResMgr_Init(struct MediaRm_buf *b) __asm__("FUN_081ffa94");

int MediaRm_ResMgr_Init(struct MediaRm_buf *b)
{
    int ret = 0;
    char path[256] = "";
    struct MediaRm_dev *dev;

    if (b == 0)
        ret = 1;
    else {
        dev = internStarRec_PAL_calloc(1, sizeof(struct MediaRm_dev));
        if (dev == 0)
            ret = 2;
        else {
            dev->buf = b;
            b->dev = dev;
            dev->avail = 0;
            if (StarRec_PAL_MutexInit(&dev->mutex) != 0
                || StarRec_PAL_SemaInit(&dev->wsema, 0) != 0
                || StarRec_PAL_ThreadInit(&dev->wthread, dev->buf->name, dev->buf->prio) != 0
                || StarRec_PAL_ThreadCreate(dev->wthread, MediaRm_WriterThread, dev) != 0
                || StarRec_PAL_SemaInit(&dev->sema, 0) != 0
                || StarRec_PAL_ThreadInit(&dev->thread, dev->buf->name, dev->buf->prio) != 0
                || (dev->dpp = dispatch_create()) == 0
                || (b->writer == 0 ? MediaRm_RingCreate(&b->ring, b->ringIdx, MediaRm_ReplyPending, dev)
                                   : MediaRm_RingCreateW(&b->wring, b->ringIdx)) != 0)
                ret = 5;
            if (ret == 0 && b->writer == 0)
                a2dp_absvol_init(dev);
            if (ret == 0) {
                memset(&dev->rattr, 0, sizeof(dev->rattr));
                dev->rattr.nparts_max = 0;
                dev->pending = 0;
                dev->nbytes = 0;
                dev->wnbytes = 0;
                dev->woff = 0;
                dev->wdone = 0;
                iofunc_func_init(8, dev->connect_funcs, 26, &dev->nfuncs);
                dev->write = MediaRm_io_write;
                dev->read = MediaRm_io_read;
                dev->devctl = MediaRm_io_devctl;
                dev->notify_func = MediaRm_io_notify;
                dev->close_ocb = MediaRm_io_close_ocb;
                dev->unblock = MediaRm_io_unblock;
                if (b->writer == 0)
                    MediaRm_FollowLink((void **)(dev->connect_funcs + 4), &dev->stat);
                iofunc_attr_init(dev, 0x51b6, 0, 0);
                StarRec_PAL_strcpy(path, b->dir);
                StarRec_PAL_strcat(path, s_slash);
                StarRec_PAL_strcat(path, b->node);
                dev->resid = resmgr_attach(dev->dpp, &dev->rattr, path, 0, 0, dev->connect_funcs, &dev->nfuncs, dev);
                if (dev->resid == -1 || (dev->ctpp = dispatch_context_alloc(dev->dpp)) == 0)
                    ret = 5;
                if (StarRec_PAL_ThreadCreate(dev->thread, MediaRm_ResMgrThread, dev) != 0
                    || StarRec_PAL_SemaWait(dev->sema) != 0)
                    ret = 5;
            }
        }
        if (ret != 0)
            MediaRm_ResMgr_DeInit(b);
    }
    return ret;
}
