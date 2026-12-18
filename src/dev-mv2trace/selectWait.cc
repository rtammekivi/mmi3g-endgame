/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9T0804c9505resetEi=0x0804c950 _ZN9T0804c9507timevalEv=0x0804c998 _Z11waitRead_ccii=0x0804cc08 _Z13waitRead_cc80ii=0x0804cc80 _Z14waitWrite_ccf8ii=0x0804ccf8 */

extern "C" int select(int n, void *readfds, void *writefds, void *exceptfds, void *timeout);
extern "C" void *memset(void *p, int c, unsigned int n);

struct F0804cc08 {
    unsigned int bits[8];
};

struct T0804c950 {
    unsigned long long m_start;
    unsigned long long m_timeout;
    int m_tv[2];
    void reset(int ms);
    void *timeval();
};

void T0804c950::reset(int ms)
{
    unsigned long long scale = 1000000;
    m_start = 0;
    m_timeout = ms * scale;
}

int waitRead_cc(int fd, int ms)
{
    F0804cc08 set;
    T0804c950 t;
    memset(&set, 0, sizeof(set));
    set.bits[(unsigned int)fd / 32] |= 1u << ((unsigned int)fd % 32);
    t.reset(ms);
    return select(fd + 1, &set, 0, 0, t.timeval());
}

int waitRead_cc80(int fd, int ms)
{
    F0804cc08 set;
    T0804c950 t;
    memset(&set, 0, sizeof(set));
    set.bits[(unsigned int)fd / 32] |= 1u << ((unsigned int)fd % 32);
    t.reset(ms);
    return select(fd + 1, &set, 0, 0, t.timeval());
}

int waitWrite_ccf8(int fd, int ms)
{
    F0804cc08 set;
    T0804c950 t;
    memset(&set, 0, sizeof(set));
    set.bits[(unsigned int)fd / 32] |= 1u << ((unsigned int)fd % 32);
    t.reset(ms);
    return select(fd + 1, 0, &set, 0, t.timeval());
}
