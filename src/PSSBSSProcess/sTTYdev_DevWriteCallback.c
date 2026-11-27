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
int tto(struct TTYdevDev *dev, int action, int arg) __asm__("FUN_0816028c");
void iochar_send_event(struct TTYdevDev *dev);
void sTTYdev_DevWriteCallback(int status, struct TTYdevDev *dev) __asm__("FUN_08160410");

void sTTYdev_DevWriteCallback(int status, struct TTYdevDev *dev)
{
    pthread_mutex_lock(&dev->mutex);
    dev->writeBusy = 0;
    if (tto(dev, 0, 0))
        iochar_send_event(dev);
    pthread_mutex_unlock(&dev->mutex);
}
