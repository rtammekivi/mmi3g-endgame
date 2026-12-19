/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4LockC1EPv=0x086eb0e4 _ZN4LockD1Ev=0x086eb108 */
struct Lock {
    Lock(void *m);
    ~Lock();
    int b[2];
};
unsigned long long now086d81a0(int z) __asm__("FUN_080807f0");
struct U086d81a0 {
    char pad[76];
    void *m76;
    long long ms() __asm__("FUN_086d81a0");
};
long long U086d81a0::ms()
{
    Lock l(m76);
    return now086d81a0(0) * 1000;
}
