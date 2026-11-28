/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: devctlv=0x08045b58 memset=0x08045954 */
typedef struct {
    void *base;
    unsigned len;
} iov_t;

#define SETIOV(v, b, l) ((v)->base = (void *)(b), (v)->len = (l))

int devctlv(int fd, int dcmd, int sparts, int rparts, const iov_t *sv, const iov_t *rv, int *info);
void *memset(void *s, int c, unsigned n);

struct ccb {
    unsigned flags;
    unsigned short timeout;
    unsigned char f6;
    unsigned char status;
    int f8;
    int f12;
    int f16;
    unsigned char sense_len;
    unsigned char cdb_len;
    unsigned short nsg;
    int sense_off;
    unsigned data;
    unsigned dxfer_len;
    unsigned char cdb[16];
};

struct toc_ent {
    unsigned char res;
    unsigned char ctrl;
    unsigned char trk;
    unsigned char res2;
    unsigned addr;
};

struct cd_dev {
    int fd;
    unsigned short len;
    unsigned char first;
    unsigned char last;
    struct toc_ent e[100];
    unsigned char sense[20];
    struct ccb ccb;
    unsigned lba;
    int mutex[2];
    int f37c;
    void *tracks;
    int has_bound;
    unsigned bound;
    unsigned max_bound;
    int track;
    int read_retry;
    int max_retry;
    int retries;
    int nsectors;
    short s3a4;
    short s3a6;
    int readcd;
    int rsvd3;
    int f3b0;
    int f3b4;
    const char *errstr;
};

struct sg {
    unsigned base;
    unsigned len;
};

struct raw_read {
    unsigned lba;
    int count;
    int mode;
};

int FUN_0808a920(const void *p) __asm__("FUN_0808a920");

int FUN_0808b680(struct cd_dev *d, void *buf, unsigned phys) __asm__("FUN_0808b680");

int FUN_0808b780(struct cd_dev *d, char *buf, unsigned count, int off, int readcd, int subch)
{
    struct ccb *ccb = &d->ccb;
    unsigned phys = FUN_0808a920(buf);

    if (readcd && d->s3a4) {
        unsigned v;
        volatile unsigned char *cdb = ccb->cdb;
        int lba, len;
        memset(ccb, 0, 52);
        v = d->lba;
        lba = v >> 24 | (v >> 8 & 0xff00) | (v & 0xff00) << 8 | v << 24;
        len = (count >> 16 & 0xff) | (count & 0xff00) | (count & 0xff) << 16;
        ccb->cdb_len = 12;
        ccb->dxfer_len = count * 2352;
        ccb->flags = 0x200040;
        cdb[0] = 0xbe;
        cdb[1] = 4;
        cdb[9] = 0xf0;
        if (subch)
            cdb[11] = subch;
        cdb[2] = lba;
        cdb[3] = lba >> 8;
        cdb[4] = lba >> 16;
        cdb[5] = lba >> 24;
        cdb[6] = len;
        cdb[7] = len >> 8;
        cdb[8] = len >> 16;
        return FUN_0808b680(d, buf + off, phys + off);
    } else {
        struct raw_read req;
        iov_t iov[2];
        req.lba = d->lba;
        req.count = count;
        req.mode = 0;
        SETIOV(&iov[0], &req, 12);
        SETIOV(&iov[1], buf + off, count * 2352);
        return devctlv(d->fd, 0xc00c0c3d, 1, 1, &iov[0], &iov[1], 0);
    }
}
