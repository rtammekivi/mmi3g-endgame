/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 */
void operator delete(void *);

extern char vt08530988[] __asm__("d_09550aec");
void a08530988(void *) __asm__("FUN_085339b8");
void b08530988(char *) __asm__("FUN_08539974");
void c08530988(char *) __asm__("FUN_085398ec");
void d08530988(char *) __asm__("FUN_0853a444");

void f08530988(char *self) __asm__("FUN_08530988");
void f08530988(char *self)
{
    char *s = self + 0x23c;
    void *o = *(void **)(s + 20);
    *(char **)self = vt08530988;
    if (o) {
        a08530988(o);
        operator delete(o);
    }
    *(void **)(s + 20) = 0;
    b08530988(self + 0x238);
    c08530988(self + 0x22c);
    d08530988(self);
    operator delete(self);
}
