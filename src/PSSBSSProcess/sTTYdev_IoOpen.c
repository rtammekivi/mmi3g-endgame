/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct TTYdev {
    char pad00[0x18];
    unsigned nfuncs;
    int (*read)(void *ctp, void *msg, void *ocb);
    char pad20[0x64];
    unsigned nconnect;
    int (*open)(void *ctp, void *msg, void *handle, void *extra);
    char pad8c[0x24];
};

struct TTYdevBuf {
    int cnt;
    int size;
    unsigned char *buff;
    unsigned char *head;
    unsigned char *tail;
};

struct TTYdevDev {
    char pad000[0x2a4];
    int highwater;
    int baud;
    char winsize[8];
    struct TTYdevBuf obuf;
    struct TTYdevBuf ibuf;
    struct TTYdevBuf cbuf;
    char pad2f0[0x2c];
    char name[32];
    int f33c;
    struct TTYdev *tty;
    char instance[28];
    int type;
    int f364;
    int handle;
    int opened;
    int writeBusy;
    int readPending;
    int readCall;
    struct TTYdevBuf rbuf;
    char readName[32];
    char writeName[32];
    int readMin;
    int writeMax;
    int mutex[2];
};

int pthread_mutex_lock(void *m) __asm__("FUN_08048bb4");
int pthread_mutex_unlock(void *m) __asm__("FUN_08048540");
int TTYdev_Start(struct TTYdev *t, const char *instance, char *writeName, int writeLen, char *readName, int readLen,
                 int *handle, int *readSize, int *writeSize) __asm__("FUN_0815f874");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int TTYdev_Read(struct TTYdev *t, const char *callName, void *arg, void *cb, int handle, int *call)
    __asm__("FUN_0815faa0");
void sTTYdev_DevReadCallback(int status, struct TTYdevDev *dev, unsigned char *data, int len) __asm__("FUN_08160464");
int sTTYdev_IoOpen(void *ctp, void *msg, struct TTYdevDev *dev, void *extra) __asm__("FUN_08160654");

extern const char str_void[] __asm__("s_0835174c");

static __inline__ int sTTYdev_AllocBufs(struct TTYdevDev *dev, int size, int wsize)
{
    unsigned char *p;

    dev->ibuf.size = size < 0x800 ? 0x800 : size;
    dev->obuf.size = 0x800;
    dev->cbuf.size = 0x800;
    dev->rbuf.size = size;
    p = internStarRec_PAL_malloc(dev->ibuf.size + dev->obuf.size + dev->cbuf.size + dev->rbuf.size);
    dev->ibuf.buff = p;
    if (p == 0)
        return 0;
    dev->ibuf.tail = p;
    dev->obuf.buff = p + dev->ibuf.size + size;
    dev->cbuf.head = dev->cbuf.tail = dev->cbuf.buff = dev->obuf.buff + dev->obuf.size;
    dev->obuf.head = dev->obuf.tail = dev->obuf.buff;
    dev->rbuf.buff = p + dev->ibuf.size;
    dev->ibuf.head = p;
    dev->rbuf.head = dev->rbuf.tail = dev->rbuf.buff;
    dev->ibuf.cnt = dev->obuf.cnt = dev->cbuf.cnt = dev->rbuf.cnt = 0;
    dev->highwater = dev->ibuf.size > 127 ? dev->ibuf.size - 32 : dev->ibuf.size - dev->ibuf.size / 4;
    dev->readMin = size;
    dev->writeMax = wsize;
    return 1;
}

int sTTYdev_IoOpen(void *ctp, void *msg, struct TTYdevDev *dev, void *extra)
{
    int ret;
    int size;
    int wsize;

    pthread_mutex_lock(&dev->mutex);
    ret = dev->tty->open(ctp, msg, dev, extra);
    if (ret != 0)
        goto out;
    if (dev->opened == 0) {
        if (TTYdev_Start(dev->tty, dev->instance, dev->writeName, 32, dev->readName, 32, &dev->handle, &size, &wsize) == 0
            || dev->writeName[0] == 0 || dev->readName[0] == 0
            || StarRec_PAL_strcmp(dev->writeName, str_void) == 0 || StarRec_PAL_strcmp(dev->readName, str_void) == 0) {
            pthread_mutex_unlock(&dev->mutex);
            return 5;
        }
        if (sTTYdev_AllocBufs(dev, size, wsize) == 0) {
            pthread_mutex_unlock(&dev->mutex);
            return 12;
        }
        dev->opened = 1;
    }
    if (dev->readCall == 0 && dev->readPending == 0) {
        if (TTYdev_Read(dev->tty, dev->readName, dev, sTTYdev_DevReadCallback, dev->handle, &dev->readCall) == 0)
            return 5;
    }
out:
    pthread_mutex_unlock(&dev->mutex);
    return ret;
}
