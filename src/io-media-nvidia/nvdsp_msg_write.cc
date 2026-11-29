/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: devctl=0x08045690 memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" int devctl(int fd, int cmd, void *data, int n, int *info);

union nvdsp_msg {
    char raw[0x2008];
    struct {
        char data[0x2000];
        int a;
        unsigned int len;
    } s;
};

int nvdsp_msg_write(int fd, const char *src, int a, unsigned int n) __asm__("FUN_08157de0");
int nvdsp_msg_write(int fd, const char *src, int a, unsigned int n)
{
    nvdsp_msg m;
    int err = 0;
    unsigned int i;
    m.s.a = a;
    m.s.len = 0x2000;
    for (i = 0; i < n >> 13; i++) {
        memcpy(m.s.data, src + i * 0x2000, m.s.len);
        if (devctl(fd, 0xa0080105, &m, sizeof m, 0) == -1) {
            err = 1;
            break;
        }
        m.s.a += m.s.len;
    }
    if (__builtin_expect(err, 0))
        return err;
    unsigned int rem = n & 0x1fff;
    if (rem) {
        m.s.len = rem;
        memcpy(m.s.data, src + (i << 13), rem);
        if (devctl(fd, 0xa0080105, &m, sizeof m, 0) == -1)
            err = 1;
    }
    return err;
}
