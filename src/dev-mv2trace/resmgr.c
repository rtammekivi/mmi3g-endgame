/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-strict-aliasing -fno-rerun-cse-after-loop */

int printf(const char *fmt, ...);
void *calloc(unsigned int n, unsigned int size);
void free(void *p);
void *memset(void *p, int c, unsigned int n);
int MsgReply(int rcvid, int status, const void *msg, int size);
int iofunc_devctl_default(void *ctp, void *msg, void *ocb);
int iofunc_unblock_default(void *ctp, void *msg, void *ocb);

typedef struct Ctp {
    int rcvid;
    int nd;
    int srcnd;
    int pid;
    char m16[68];
    void *iov_base;
    int iov_len;
} Ctp;

typedef struct Attr {
    void *mount;
    unsigned int flags;
    char m8[80];
    int device;
} Attr;

typedef struct Ocb {
    Attr *attr;
    int ioflag;
    long long offset;
    unsigned short sflag;
    unsigned short flags;
    int m20;
    void *buffer;
    int m28;
    int pid;
    int rcvid;
    int nbytes;
    int m44;
} Ocb;

typedef struct DevctlMsg {
    int m0;
    int ret_val;
    int nbytes;
    int m12;
} DevctlMsg;

extern unsigned char verbose08042b7c __asm__("d_0805004c");
extern char progname08042b7c[] __asm__("d_08051a60");
void open08042b7c(int pid, int a) __asm__("FUN_08044f90");
void close08042c30(int pid) __asm__("FUN_080452a0");
int devctl08042f20(int dcmd, void *data, int nbytes) __asm__("FUN_08043f54");
void unblock08042ed4(int pid) __asm__("FUN_0804519c");

Ocb *ocbCalloc(Ctp *ctp, Attr *attr) __asm__("FUN_08042b7c");

Ocb *ocbCalloc(Ctp *ctp, Attr *attr)
{
    Ocb *ocb = 0;
    if (attr != 0 && ctp != 0) {
        if (verbose08042b7c > 2)
            printf("%s: in PrjSpec_ocb_calloc for device %d\n", progname08042b7c, attr->device);
        ocb = calloc(1, sizeof(Ocb));
        if (ocb == 0) {
            if (verbose08042b7c)
                printf("%s: couldn't allocate %d bytes\n", progname08042b7c, sizeof(Ocb));
        } else {
            ocb->offset = 0;
            ocb->buffer = 0;
            if (attr->device > 0) {
                open08042b7c(ctp->pid, 0);
                ocb->pid = ctp->pid;
            } else {
                ocb->pid = -1;
            }
        }
    }
    return ocb;
}

void ocbFree(Ocb *ocb) __asm__("FUN_08042c30");

void ocbFree(Ocb *ocb)
{
    if (ocb) {
        if (verbose08042b7c > 2)
            printf("%s: in PrjSpec_ocb_free for device %d\n", progname08042b7c, ocb->attr->device);
        if (ocb->pid != -1)
            close08042c30(ocb->pid);
        if (ocb->buffer)
            free(ocb->buffer);
        free(ocb);
    }
}

int ioUnblock(Ctp *ctp, void *msg, Ocb *ocb) __asm__("FUN_08042ed4");

int ioUnblock(Ctp *ctp, void *msg, Ocb *ocb)
{
    if (ctp == 0 || msg == 0 || ocb == 0)
        return 22;
    int status = iofunc_unblock_default(ctp, msg, ocb);
    if (status == (int)0x80000001) {
        unblock08042ed4(ctp->pid);
        status = 260;
    }
    return status;
}

int ioDevctl(Ctp *ctp, DevctlMsg *msg, Ocb *ocb) __asm__("FUN_08042f20");

int ioDevctl(Ctp *ctp, DevctlMsg *msg, Ocb *ocb)
{
    if (ctp == 0 || msg == 0 || ocb == 0)
        return 22;
    int status = iofunc_devctl_default(ctp, msg, ocb);
    if (status != (int)0x80000001)
        return status;
    int n = devctl08042f20(msg->ret_val, msg + 1, msg->nbytes);
    if (n == -1)
        return 89;
    memset(msg, 0, 16);
    msg->nbytes = n;
    msg->ret_val = 0;
    ctp->iov_base = msg;
    ctp->iov_len = n + 16;
    return -1;
}

void readReply(Ocb *ocb, char *buf, int len) __asm__("FUN_08042ca0");

void readReply(Ocb *ocb, char *buf, int len)
{
    int nbytes = ocb ? ocb->nbytes : 0;
    int rcvid = ocb ? ocb->rcvid : -1;
    int n;
    if (ocb == 0 || buf == 0)
        return;
    ocb->buffer = buf;
    ocb->m28 = len;
    n = len - (int)ocb->offset;
    if (n > nbytes)
        n = nbytes;
    if (n != 0) {
        MsgReply(rcvid, n, buf + (int)ocb->offset, n);
        ocb->offset += n;
    } else if (buf != 0) {
        MsgReply(rcvid, 0, 0, 0);
    }
    if (ocb->m28 == ocb->offset) {
        free(ocb->buffer);
        ocb->buffer = 0;
        ocb->offset = 0;
    }
    if (nbytes > 0)
        ocb->attr->flags |= 2;
}

typedef struct IoRead {
    unsigned short type;
    unsigned short combine_len;
    int nbytes;
    unsigned int xtype;
} IoRead;

int iofunc_read_verify(void *ctp, void *msg, void *ocb, int *nonblock);
void readDevices(int pid, Ocb *ocb) __asm__("FUN_08042d5c");
void readOther(int pid, Ocb *ocb) __asm__("FUN_08044c14");
int ioRead(Ctp *ctp, IoRead *msg, Ocb *ocb) __asm__("FUN_08042e04");

int ioRead(Ctp *ctp, IoRead *msg, Ocb *ocb)
{
    int status;
    if (ctp == 0 || msg == 0 || ocb == 0)
        return 22;
    if (verbose08042b7c > 3)
        printf("%s: in io_read, offset= %lld, requested bytes= %d\n", progname08042b7c, ocb->offset, msg->nbytes);
    if ((status = iofunc_read_verify(ctp, msg, ocb, 0)) != 0)
        return status;
    if ((msg->xtype & 0xff) != 0)
        return 89;
    Attr *attr = ocb->attr;
    char *buf = ocb->buffer;
    int device = attr->device;
    ocb->rcvid = ctp->rcvid;
    ocb->nbytes = msg->nbytes;
    if (buf == 0) {
        ocb->offset = 0;
        if (device == 0)
            readDevices(ctp->pid, ocb);
        else
            readOther(ctp->pid, ocb);
    } else {
        readReply(ocb, buf, ocb->m28);
    }
    return (int)0x80000000;
}
