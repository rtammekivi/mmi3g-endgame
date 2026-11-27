/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned n);

struct Lock {
    int d[2];
};
void lock_ctor(Lock *l, void *m) __asm__("FUN_08165640");
void lock_dtor(Lock *l) __asm__("FUN_08165740");

struct CNvSpy {
    char x0[0x88];
    char mutex[0x34];
    int xbc;
    int xc0;
    int xc4;
    unsigned char addr[5];
    int port;
};

int nv_spy_set_target(CNvSpy *s, int a, int b) __asm__("FUN_0816a020");
int nv_spy_set_target(CNvSpy *s, int a, int b)
{
    Lock l;
    lock_ctor(&l, s->mutex);
    s->xc4 = a;
    s->xc0 = b;
    lock_dtor(&l);
    return 0;
}

int nv_spy_get_target(CNvSpy *s, int *a, int *b) __asm__("FUN_0816a080");
int nv_spy_get_target(CNvSpy *s, int *a, int *b)
{
    Lock l;
    lock_ctor(&l, s->mutex);
    *a = s->xc4;
    *b = s->xc0;
    lock_dtor(&l);
    return 0;
}

int nv_spy_set_addr(CNvSpy *s, const unsigned char *addr, int port)
{
    memcpy(s->addr, addr, 5);
    s->port = port;
    return 0;
}

int nv_spy_get_addr(CNvSpy *s, unsigned char *addr, int *port)
{
    memcpy(addr, s->addr, 5);
    *port = s->port;
    return 0;
}
