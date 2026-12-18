/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop */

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
int devctl08042f20(int dcmd, void *data, int nbytes) __asm__("FUN_0804316c");

int ioDevctl(Ctp *ctp, DevctlMsg *msg, Ocb *ocb) __asm__("FUN_08043b84");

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
