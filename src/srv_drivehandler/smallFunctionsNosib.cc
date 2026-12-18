/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9H0804ecfc4callEPviii=0x0804fbc4 */
struct CHBStream;
extern char vtable08075f4c[] __asm__("d_08075f4c");
void baseCtor0804e68c(char *self) __asm__("FUN_0804e68c");
void init08047e08(char *p, int a, int b) __asm__("FUN_08047e08");
CHBStream &read0804e768(char *self, CHBStream &s) __asm__("FUN_0804e768");
CHBStream &read08047860(CHBStream &s, short *v) __asm__("FUN_08047860");
CHBStream &read08047fd4(CHBStream &s, char *v) __asm__("FUN_08047fd4");

void ctor0804792c(char *self, CHBStream &s) __asm__("FUN_0804792c");
void ctor0804792c(char *self, CHBStream &s)
{
    baseCtor0804e68c(self);
    *(char **)self = vtable08075f4c;
    *(short *)(self + 20) = 0x7fff;
    init08047e08(self + 24, 0, 0);
    read08047fd4(read08047860(read0804e768(self, s), (short *)(self + 20)), self + 24);
}
struct A0804ecfc {
    int m0;
    int m4;
    int get4() const { return m4; }
};
struct H0804ecfc { void call(void *a, int c, int d, int e); };
struct B0804ecfc { char pad[64]; H0804ecfc h; void post(A0804ecfc *a, int c, int d) { h.call(a, c, d, a->get4()); } };
void fwd0804ecfc(A0804ecfc *a, char *b, int c, int d) __asm__("FUN_0804ecfc");
void fwd0804ecfc(A0804ecfc *a, char *b, int c, int d)
{
    ((B0804ecfc *)b)->post(a, c, d);
}
