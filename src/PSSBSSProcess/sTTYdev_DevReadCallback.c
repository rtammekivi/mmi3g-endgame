/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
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
int tti(struct TTYdevDev *dev, unsigned c);
void iochar_send_event(struct TTYdevDev *dev);
int TTYdev_Read(struct TTYdev *t, const char *callName, void *arg, void *cb, int handle, int *call)
    __asm__("FUN_0815faa0");
void sTTYdev_DevReadCallback(int status, struct TTYdevDev *dev, unsigned char *data, int len) __asm__("FUN_08160464");

static __inline__ int sTTYdev_BufGet(struct TTYdevBuf *b, unsigned char *c)
{
    if (b->cnt > 0) {
        b->cnt--;
        *c = *b->tail++;
        if (b->tail >= b->buff + b->size)
            b->tail = b->buff;
        return 1;
    }
    return 0;
}

static __inline__ int sTTYdev_BufPut(struct TTYdevBuf *b, unsigned char c)
{
    if (b->cnt < b->size) {
        b->cnt++;
        *b->head++ = c;
        if (b->head >= b->buff + b->size)
            b->head = b->buff;
        return 1;
    }
    return 0;
}

void sTTYdev_DevReadCallback(int status, struct TTYdevDev *dev, unsigned char *data, int len)
{
    int kicked;
    int n;
    int i;
    unsigned char c;

    pthread_mutex_lock(&dev->mutex);
    dev->readCall = 0;
    if (status == 1) {
        kicked = 0;
        n = dev->ibuf.size - dev->ibuf.cnt;
        while (sTTYdev_BufGet(&dev->rbuf, &c) == 1 && n > 0) {
            n--;
            kicked |= tti(dev, c);
        }
        if (len <= n)
            n = len;
        for (i = 0; i < n; i++)
            kicked |= tti(dev, data[i]);
        if (n < len) {
            for (i = n; (unsigned)i < (unsigned)len; i++)
                if (sTTYdev_BufPut(&dev->rbuf, data[i]) == 0)
                    break;
        }
        if (kicked)
            iochar_send_event(dev);
        if (dev->ibuf.size - dev->ibuf.cnt >= dev->readMin) {
            dev->readPending = 0;
            if (TTYdev_Read(dev->tty, dev->readName, dev, sTTYdev_DevReadCallback, dev->handle, &dev->readCall) == 0)
                dev->readCall = 0;
        } else
            dev->readPending = 1;
    }
    pthread_mutex_unlock(&dev->mutex);
}
