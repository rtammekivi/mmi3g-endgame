#ifndef MEDIARM_IO_H
#define MEDIARM_IO_H

struct resmgr_context {
    int rcvid;
    char pad4[0x48 - 4];
    int status;
    char pad4c[0x5c - 0x4c];
};

struct MediaRm_dev;

struct MediaRm_buf {
    char pad0[0xc];
    void *gcfMsgMgr;
    char pad10[0x21c - 0x10];
    int state;
    char pad220[0x22c - 0x220];
    struct MediaRm_dev *dev;
    char pad230[4];
    void *ring;
    void *wring;
};

struct MediaRm_dev {
    void *mount;
    unsigned int flags;
    char pad8[0x58 - 8];
    char notify[0x70 - 0x58];
    void *dpp;
    void *ctpp;
    char pad78[0x128 - 0x78];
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
};

int MediaRm_ReplyData(struct MediaRm_dev *dev, struct resmgr_context *ctp, const void *buf, int n) __asm__("FUN_081fec9c");
int MediaRm_RingGet(void *ring, void **data, int max, int *len) __asm__("FUN_0822f998");
int MediaRm_RingRelease(void *ring) __asm__("FUN_0822fa60");
int MediaRm_RingReserve(void *ring, void **data, int max, int *len) __asm__("FUN_0822fee0");
int MediaRm_RingCommit(void *ring) __asm__("FUN_0822ff68");

#endif
