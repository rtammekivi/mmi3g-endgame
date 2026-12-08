/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: memchr=0x0804566c malloc=0x08045300 free=0x08045e64 memset=0x08045954 MsgReplyv=0x080459b4 */
struct dev_obj {
    char pad[0xa0];
    void *h;
};

struct dev_ops {
    int (*fn[32])();
};

struct dev_hdr {
    unsigned a;
    unsigned b;
};

struct dev_q {
    long long a;
    long long b;
};

struct md_hdr {
    unsigned short a;
    unsigned char b;
    unsigned char c;
    unsigned short d;
    unsigned short e;
};

struct md_ab {
    unsigned a;
    unsigned b;
};

struct md_info {
    struct md_ab ab;
    unsigned limit;
    unsigned short flags;
    unsigned short mask;
    unsigned short len[3];
    char pad[26];
    char name[1];
};

struct dev_msg {
    int x0;
    int ret_val;
    int nbytes;
    int xc;
    union {
        struct dev_hdr h;
        struct dev_q q;
        struct md_hdr m;
        struct md_info g;
        char str[1];
    } u;
};

struct dev_ctp {
    int rcvid;
};

struct md_iov {
    const void *base;
    unsigned len;
};

struct md_h {
    struct md_ab ab;
    const unsigned char **str;
    void *p12;
    void *p16;
    void *p20;
};

struct md_get {
    struct md_h h;
    const unsigned *wstr[16];
    struct md_iov iov[49];
};

struct md_part {
    unsigned char idx;
    unsigned char max;
    unsigned short bit;
};

void *memchr(const void *s, int c, unsigned n);

void *malloc(unsigned n);
void *memset(void *d, int c, unsigned n);
int MsgReplyv(int rcvid, int status, const struct md_iov *iov, int parts);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
int utf8_encode(const unsigned **src, unsigned char *dst) __asm__("FUN_08079560");
extern const struct md_part md_parts[3] __asm__("d_082a0610");
extern const char msg_bad_utf8[] __asm__("s_082a061c");
extern const char msg_bad_utf32[] __asm__("s_082a0650");
extern const char msg_md_nomem[] __asm__("s_082a0684");
int graph_md_get(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_08079780");
void free(void *p);
int utf8_decode(const unsigned char *s, unsigned n, unsigned *out) __asm__("FUN_080796c0");


int graph_md_get(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct md_get md;
    unsigned lens[16];
    const unsigned char *strs[16];
    struct dev_ops *f = ops;
    struct md_info *d = &msg->u.g;
    char *name = msg->u.g.name;
    int h;
    unsigned char *buf;
    unsigned k;
    unsigned total;
    const struct md_part *t;
    unsigned char *out;
    const unsigned char *s;
    unsigned sum;
    unsigned c;
    register unsigned n __asm__("r12");
    unsigned i;
    void *v;
    int r;

    md.h = (struct md_h){ { 0, 0 }, 0, 0, 0, 0 };
    memset(md.wstr, 0, sizeof md.wstr);
    buf = 0;
    h = f->fn[18](o->h, *name ? name : 0, &md, md.wstr);
    if (h == 0)
        return 5;
    k = 1;
    d->ab = md.h.ab;
    md.iov[0].base = msg;
    md.iov[0].len = 64;
    for (t = md_parts; t != md_parts + 3; t++) {
        unsigned b = t->bit;

        if ((unsigned)d->flags >> b & 1) {
            v = *(void **)((char *)&md + t->idx);
            if (v == 0) {
                d->flags &= ~(1 << b);
                d->len[b] = 0;
            } else {
                struct md_iov *io;
                unsigned m = t->max;

                if (m >= d->len[b]) {
                    io = (struct md_iov *)((char *)&md + k * sizeof *io + 88);
                    io->base = v;
                    io->len = m;
                    k++;
                    d->len[b] = m;
                } else
                    return 22;
            }
        }
    }
    if (!(d->flags & 1)) {
        d->mask = 0;
        goto reply;
    }
    memset(lens, 0, sizeof lens);
    total = 0;
    for (i = 0; i < 16; i++) {
        n = 0;
        if ((unsigned)d->mask >> i & 1) {
            const unsigned char **p = md.h.str;
            p += i;
            s = *p;
            strs[i] = s;
            if (s) {
                r = utf8_decode(s, 4, &c);
                if (r > 0) {
                    s += r;
                    if (c == 0xfeff)
                        strs[i] = s;
                    while ((r = utf8_decode(s, 4, 0)) > 0)
                        s += r;
                }
                if (r == 0)
                    n = s - strs[i] + 1;
                else
                    io_log(0, 3, msg_bad_utf8, i);
            } else {
                const unsigned **w = md.wstr;
                const unsigned *u = w[i];

                if (u) {
                    while ((r = utf8_encode(&u, 0)) > 0)
                        n += r;
                    if (r == 0) {
                        n++;
                        total += n;
                    } else {
                        n = 0;
                        io_log(0, 3, msg_bad_utf32, i);
                    }
                }
            }
            if (n == 0)
                d->mask &= ~(1 << i);
        }
        lens[i] = n;
    }
    if (total) {
        buf = malloc(total);
        if (buf == 0) {
            if (f->fn[19])
                f->fn[19](o->h, h, &md, md.wstr);
            io_log(0, 2, msg_md_nomem);
            return 12;
        }
        out = buf;
    }
    for (i = 0; i < 16; i++) {
        n = lens[i];
        if (n) {
            s = strs[i];
            if (s == 0) {
                const unsigned *u = md.wstr[i];

                s = out;
                while ((r = utf8_encode(&u, out)) != 0)
                    out += r;
                out++;
            }
            {
                struct md_iov *io = (struct md_iov *)((char *)&md + k * sizeof *io + 88);
                io->base = s;
                io->len = n;
            }
            k++;
        }
    }
reply:
    sum = 0;
    for (i = 1; i < k; i++)
        sum += ((struct md_iov *)((char *)&md + i * sizeof(struct md_iov) + 88))->len;
    if (sum > d->limit)
        k = 1;
    d->limit = sum;
    MsgReplyv(ctp->rcvid, 0, md.iov, k);
    free(buf);
    if (f->fn[19])
        f->fn[19](o->h, h, &md, md.wstr);
    return 0x80000000;
}
