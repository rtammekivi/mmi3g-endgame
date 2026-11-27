/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct TTYdevBuf {
    int cnt;
    int size;
    unsigned char *buff;
    unsigned char *head;
    unsigned char *tail;
};

struct TTYdev;

struct TTYdevDev {
    char pad000[0x224];
    int waiting_write;
    int waiting_drain;
    char pad22c[0x240 - 0x22c];
    unsigned int flags;
    char pad244[0x2b4 - 0x244];
    struct TTYdevBuf obuf;
    struct TTYdevBuf ibuf;
    char pad2dc[0x2f8 - 0x2dc];
    int highwater;
    char pad2fc[0x33c - 0x2fc];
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
void atomic_set(volatile unsigned int *p, unsigned int bits) __asm__("FUN_080492b4");
int TTYdev_Write(struct TTYdev *t, const char *callName, void *arg, void *cb, const void *data, int len, int handle)
    __asm__("FUN_0815fbbc");
void sTTYdev_DevWriteCallback(int status, struct TTYdevDev *dev) __asm__("FUN_08160410");
int tto(struct TTYdevDev *dev, int action, int arg) __asm__("FUN_0816028c");

int tto(struct TTYdevDev *dev, int action, int arg)
{
    int status = 0;
    unsigned int n;
    unsigned int avail;
    int cnt;

    pthread_mutex_lock(&dev->mutex);
    switch (action) {
    case 4:
        status = 0x3000;
    default:
        break;
    case 0:
        cnt = dev->obuf.cnt;
        if (cnt > 0 && dev->writeBusy == 0) {
            avail = dev->obuf.buff + dev->obuf.size - dev->obuf.tail;
            n = cnt;
            if ((unsigned int)cnt > dev->writeMax)
                n = dev->writeMax;
            if (n > avail)
                n = avail;
            if (TTYdev_Write(dev->tty, dev->writeName, dev, sTTYdev_DevWriteCallback, dev->obuf.tail, n,
                             dev->handle) == 1) {
                dev->writeBusy = 1;
                dev->obuf.tail += n;
                if (dev->obuf.tail >= dev->obuf.buff + dev->obuf.size)
                    dev->obuf.tail = dev->obuf.buff + (n - avail);
                dev->obuf.cnt -= n;
            }
        }
        if (dev->highwater < dev->obuf.size - dev->obuf.cnt) {
            dev->highwater = 0x7fffffff;
            atomic_set(&dev->flags, 0x200);
            status = 1;
        }
        if (dev->waiting_drain && dev->obuf.cnt == 0) {
            atomic_set(&dev->flags, 0x40);
            status = 1;
        }
        if (dev->waiting_write && dev->obuf.cnt < dev->obuf.size / 4) {
            atomic_set(&dev->flags, 0x20);
            status = 1;
        }
        break;
    case 1:
    case 2:
    case 3:
        goto out;
    }
out:
    pthread_mutex_unlock(&dev->mutex);
    return status;
}
