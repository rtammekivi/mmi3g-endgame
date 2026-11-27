/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct TTYdevIoFuncs {
    unsigned nfuncs;
    void *read;
    char pad08[0x64];
};

struct TTYdevConnectFuncs {
    unsigned nfuncs;
    void *open;
    char pad08[0x1c];
};

struct TTYdev {
    void *owner;
    void *info;
    void *thread;
    struct TTYdevDev *devs;
    unsigned int count;
    int ioPriv;
    struct TTYdevIoFuncs ioFuncs;
    struct TTYdevConnectFuncs connectFuncs;
};

struct TTYdevModems {
    char *modems;
    unsigned int count;
    struct TTYdev *t;
};

struct TTYdevBuf {
    int cnt;
    int size;
    unsigned char *buff;
    unsigned char *head;
    unsigned char *tail;
};

struct TTYdevPm {
    int pad[2];
    unsigned flags;
};

struct TTYdevDev {
    char pad000[0x30];
    long long inode;
    char pad038[0x28];
    int devno;
    char pad064[0x14];
    struct TTYdevPm *pm;
    char pad07c[0x1b4];
    int c_cflag;
    unsigned c_iflag;
    int c_lflag;
    int c_oflag;
    unsigned flags;
    char pad244[0x3c];
    unsigned char cc280;
    char pad281[0x23];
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

struct TTYdevInit {
    long long port;
    unsigned port_shift;
    unsigned intr;
    int baud;
    int isize;
    int osize;
    int csize;
    int c_cflag;
    int c_iflag;
    int c_lflag;
    int c_oflag;
    char pad30[0x40];
};

struct TTYdevCtrl {
    void *dpp;
    int coid;
    int timerid;
    int pm_pulse;
    unsigned max_devs;
    unsigned num_devs;
    char pad18[0x38];
};

struct TTYdevResmgrAttr {
    unsigned flags;
    unsigned nparts_max;
    unsigned msg_max_size;
    void *other_func;
    unsigned reserved[4];
};

void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
int pthread_mutexattr_init(void *attr) __asm__("FUN_08048930");
int pthread_mutexattr_settype(void *attr, int type) __asm__("FUN_08048968");
int pthread_mutexattr_destroy(void *attr) __asm__("FUN_08047104");
int pthread_mutex_init(void *m, void *attr) __asm__("FUN_08048f18");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int ttc(int type, void *ptr, int arg);
void tx_inject(struct TTYdevDev *dev, unsigned char c);
void kick(struct TTYdevDev *dev);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int resmgr_attach(void *dpp, struct TTYdevResmgrAttr *attr, const char *path, int type, unsigned flags,
                  void *connect, void *io, void *handle) __asm__("FUN_08047094");
int resmgr_devino(int id, int *devno, long long *inode) __asm__("FUN_08046ef0");
int TTYdev_ConnectService(struct TTYdev *t, const char *instance, const char *service) __asm__("FUN_0815f604");
int TTYdev_DisconnectService(struct TTYdev *t, const char *instance) __asm__("FUN_0815f6dc");
int sTTYdev_IoOpen(void *ctp, void *msg, struct TTYdevDev *dev, void *extra) __asm__("FUN_08160654");
int sTTYdev_IoRead(void *ctp, void *msg, struct TTYdevDev **ocb) __asm__("FUN_081605e0");
void *sTTYdev_ResMgrThread(struct TTYdevModems *arg) __asm__("FUN_08160840");

extern struct TTYdevCtrl ttyctrl __asm__("d_083b7075+122255");
extern struct TTYdevIoFuncs iochar_io_funcs __asm__("d_083b7075+213455");
extern struct TTYdevConnectFuncs iochar_connect_funcs __asm__("d_083b7075+213563");
extern const char str_dev[] __asm__("s_08351754");
extern const char str_dunad[] __asm__("s_0835175c");

void *sTTYdev_ResMgrThread(struct TTYdevModems *arg)
{
    int attr[8];
    struct TTYdevInit init;
    struct TTYdevResmgrAttr rattr;
    struct TTYdev *t = arg->t;
    struct TTYdevDev *dev;
    unsigned int i;
    int ok;
    int r;
    int id;

    StarRec_PAL_memset(&ttyctrl, 0, 80);
    StarRec_PAL_memset(&init, 0, 112);
    if (pthread_mutexattr_init(attr) != 0 || (r = pthread_mutexattr_settype(attr, 2)) != 0
        || (t->devs = internStarRec_PAL_calloc(arg->count, 0x3e0)) == 0) {
        pthread_mutexattr_destroy(attr);
        internStarRec_PAL_free(arg);
        return 0;
    }
    ttyctrl.max_devs = 8;
    if (ttc(0, &ttyctrl, 24) < 0)
        goto fail;
    StarRec_PAL_memcpy(&t->ioFuncs, &iochar_io_funcs, 108);
    StarRec_PAL_memcpy(&t->connectFuncs, &iochar_connect_funcs, 36);
    iochar_connect_funcs.open = sTTYdev_IoOpen;
    iochar_io_funcs.read = sTTYdev_IoRead;
    init.baud = 115200;
    if (ttc(3, &init, 0) < 0) {
fail:
        internStarRec_PAL_free(t->devs);
        internStarRec_PAL_free(arg);
        return 0;
    }
    t->count = r;
    for (i = 0; i < arg->count; i++) {
        dev = &t->devs[t->count];
        ok = 1;
        dev->tty = t;
        dev->opened = 0;
        dev->writeBusy = 0;
        dev->readPending = 0;
        dev->readCall = 0;
        StarRec_PAL_memcpy(dev->instance, arg->modems + i * 36, 36);
        dev->cbuf.size = 0;
        dev->ibuf.size = 0;
        dev->obuf.size = 0;
        StarRec_PAL_strcpy(dev->name, str_dev);
        StarRec_PAL_strcat(dev->name, arg->modems + i * 36);
        dev->baud = init.baud;
        dev->flags = 0x10000;
        dev->c_cflag = init.c_cflag;
        dev->c_iflag = init.c_iflag;
        dev->c_lflag = init.c_lflag;
        dev->c_oflag = init.c_oflag;
        if (dev->type == 1 && TTYdev_ConnectService(t, dev->instance, str_dunad) == 0)
            continue;
        if (ttc(1, dev, 0) < 0)
            ok = 0;
        else if (ttc(9, dev, 0) < 0)
            ok = 0;
        else if (ttc(11, dev, 0) < 0)
            ok = 0;
        else {
            StarRec_PAL_memset(&rattr, 0, 32);
            rattr.nparts_max = 10;
            id = resmgr_attach(ttyctrl.dpp, &rattr, dev->name, 0, 0x200, &iochar_connect_funcs, &iochar_io_funcs, dev);
            resmgr_devino(id, &dev->devno, &dev->inode);
            ttyctrl.num_devs++;
            if ((dev->c_iflag >> 12) & 1 && (dev->pm->flags & 3) == 3) {
                tx_inject(dev, dev->cc280);
                kick(dev);
            }
            if (pthread_mutex_init(dev->mutex, attr) != 0)
                ok = 0;
        }
        if (ok == 0) {
            if (dev->type == 1)
                TTYdev_DisconnectService(t, dev->instance);
        } else
            t->count++;
    }
    pthread_mutexattr_destroy(attr);
    internStarRec_PAL_free(arg);
    if (t->count != 0 && ttc(2, &ttyctrl, 0) < 0)
        internStarRec_PAL_free(t->devs);
    return 0;
}
