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
    char pad000[0x2b4];
    struct TTYdevBuf obuf;
    struct TTYdevBuf ibuf;
    char pad2dc[0x60];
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
void sTTYdev_DevReadCallback(int status, struct TTYdevDev *dev, unsigned char *data, int len) __asm__("FUN_08160464");
int sTTYdev_IoRead(void *ctp, void *msg, struct TTYdevDev **ocb) __asm__("FUN_081605e0");

int sTTYdev_IoRead(void *ctp, void *msg, struct TTYdevDev **ocb)
{
    struct TTYdevDev *dev = *ocb;
    int ret;

    pthread_mutex_lock(&dev->mutex);
    ret = dev->tty->read(ctp, msg, ocb);
    if (dev->readPending == 1)
        sTTYdev_DevReadCallback(1, dev, 0, 0);
    pthread_mutex_unlock(&dev->mutex);
    return ret;
}
