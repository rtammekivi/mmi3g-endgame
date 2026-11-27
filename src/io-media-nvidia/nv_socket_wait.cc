/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: select=0x080453b4 getuid=0x080452d0 getpwuid=0x08045a68 strcpy=0x08044fb8 strlen=0x08045d20 setsockopt=0x0804518c getsockopt=0x08045204 _ZdlPv=0x08045420 */
extern "C" {
struct fd_set {
    int fds_bits[8];
};
struct timeval {
    unsigned long tv_sec;
    int tv_usec;
};
struct passwd {
    char *pw_name;
};
int select(int n, fd_set *r, fd_set *w, fd_set *e, timeval *tv);
int getuid(void);
passwd *getpwuid(int uid);
char *strcpy(char *d, const char *s);
unsigned strlen(const char *s);
int setsockopt(int fd, int level, int name, const void *v, int len);
int getsockopt(int fd, int level, int name, void *v, int *len);
void _ZdlPv(void *p);
}

#define FD_SET(fd, p) ((p)->fds_bits[(fd) / (sizeof(int) * 8)] |= (1 << ((fd) % (sizeof(int) * 8))))
#define FD_ISSET(fd, p) ((p)->fds_bits[(fd) / (sizeof(int) * 8)] & (1 << ((fd) % (sizeof(int) * 8))))
#define FD_ZERO(p) __builtin_memset((p), 0, sizeof *(p))

struct NvSocket {
    void *vptr;
    int refs;
    int fd;
};

int nvsw_select(NvSocket *s, unsigned *flags, unsigned ms) __asm__("FUN_0816f260");
int nvsw_select(NvSocket *s, unsigned *flags, unsigned ms)
{
    fd_set rd, wr, ex;
    timeval tv;

    *flags = 0;
    unsigned sec = ms / 1000;
    tv.tv_sec = sec;
    tv.tv_usec = (ms - sec * 1000) * 1000;
    FD_ZERO(&rd);
    FD_ZERO(&wr);
    FD_ZERO(&ex);
    FD_SET(s->fd, &rd);
    FD_SET(s->fd, &wr);
    FD_SET(s->fd, &ex);
    if (select(s->fd + 1, &rd, &wr, &ex, &tv) == -1)
        return 0x8000000a;
    if (FD_ISSET(s->fd, &rd))
        *flags |= 1;
    if (FD_ISSET(s->fd, &wr))
        *flags |= 2;
    if (FD_ISSET(s->fd, &ex))
        *flags |= 4;
    return 0;
}

int nvsw_user_name(NvSocket *s, char *buf, unsigned *len) __asm__("FUN_0816f3c0");
int nvsw_user_name(NvSocket *s, char *buf, unsigned *len)
{
    strcpy(buf, getpwuid(getuid())->pw_name);
    *len = strlen(buf);
    return 1;
}

int nvsw_set_sndtimeo(NvSocket *s, unsigned ms) __asm__("FUN_0816f420");
int nvsw_set_sndtimeo(NvSocket *s, unsigned ms)
{
    timeval tv;

    unsigned sec = ms / 1000;
    tv.tv_sec = sec;
    tv.tv_usec = (ms - sec * 1000) * 1000;
    if (setsockopt(s->fd, 0xffff, 0x1005, &tv, 8))
        return 0x8000000a;
    return 0;
}

int nvsw_set_rcvtimeo(NvSocket *s, unsigned ms) __asm__("FUN_0816f480");
int nvsw_set_rcvtimeo(NvSocket *s, unsigned ms)
{
    timeval tv;

    unsigned sec = ms / 1000;
    tv.tv_sec = sec;
    tv.tv_usec = (ms - sec * 1000) * 1000;
    if (setsockopt(s->fd, 0xffff, 0x1006, &tv, 8))
        return 0x8000000a;
    return 0;
}

int nvsw_get_sndtimeo(NvSocket *s, unsigned *ms) __asm__("FUN_0816f4e0");
int nvsw_get_sndtimeo(NvSocket *s, unsigned *ms)
{
    timeval tv;
    int len = 8;

    if (getsockopt(s->fd, 0xffff, 0x1005, &tv, &len))
        return 0x8000000a;
    *ms = tv.tv_sec + tv.tv_usec / 1000 + 1000;
    return 0;
}

int nvsw_get_rcvtimeo(NvSocket *s, unsigned *ms) __asm__("FUN_0816f560");
int nvsw_get_rcvtimeo(NvSocket *s, unsigned *ms)
{
    timeval tv;
    int len = 8;

    if (getsockopt(s->fd, 0xffff, 0x1006, &tv, &len))
        return 0x8000000a;
    *ms = tv.tv_sec + tv.tv_usec / 1000 + 1000;
    return 0;
}

void nvsw_unk_dtor(void **p)
{
    *p = (void *)0x082a689c;
}

void nvsw_th_0816f600(char *p)
{
    nvsw_unk_dtor((void **)(p + *(int *)(*(char **)p - 20)));
}

void nvsw_unk_ddtor(void **p)
{
    *p = (void *)0x082a689c;
    _ZdlPv(p);
}

void nvsw_th_0816f640(char *p)
{
    nvsw_unk_ddtor((void **)(p + *(int *)(*(char **)p - 20)));
}

struct NvSocketObj;
struct NvSocketVt {
    void *v[3];
    void (*del)(NvSocketObj *o);
};
struct NvSocketObj {
    NvSocketVt *vt;
    unsigned long refs;
};

unsigned long nvsw_add_ref(NvSocketObj *o)
{
    return ++o->refs;
}

unsigned long nvsw_th_0816f680(char *p)
{
    return nvsw_add_ref((NvSocketObj *)(p + *(int *)(*(char **)p - 12)));
}

unsigned long nvsw_release(NvSocketObj *o) __asm__("FUN_0816f6a0");
unsigned long nvsw_release(NvSocketObj *o)
{
    unsigned long r = --o->refs;
    if (r == 0)
        if (o)
            o->vt->del(o);
    return r;
}

unsigned long nvsw_th_0816f6e0(char *p)
{
    return nvsw_release((NvSocketObj *)(p + *(int *)(*(char **)p - 16)));
}

int nvsw_ns_db40(char *p, int a, int b, int c) __asm__("FUN_0816db40");
int nvsw_ns_dc80(char *p, int a, int b, int c) __asm__("FUN_0816dc80");
int nvsw_ns_dde0(char *p, int a, int b, int c) __asm__("FUN_0816dde0");
int nvsw_ns_de20(char *p, int a, int b, int c) __asm__("FUN_0816de20");
int nvsw_ns_de40(char *p, int a, int b, int c) __asm__("FUN_0816de40");
int nvsw_ns_de60(char *p, unsigned short a, int b, int c) __asm__("FUN_0816de60");
int nvsw_ns_dec0(char *p, unsigned short a, int b, int c) __asm__("FUN_0816dec0");
int nvsw_ns_df60(char *p, int a, int b, int c) __asm__("FUN_0816df60");
int nvsw_ns_dfe0(char *p, int a, int b, int c) __asm__("FUN_0816dfe0");
int nvsw_ns_e060(char *p, int a, int b, int c) __asm__("FUN_0816e060");
int nvsw_ns_e080(char *p, int a, int b, int c) __asm__("FUN_0816e080");
int nvsw_ns_e0c0(char *p, int a, int b, int c) __asm__("FUN_0816e0c0");
int nvsw_ns_e100(char *p, int a, int b, int c) __asm__("FUN_0816e100");
int nvsw_ns_e120(char *p, int a, int b, int c) __asm__("FUN_0816e120");
int nvsw_ns_e160(char *p, int a, int b, int c) __asm__("FUN_0816e160");
int nvsw_ns_e1a0(char *p, unsigned short a, unsigned short b) __asm__("FUN_0816e1a0");
int nvsw_ns_e1e0(char *p, int a, int b, int c) __asm__("FUN_0816e1e0");
int nvsw_ns_e220(char *p, int a, int b, int c) __asm__("FUN_0816e220");
int nvsw_ns_e260(char *p, int a, int b, int c) __asm__("FUN_0816e260");
int nvsw_ns_e2c0(char *p, int a, int b, int c) __asm__("FUN_0816e2c0");
int nvsw_ns_e320(char *p, int a, int b, int c) __asm__("FUN_0816e320");
int nvsw_ns_e360(char *p, int a, int b, int c) __asm__("FUN_0816e360");
int nvsw_ns_e3c0(char *p, int a, int b, int c) __asm__("FUN_0816e3c0");
int nvsw_ns_e420(char *p, int a, int b, int c) __asm__("FUN_0816e420");
int nvsw_ns_e500(char *p, int a, int b, int c, int d, int e) __asm__("FUN_0816e500");
int nvsw_ns_e5c0(char *p, int a, int b, int c) __asm__("FUN_0816e5c0");
int nvsw_ns_e660(char *p, int a, int b, unsigned short c, int d, int e) __asm__("FUN_0816e660");
int nvsw_ns_e720(char *p, int a, int b, int c) __asm__("FUN_0816e720");
int nvsw_ns_e780(char *p, int a, int b, int c) __asm__("FUN_0816e780");
int nvsw_ns_e960(char *p, int a, int b, int c) __asm__("FUN_0816e960");
int nvsw_ns_e9a0(char *p, int a, int b, int c) __asm__("FUN_0816e9a0");
int nvsw_ns_e9e0(char *p, int a, int b, int c) __asm__("FUN_0816e9e0");
int nvsw_ns_ea20(char *p, int a, int b, int c) __asm__("FUN_0816ea20");
int nvsw_ns_ea40(char *p, int a, int b, int c) __asm__("FUN_0816ea40");
int nvsw_ns_ea80(char *p, int a, int b, int c) __asm__("FUN_0816ea80");
int nvsw_ns_eae0(char *p, int a, int b, int c) __asm__("FUN_0816eae0");
int nvsw_ns_eb20(char *p, int a, int b, int c) __asm__("FUN_0816eb20");
int nvsw_ns_eb60(char *p, int a, int b, int c) __asm__("FUN_0816eb60");
int nvsw_ns_eba0(char *p, int a, int b, int c) __asm__("FUN_0816eba0");
int nvsw_ns_ebe0(char *p, int a, int b, int c) __asm__("FUN_0816ebe0");
unsigned short nvsw_ns_ec00(char *p, unsigned short a) __asm__("FUN_0816ec00");
int nvsw_ns_ec20(char *p, int a, int b, int c) __asm__("FUN_0816ec20");
unsigned short nvsw_ns_ec40(char *p, unsigned short a) __asm__("FUN_0816ec40");
int nvsw_ns_ec60(char *p, int a, int b, int c) __asm__("FUN_0816ec60");
int nvsw_ns_eca0(char *p, int a, int b, int c) __asm__("FUN_0816eca0");
int nvsw_ns_ecc0(char *p, int a, int b, int c) __asm__("FUN_0816ecc0");
int nvsw_ns_ece0(char *p, int a, int b, int c) __asm__("FUN_0816ece0");
int nvsw_ns_ed80(char *p, int a, int b, int c) __asm__("FUN_0816ed80");
int nvsw_ns_ee40(char *p, int a, int b, int c) __asm__("FUN_0816ee40");
int nvsw_ns_ef00(char *p, int a, int b, int c) __asm__("FUN_0816ef00");
int nvsw_ns_efc0(char *p, int a, int b, int c, int d) __asm__("FUN_0816efc0");
int nvsw_ns_f260(char *p, int a, int b, int c) __asm__("FUN_0816f260");
int nvsw_ns_f3c0(char *p, int a, int b, int c) __asm__("FUN_0816f3c0");
int nvsw_ns_f420(char *p, int a, int b, int c) __asm__("FUN_0816f420");
int nvsw_ns_f480(char *p, int a, int b, int c) __asm__("FUN_0816f480");
int nvsw_ns_f4e0(char *p, int a, int b, int c) __asm__("FUN_0816f4e0");
int nvsw_ns_f560(char *p, int a, int b, int c) __asm__("FUN_0816f560");

int nvsw_th_0816f700(char *p, int a, int b, int c)
{
    return nvsw_ns_db40(p + *(int *)(*(char **)p - 20), a, b, c);
}

int nvsw_th_0816f720(char *p, int a, int b, int c)
{
    return nvsw_ns_dc80(p + *(int *)(*(char **)p - 20), a, b, c);
}

int nvsw_th_0816f740(char *p, int a, int b, int c)
{
    return nvsw_ns_dde0(p + *(int *)(*(char **)p - 28), a, b, c);
}

int nvsw_th_0816f760(char *p, int a, int b, int c)
{
    return nvsw_ns_de20(p + *(int *)(*(char **)p - 32), a, b, c);
}

int nvsw_th_0816f780(char *p, int a, int b, int c)
{
    return nvsw_ns_de40(p + *(int *)(*(char **)p - 36), a, b, c);
}

int nvsw_th_0816f7a0(char *p, unsigned short a, int b, int c)
{
    return nvsw_ns_de60(p + *(int *)(*(char **)p - 40), a, b, c);
}

int nvsw_th_0816f7c0(char *p, unsigned short a, int b, int c)
{
    return nvsw_ns_dec0(p + *(int *)(*(char **)p - 44), a, b, c);
}

int nvsw_th_0816f7e0(char *p, int a, int b, int c)
{
    return nvsw_ns_df60(p + *(int *)(*(char **)p - 48), a, b, c);
}

int nvsw_th_0816f800(char *p, int a, int b, int c)
{
    return nvsw_ns_dfe0(p + *(int *)(*(char **)p - 52), a, b, c);
}

int nvsw_th_0816f820(char *p, int a, int b, int c)
{
    return nvsw_ns_e060(p + *(int *)(*(char **)p - 56), a, b, c);
}

int nvsw_th_0816f840(char *p, int a, int b, int c)
{
    return nvsw_ns_e080(p + *(int *)(*(char **)p - 60), a, b, c);
}

int nvsw_th_0816f860(char *p, int a, int b, int c)
{
    return nvsw_ns_e0c0(p + *(int *)(*(char **)p - 64), a, b, c);
}

int nvsw_th_0816f880(char *p, int a, int b, int c)
{
    return nvsw_ns_e100(p + *(int *)(*(char **)p - 68), a, b, c);
}

int nvsw_th_0816f8a0(char *p, int a, int b, int c)
{
    return nvsw_ns_e120(p + *(int *)(*(char **)p - 72), a, b, c);
}

int nvsw_th_0816f8c0(char *p, int a, int b, int c)
{
    return nvsw_ns_e160(p + *(int *)(*(char **)p - 76), a, b, c);
}

int nvsw_th_0816f8e0(char *p, unsigned short a, unsigned short b)
{
    return nvsw_ns_e1a0(p + *(int *)(*(char **)p - 80), a, b);
}

int nvsw_th_0816f900(char *p, int a, int b, int c)
{
    return nvsw_ns_e1e0(p + *(int *)(*(char **)p - 84), a, b, c);
}

int nvsw_th_0816f920(char *p, int a, int b, int c)
{
    return nvsw_ns_e220(p + *(int *)(*(char **)p - 88), a, b, c);
}

int nvsw_th_0816f940(char *p, int a, int b, int c)
{
    return nvsw_ns_e260(p + *(int *)(*(char **)p - 92), a, b, c);
}

int nvsw_th_0816f960(char *p, int a, int b, int c)
{
    return nvsw_ns_e2c0(p + *(int *)(*(char **)p - 96), a, b, c);
}

int nvsw_th_0816f980(char *p, int a, int b, int c)
{
    return nvsw_ns_e320(p + *(int *)(*(char **)p - 100), a, b, c);
}

int nvsw_th_0816f9a0(char *p, int a, int b, int c)
{
    return nvsw_ns_e360(p + *(int *)(*(char **)p - 104), a, b, c);
}

int nvsw_th_0816f9c0(char *p, int a, int b, int c)
{
    return nvsw_ns_e3c0(p + *(int *)(*(char **)p - 108), a, b, c);
}

int nvsw_th_0816f9e0(char *p, int a, int b, int c)
{
    return nvsw_ns_e420(p + *(int *)(*(char **)p - 112), a, b, c);
}

int nvsw_th_0816fa00(char *p, int a, int b, int c, int d, int e) __asm__("FUN_0816fa00");
int nvsw_th_0816fa00(char *p, int a, int b, int c, int d, int e)
{
    return nvsw_ns_e500(p + *(int *)(*(char **)p - 116), a, b, c, d, e);
}

int nvsw_th_0816fa40(char *p, int a, int b, int c)
{
    return nvsw_ns_e5c0(p + *(int *)(*(char **)p - 120), a, b, c);
}

int nvsw_th_0816fa60(char *p, int a, int b, unsigned short c, int d, int e) __asm__("FUN_0816fa60");
int nvsw_th_0816fa60(char *p, int a, int b, unsigned short c, int d, int e)
{
    return nvsw_ns_e660(p + *(int *)(*(char **)p - 124), a, b, c, d, e);
}

int nvsw_th_0816faa0(char *p, int a, int b, int c)
{
    return nvsw_ns_e720(p + *(int *)(*(char **)p - 128), a, b, c);
}

int nvsw_th_0816fac0(char *p, int a, int b, int c)
{
    return nvsw_ns_e780(p + *(int *)(*(char **)p - 132), a, b, c);
}

int nvsw_th_0816fae0(char *p, int a, int b, int c)
{
    return nvsw_ns_e960(p + *(int *)(*(char **)p - 180), a, b, c);
}

int nvsw_th_0816fb00(char *p, int a, int b, int c)
{
    return nvsw_ns_e9a0(p + *(int *)(*(char **)p - 184), a, b, c);
}

int nvsw_th_0816fb20(char *p, int a, int b, int c)
{
    return nvsw_ns_e9e0(p + *(int *)(*(char **)p - 188), a, b, c);
}

int nvsw_th_0816fb40(char *p, int a, int b, int c)
{
    return nvsw_ns_ea20(p + *(int *)(*(char **)p - 192), a, b, c);
}

int nvsw_th_0816fb60(char *p, int a, int b, int c)
{
    return nvsw_ns_ea40(p + *(int *)(*(char **)p - 196), a, b, c);
}

int nvsw_th_0816fb80(char *p, int a, int b, int c)
{
    return nvsw_ns_ea80(p + *(int *)(*(char **)p - 200), a, b, c);
}

int nvsw_th_0816fba0(char *p, int a, int b, int c)
{
    return nvsw_ns_eae0(p + *(int *)(*(char **)p - 204), a, b, c);
}

int nvsw_th_0816fbc0(char *p, int a, int b, int c)
{
    return nvsw_ns_eb20(p + *(int *)(*(char **)p - 208), a, b, c);
}

int nvsw_th_0816fbe0(char *p, int a, int b, int c)
{
    return nvsw_ns_eb60(p + *(int *)(*(char **)p - 212), a, b, c);
}

int nvsw_th_0816fc00(char *p, int a, int b, int c)
{
    return nvsw_ns_eba0(p + *(int *)(*(char **)p - 216), a, b, c);
}

int nvsw_th_0816fc20(char *p, int a, int b, int c)
{
    return nvsw_ns_ebe0(p + *(int *)(*(char **)p - 220), a, b, c);
}

unsigned short nvsw_th_0816fc40(char *p, unsigned short a) __asm__("FUN_0816fc40");
unsigned short nvsw_th_0816fc40(char *p, unsigned short a)
{
    return nvsw_ns_ec00(p + *(int *)(*(char **)p - 224), a);
}

int nvsw_th_0816fc60(char *p, int a, int b, int c)
{
    return nvsw_ns_ec20(p + *(int *)(*(char **)p - 228), a, b, c);
}

unsigned short nvsw_th_0816fc80(char *p, unsigned short a) __asm__("FUN_0816fc80");
unsigned short nvsw_th_0816fc80(char *p, unsigned short a)
{
    return nvsw_ns_ec40(p + *(int *)(*(char **)p - 232), a);
}

int nvsw_th_0816fca0(char *p, int a, int b, int c)
{
    return nvsw_ns_ec60(p + *(int *)(*(char **)p - 176), a, b, c);
}

int nvsw_th_0816fcc0(char *p, int a, int b, int c)
{
    return nvsw_ns_eca0(p + *(int *)(*(char **)p - 136), a, b, c);
}

int nvsw_th_0816fce0(char *p, int a, int b, int c)
{
    return nvsw_ns_ecc0(p + *(int *)(*(char **)p - 236), a, b, c);
}

int nvsw_th_0816fd00(char *p, int a, int b, int c)
{
    return nvsw_ns_ece0(p + *(int *)(*(char **)p - 240), a, b, c);
}

int nvsw_th_0816fd20(char *p, int a, int b, int c)
{
    return nvsw_ns_ed80(p + *(int *)(*(char **)p - 140), a, b, c);
}

int nvsw_th_0816fd40(char *p, int a, int b, int c)
{
    return nvsw_ns_ee40(p + *(int *)(*(char **)p - 144), a, b, c);
}

int nvsw_th_0816fd60(char *p, int a, int b, int c)
{
    return nvsw_ns_ef00(p + *(int *)(*(char **)p - 148), a, b, c);
}

int nvsw_th_0816fd80(char *p, int a, int b, int c, int d) __asm__("FUN_0816fd80");
int nvsw_th_0816fd80(char *p, int a, int b, int c, int d)
{
    return nvsw_ns_efc0(p + *(int *)(*(char **)p - 152), a, b, c, d);
}

int nvsw_th_0816fdc0(char *p, int a, int b, int c)
{
    return nvsw_ns_f260(p + *(int *)(*(char **)p - 156), a, b, c);
}

int nvsw_th_0816fde0(char *p, int a, int b, int c)
{
    return nvsw_ns_f3c0(p + *(int *)(*(char **)p - 244), a, b, c);
}

int nvsw_th_0816fe00(char *p, int a, int b, int c)
{
    return nvsw_ns_f420(p + *(int *)(*(char **)p - 160), a, b, c);
}

int nvsw_th_0816fe20(char *p, int a, int b, int c)
{
    return nvsw_ns_f480(p + *(int *)(*(char **)p - 164), a, b, c);
}

int nvsw_th_0816fe40(char *p, int a, int b, int c)
{
    return nvsw_ns_f4e0(p + *(int *)(*(char **)p - 168), a, b, c);
}

int nvsw_th_0816fe60(char *p, int a, int b, int c)
{
    return nvsw_ns_f560(p + *(int *)(*(char **)p - 172), a, b, c);
}
