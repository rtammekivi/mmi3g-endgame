/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: devctl=0x08045690 memcpy=0x0804524c fprintf=0x0804557c _Stderr=0x08380678 */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" int devctl(int fd, int cmd, void *data, int n, int *info);
extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];
extern const char s_no_subcmd[] __asm__("s_082b4aa4");
extern const char s_getExtraParamSize[] __asm__("s_082b4a78");

struct nvdsp_msg {
    char data[0x2000];
    int a;
    unsigned int len;
};

int nvdsp_msg_send(int fd, const void *src, int a, unsigned int n) __asm__("FUN_081581c0");
int nvdsp_msg_send(int fd, const void *src, int a, unsigned int n)
{
    nvdsp_msg m;
    int r = 0;
    m.a = a;
    if (n > 0x2000)
        n = 0x2000;
    m.len = n;
    memcpy(m.data, src, n);
    if (devctl(fd, 0xa0080107, &m, sizeof m, 0) == -1)
        r = 1;
    return r;
}

int nvdsp_msg_flush(int a, int b, int fd) __asm__("FUN_08158240");
int nvdsp_msg_flush(int a, int b, int fd)
{
    nvdsp_msg m;
    return devctl(fd, 0xa0080108, &m, sizeof m, 0) == -1;
}

int nvdsp_extra_param_size(const char *name, unsigned int sub, const unsigned short *t, int *extra) __asm__("FUN_08158280");
int nvdsp_extra_param_size(const char *name, unsigned int sub, const unsigned short *t, int *extra)
{
    for (; t[0]; t += 3) {
        if (t[0] == sub || t[0] == 0xffff) {
            if (extra)
                *extra = t[2] ? t[2] - t[1] : 0;
            return t[1];
        }
    }
    fprintf(_Stderr, s_no_subcmd, s_getExtraParamSize, name, sub);
    if (extra)
        *extra = 0;
    return 0;
}
