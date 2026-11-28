/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
void operator delete(void *p) throw();

extern const char gd_decode_c_vt[] __asm__("d_082bb18c");

struct gd_member {
    void Destroy() __asm__("thunk_FUN_081e5b40");
};

struct gd_dec {
    const void *vt;
    int x4;
    int x8;
    gd_member m;
};

void gd_decode_c_dtor1(gd_dec *d) __asm__("FUN_081e84c0");
void gd_decode_c_dtor0(gd_dec *d) __asm__("FUN_081e84e0");

void gd_decode_c_dtor1(gd_dec *d)
{
    d->vt = gd_decode_c_vt + 8;
    d->m.Destroy();
    __asm__ __volatile__("");
}

void gd_decode_c_dtor0(gd_dec *d)
{
    d->vt = gd_decode_c_vt + 8;
    d->m.Destroy();
    operator delete(d);
}
