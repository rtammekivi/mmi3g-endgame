/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct fpm_lock {
    int d[2];
    fpm_lock(void *m);
    ~fpm_lock();
};
__asm__(".set _ZN8fpm_lockC1EPv, FUN_08165640");
__asm__(".set _ZN8fpm_lockD1Ev, FUN_08165740");

struct FpmSpu {
    char pad[0x514];
    char mutex[8];
    char pad51c[0x524 - 0x51c];
    int x524;
    int x528;
    char pad52c[0x534 - 0x52c];
    unsigned start;
    unsigned end;
    char pad53c[0x53c - 0x53c];
    short x;
    short y;
    short w;
    short h;
    unsigned char c[8];
};

struct fpm_nibs {
    unsigned n0 : 4;
    unsigned n1 : 4;
    unsigned n2 : 4;
    unsigned n3 : 4;
    unsigned n4 : 4;
    unsigned n5 : 4;
    unsigned n6 : 4;
    int n7 : 4;
    fpm_nibs() {}
    fpm_nibs(const fpm_nibs &o) { *(unsigned *)this = *(const unsigned *)&o; }
};

void fpm_spu_update(FpmSpu *s) __asm__("FUN_080e1b80");

int fpm_set_rect(FpmSpu *s, unsigned start, unsigned end, int x, int y, int w, int h, fpm_nibs col) __asm__("FUN_08193b60");
int fpm_set_rect(FpmSpu * const s, unsigned start, const unsigned end, int x, int y, int w, int h, fpm_nibs col)
{
    fpm_lock l(s->mutex);
    __asm__ volatile ("" : : "r" (s));
    s->start = start / 90;
    s->end = end / 90;
    s->x = x;
    s->y = y;
    s->w = w;
    s->h = h;
    s->c[0] = col.n3;
    s->c[1] = col.n2;
    s->c[2] = col.n1;
    s->c[3] = col.n0;
    { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
    s->c[4] = col.n7;
    __asm__ volatile ("" : : "r" (s));
    s->c[5] = col.n6;
    __asm__ volatile ("" : : "r" (s));
    s->c[6] = col.n5;
    { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
    s->c[7] = col.n4;
    __asm__ volatile ("" : : "r" (s));
    s->x524 = 1;
    s->x528 = 1;
    fpm_spu_update(s);
    return 0;
}
