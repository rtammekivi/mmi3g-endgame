/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: devctlv=0x08045b58 */
typedef struct {
    void *base;
    unsigned len;
} iov_t;

#define SETIOV(v, b, l) ((v)->base = (void *)(b), (v)->len = (l))

int devctlv(int fd, int dcmd, int sparts, int rparts, const iov_t *sv, const iov_t *rv, int *info);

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

int FUN_0808b200(struct ccb *ccb, unsigned char *sense, int *err, int flag)
{
    int r = 1;

    if (ccb->status & 0x80) {
        switch (sense[2] & 15) {
        case 0:
            break;
        case 1:
            r = 0;
            *err = 0;
            break;
        case 2:
            *err = 11;
            switch (sense[12]) {
            case 4:
                switch (sense[13]) {
                case 0:
                case 1:
                case 2:
                    break;
                case 3:
                case 4:
                    r = 0;
                    break;
                }
                break;
            case 0x3a:
                *err = 6;
                r = 0;
                break;
            }
            break;
        case 3:
            *err = 5;
            r = 0;
            break;
        case 4:
            *err = 5;
            break;
        case 5:
            r = 0;
            if (sense[12] == 0x6f && sense[13] == 3)
                *err = 13;
            else
                *err = 22;
            break;
        case 6:
            switch (sense[12]) {
            case 0x28:
                if (sense[13] == 0xff)
                    *err = 89;
                else
                    *err = 122;
                r = 0;
                break;
            case 0x29:
                *err = 5;
                break;
            }
            break;
        case 7:
            *err = 30;
            r = 0;
            break;
        case 8:
            *err = 5;
            r = 0;
            break;
        case 9:
            *err = 5;
            break;
        case 10:
            *err = 5;
            break;
        case 11:
            *err = 5;
            break;
        case 12:
            *err = 5;
            break;
        case 13:
            *err = 5;
            break;
        case 14:
            *err = 5;
            break;
        case 15:
            *err = 5;
            break;
        }
    } else {
        switch (ccb->status & 63) {
        case 4:
            *err = 5;
            r = 0;
            break;
        case 6:
        case 7:
        case 8:
        case 10:
        case 56:
        case 57:
            *err = 6;
            r = 0;
            break;
        case 11:
            if (flag)
                *err = 11;
            else
                *err = 5;
            break;
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            *err = 5;
            r = 0;
            break;
        case 19:
        case 20:
            *err = 5;
            break;
        case 22:
            *err = 25;
            r = 0;
            break;
        case 21:
        case 23:
        case 24:
        case 58:
        case 59:
        case 60:
        case 62:
            *err = 5;
            r = 0;
            break;
        case 5:
        case 63:
            *err = 11;
            break;
        }
    }
    return r;
}

int FUN_0808b680(struct cd_dev *d, void *buf, unsigned phys)
{
    struct ccb *ccb = &d->ccb;
    iov_t iov[3];
    struct sg sg;
    int ret;
    int n = 2;

    ccb->f16 = 0;
    ccb->sense_off = 52;
    ccb->sense_len = 20;
    SETIOV(&iov[0], ccb, 52);
    SETIOV(&iov[1], d->sense, 20);
    if (ccb->dxfer_len) {
        if (ccb->flags & 0x200000) {
            if (ccb->flags & 16) {
                ccb->nsg = 1;
                n = 3;
                ccb->data = 72;
                sg.base = phys;
                sg.len = ccb->dxfer_len;
                SETIOV(&iov[2], &sg, 8);
            } else {
                ccb->data = phys;
            }
        } else {
            SETIOV(&iov[2], buf, ccb->dxfer_len);
            n = 3;
            ccb->data = 72;
        }
    }
    ret = devctlv(d->fd, 0xc0340c07, n, n, iov, iov, 0);
    if (ccb->status != 1)
        FUN_0808b200(ccb, d->sense, &ret, 0);
    return ret;
}
