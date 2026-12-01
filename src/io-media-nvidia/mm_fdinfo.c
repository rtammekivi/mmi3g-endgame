/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: iofunc_fdinfo=0x08045240 resmgr_pathname=0x08045888 resmgr_msgwritev=0x08045780 __get_errno_ptr=0x08045684 memset=0x08045954 */
struct iov {
    const void *base;
    int len;
};

struct mm_mount {
    char pad[0x12c];
    int id;
};

struct mm_attr {
    struct mm_mount *mount;
    char pad[0x4c - 4];
    unsigned mode;
    char pad1[0x58 - 0x50];
    struct mm_attr *parent;
    char pad2[0x60 - 0x5c];
    int namelen;
    const char *name;
};

struct ocb {
    struct mm_attr *attr;
};

struct ctp {
    char pad[0x54];
    struct iov iov[1];
};

struct fdinfo_msg {
    int type;
    unsigned flags;
    int path_len;
    char info[0x48 - 0xc];
    char path[1];
};

extern const char str_unlinked[] __asm__("s_082a145c");
extern const char str_slash[] __asm__("d_082a1468");

int iofunc_fdinfo(struct ctp *ctp, struct ocb *ocb, void *attr, void *info);
int resmgr_pathname(int id, int flags, char *path, int max);
int resmgr_msgwritev(struct ctp *ctp, struct iov *iov, int parts, int offset);
int *__get_errno_ptr(void);
void *memset(void *s, int c, unsigned n);

int mm_fdinfo(struct ctp *ctp, struct fdinfo_msg *msg, struct ocb *ocb) __asm__("FUN_0807d420");

int mm_fdinfo(struct ctp *ctp, struct fdinfo_msg *msg, struct ocb *ocb)
{
    struct mm_attr *a = ocb->attr;
    struct iov iov[2];
    char *path;
    int max;
    int len;
    int r;
    int first;
    int flags;
    const char *s;

    r = iofunc_fdinfo(ctp, ocb, 0, (char *)msg + 8);
    if (r)
        goto out;
    path = msg->path;
    flags = msg->flags & 1;
    max = msg->path_len;
    len = resmgr_pathname(a->mount->id, flags, path, 0x400);
    if (len < 0) {
        r = *__get_errno_ptr();
        goto out;
    }
    if (a->parent == 0) {
        ctp->iov[0].base = msg;
        ctp->iov[0].len = len + 72;
        r = -1;
    } else {
        ctp->iov[0].base = msg;
        ctp->iov[0].len = len + 71;
        r = -1;
        memset(path + len - 1, '?', 10);
        do {
            if (a->namelen)
                len += 1 + a->namelen;
            else
                len += 12;
            a = a->parent;
        } while (a->parent);
        a = ocb->attr;
        if ((a->mode & 0xf000) != 0x4000)
            len--;
    }
    if (len > max) {
        r = 0xf0;
        goto out;
    }
    if (a->parent == 0)
        goto out;
    first = 0;
    len += 72;
    for (;;) {
        int n = a->namelen;

        if (n)
            s = a->name;
        else {
            s = str_unlinked;
            n = 10;
        }
        iov[0].base = s;
        iov[0].len = n;
        s = str_slash;
        if (first == 0) {
            if ((a->mode & 0xf000) == 0x4000)
                first = 2;
            else {
                first = 1;
                s++;
            }
        }
        iov[1].base = s;
        iov[1].len = first;
        len -= first + n;
        if (resmgr_msgwritev(ctp, iov, 2, len) < 0)
            return *__get_errno_ptr();
        if (a->parent == 0)
            break;
        a = a->parent;
        first = 1;
    }
out:
    return r;
}
