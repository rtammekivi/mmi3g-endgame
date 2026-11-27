/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: malloc=0x08045300 free=0x08045e64 strncmp=0x0804572c strrchr=0x080454f8 strnicmp=0x08045b70 */
void *malloc(unsigned);
void free(void *);
int strncmp(const char *, const char *, unsigned);
char *strrchr(const char *, int);
int strnicmp(const char *, const char *, unsigned);

extern const char s_id3[] __asm__("s_082a45ec");
extern const char s_mp1[] __asm__("s_082a45f0");
extern const char s_mp2[] __asm__("s_082a45f8");
extern const char s_mp3[] __asm__("s_082a4600");
extern const char s_mpa[] __asm__("s_082a4608");

struct strm_ops {
    int pad0[2];
    long long (*read)(void *, void *, long long);
};

struct strm {
    char *name;
    struct strm_ops *ops;
    int f8;
    void *h;
};

int FUN_0808fd00(void) __asm__("FUN_0808fd00");
int FUN_08090600(const char *, int, int *, const char *) __asm__("FUN_08090600");

int FUN_0808fd80(struct strm *st, int n)
{
    int score = 0;
    unsigned len;
    int tag, found;
    unsigned char *buf;
    char *ext;

    if (!n)
        n = FUN_0808fd00();
    len = n + 0xb44;
    buf = malloc(len);
    if (!buf) {
ret0:
        return 0;
    }
    len = st->ops->read(st->h, buf, len);
    if ((int)len <= 23 || (buf[0] == 0 && buf[1] == 0 && buf[2] == 1 && buf[3] == 0xba)) {
        free(buf);
        goto ret0;
    }
    if (!strncmp((char *)buf, s_id3, 3)) {
        found = 0;
        tag = (buf[6] << 21) | (buf[7] << 14)
            | (buf[8] << 7) | buf[9];
        tag += 10;
        if (buf[5] & 16)
            tag += 10;
        free(buf);
        if (tag <= 0x8000) {
            len = (tag + n + 7) & ~3;
            buf = malloc(len);
            if (!buf)
                goto ret0;
            len = st->ops->read(st->h, buf, len);
            if (len < tag + 24 || FUN_08090600((char *)buf + tag, len - tag, &found, 0)) {
                free(buf);
                goto ret0;
            }
            free(buf);
            return 80;
        }
        ext = strrchr(st->name, '.');
        if (ext && (!strnicmp(ext, s_mp1, 4) || !strnicmp(ext, s_mp2, 4)
                    || !strnicmp(ext, s_mp3, 4) || !strnicmp(ext, s_mpa, 4)))
            return 40;
        return 20;
    }
    if ((buf[0] == 0xff && (buf[1] & 0xf0) == 0xf0)
        || ((buf[1] & 0xf8) == 0xe0 && (((char *)buf)[1] & 6) == 2)) {
        score = 0;
        if (buf[1] & 6)
            score = 80;
    } else if (!FUN_08090600((char *)buf, len, 0, 0))
        score = 75;
    free(buf);
    return score;
}

int FUN_08090020(struct strm *st)
{
    return FUN_0808fd80(st, 0);
}
