/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2SbC1EPKv=0x08609b1c _ZN2SbD1Ev=0x08609ae0 */
struct Sb {
    Sb(const void *p);
    ~Sb();
    int m[3];
};
void *sbAssign(void *dst, const Sb &src) __asm__("FUN_08609dd0");
struct Pin {
    char pad[28];
    char *m28;
};
const void *get108699518(void *p) __asm__("FUN_0875e6d8");
int get208699518(void *p) __asm__("FUN_0875e6f4");
struct P08699518 {
    char pad[64];
    Pin in;
    void a(void *out, int *res) __asm__("FUN_08699518");
};
void P08699518::a(void *out, int *res)
{
    sbAssign(out, Sb(get108699518(in.m28 + 2528)));
    *res = get208699518(in.m28 + 2528);
}
