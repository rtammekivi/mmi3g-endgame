/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUpPattern {
    const char *str;
    int result;
};

struct DialUpMatch {
    struct DialUpPattern *pat;
    unsigned int len;
    unsigned int pos;
};

struct DialUpFdSet {
    int bits[8];
};

struct DialUpTimeval {
    int sec;
    long usec;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int select(int n, struct DialUpFdSet *r, struct DialUpFdSet *w, struct DialUpFdSet *e, struct DialUpTimeval *tv) __asm__("FUN_08047318");
int read(int fd, void *buf, unsigned int n) __asm__("FUN_08047d28");
void *internStarRec_PAL_realloc(void *p, unsigned n) __asm__("FUN_080488f8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int DialUp_Expect(int fd, int timeout, struct DialUpPattern *pat, unsigned int patSize, char **buf, unsigned int *len) __asm__("FUN_081618c4");

int DialUp_Expect(int fd, int timeout, struct DialUpPattern *pat, unsigned int patSize, char **buf, unsigned int *len)
{
    struct DialUpFdSet fds;
    char rbuf[64];
    struct DialUpTimeval tv;
    int ret;
    unsigned int n;
    unsigned int cap;
    struct DialUpMatch *match;
    struct DialUpMatch *m;
    unsigned int i;
    int k;
    int r;
    char *p;

    cap = 0;
    n = patSize / sizeof(struct DialUpPattern);
    if (buf != 0 && len != 0) {
        *buf = 0;
        *len = 0;
    }
    match = internStarRec_PAL_malloc(n * sizeof(struct DialUpMatch));
    if (match == 0)
        return 5;
    for (i = 0; i < n; i++) {
        match[i].pat = &pat[i];
        match[i].len = StarRec_PAL_strlen(pat[i].str);
        match[i].pos = 0;
    }
    do {
        memset(&fds, 0, sizeof(fds));
        fds.bits[fd / (sizeof(int) * 8)] |= 1 << (fd % (sizeof(int) * 8));
        tv.sec = timeout;
        tv.usec = 0;
        ret = select(fd + 1, &fds, 0, 0, &tv);
        if (ret <= 0)
            break;
        r = read(fd, rbuf, sizeof(rbuf) - 1);
        if (r == -1)
            break;
        if (buf != 0 && len != 0) {
            if (*len + r > cap) {
                cap += 64;
                p = internStarRec_PAL_realloc(*buf, cap);
                if (p == 0) {
                    internStarRec_PAL_free(match);
                    if (*buf != 0)
                        internStarRec_PAL_free(*buf);
                    return 5;
                }
                *buf = p;
            }
            StarRec_PAL_memcpy(*buf + *len, rbuf, r);
            *len += r;
        }
        for (k = 0; k < r; k++) {
            for (i = 0; i < n; i++) {
                m = &match[i];
                if (rbuf[k] == m->pat->str[m->pos]) {
                    m->pos++;
                    if (m->len == m->pos) {
                        internStarRec_PAL_free(match);
                        return m->pat->result;
                    }
                } else
                    m->pos = 0;
            }
        }
    } while (ret > 0);
    internStarRec_PAL_free(match);
    if (buf != 0 && len != 0 && *buf != 0)
        internStarRec_PAL_free(*buf);
    return ret == 0 ? 1 : 5;
}
