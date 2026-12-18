/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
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
