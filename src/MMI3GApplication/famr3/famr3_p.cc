/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2RbC1EPKc=0x08609af8 _ZN2RbC1ERKS_=0x08609b84 */
struct Rb {
    Rb(const char *s);
    Rb(const Rb &p);
    ~Rb();
    int m;
};
void ensure08698fd0(void *p) __asm__("FUN_08698e4c");
struct T08698fd0 {
    Rb get() __asm__("FUN_08698fd0");
};
Rb T08698fd0::get()
{
    ensure08698fd0(this);
    return *(Rb *)((char *)this + 28);
}

void ensure08699004(void *p) __asm__("FUN_08698e4c");
struct T08699004 {
    Rb get() __asm__("FUN_08699004");
};
Rb T08699004::get()
{
    ensure08699004(this);
    return *(Rb *)((char *)this + 40);
}
