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
    char m16[56];
    int status;
    char m76[8];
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

typedef struct IoWrite {
    unsigned short type;
    unsigned short combine_len;
    int nbytes;
    unsigned int xtype;
    unsigned int zero;
} IoWrite;

void *malloc(unsigned int size);
void *memcpy(void *d, const void *s, unsigned int n);
char *strcat(char *d, const char *s);
unsigned int strlen(const char *s);
int strncmp(const char *a, const char *b, unsigned int n);
char *strerror(int e);
int *__get_errno_ptr(void);
int resmgr_msgread(void *ctp, void *msg, int size, int offset);
int iofunc_write_verify(void *ctp, void *msg, void *ocb, int *nonblock);
extern char **devices08043630 __asm__("d_08051b38");
int addDevice(const char *name) __asm__("FUN_08042fa4");
int removeDevice(const char *name) __asm__("FUN_0804329c");
int traceWrite(const char *data, int len) __asm__("FUN_080440b8");
int sprintf(char *s, const char *fmt, ...);
extern unsigned int deviceCount08042d5c __asm__("d_08051b3c");

void readDevices(int pid, Ocb *ocb)
{
    unsigned int i;
    char *buf = malloc(4096);
    if (buf != 0) {
        sprintf(buf, "\nReadrequest on device '%s',\nfrom ProcessId %d\nList all attached devices:\n",
                devices08043630[0], pid);
        for (i = 0; i < deviceCount08042d5c; i++) {
            strcat(buf, devices08043630[i]);
            strcat(buf, "\n");
        }
    }
    readReply(ocb, buf, buf ? strlen(buf) : 0);
}

int ioWrite(Ctp *ctp, IoWrite *msg, Ocb *ocb) __asm__("FUN_080433fc");

int ioWrite(Ctp *ctp, IoWrite *msg, Ocb *ocb)
{
    char path[60];
    char *buf;
    int status;
    int len;
    if (ctp == 0 || msg == 0 || ocb == 0)
        return 22;
    if (verbose08042b7c > 3)
        printf("%s: in io_write\n", progname08042b7c);
    buf = malloc(msg->nbytes + 1);
    if (buf == 0) {
        if (verbose08042b7c)
            printf("%s: warning in io_write malloc failed\n", progname08042b7c);
        return 12;
    }
    buf[msg->nbytes] = 0;
    memcpy(path, "/dev/mv2trace/", 15);
    if ((status = iofunc_write_verify(ctp, msg, ocb, 0)) != 0)
        return status;
    if ((msg->xtype & 0xff) != 0)
        return 89;
    if (resmgr_msgread(ctp, buf, msg->nbytes, sizeof(IoWrite)) == -1) {
        if (verbose08042b7c)
            printf("Could not read data from client, %s", strerror(*__get_errno_ptr()));
        free(buf);
        return 3;
    }
    if (ocb->attr->device == 0) {
        if (verbose08042b7c > 2)
            printf("%s: Command written to trace device: '%s', DeviceName: '%s'\n", progname08042b7c, buf,
                   devices08043630[0]);
        if (strncmp(buf, "mk:", 3) == 0) {
            strcat(path, buf + 3);
            len = strlen(path);
            if (len > 59u) {
                if (verbose08042b7c)
                    printf("%s: !ERROR! io_write (to many bytes [%d] received)\n", progname08042b7c, len);
                return 12;
            }
            if (addDevice(path) == 1)
                return 17;
            if (verbose08042b7c > 2)
                printf("%s: Device '%s' successfully attached\n", progname08042b7c, path);
        } else if (strncmp(buf, "rm:", 3) == 0) {
            strcat(path, buf + 3);
            len = strlen(path);
            if (len > 59u) {
                if (verbose08042b7c)
                    printf("%s: !ERROR! io_write (to many bytes [%d] received)\n", progname08042b7c, len);
                return 12;
            }
            if (removeDevice(path) == 1)
                return 22;
            if (verbose08042b7c > 2)
                printf("%s: Device '%s' successfully detached\n", progname08042b7c, path);
        } else {
            if (verbose08042b7c > 1)
                printf("%s: invalid command detected ('%s')\n", progname08042b7c, buf);
            free(buf);
            return 89;
        }
    } else {
        if (verbose08042b7c > 3)
            printf("%s: DeviceNum: %d, DeviceName: '%s'\n", progname08042b7c, ocb->attr->device,
                   devices08043630[ocb->attr->device]);
        traceWrite(buf, msg->nbytes);
    }
    free(buf);
    ctp->status = msg->nbytes;
    if (msg->nbytes > 0)
        ocb->attr->flags |= 5;
    return 0;
}
