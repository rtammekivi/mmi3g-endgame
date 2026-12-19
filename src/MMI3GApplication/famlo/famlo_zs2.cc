/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9C0822c310D1Ev=0x0822c310 _ZTV9C0822c310=0x09423e68 _ZN9C082a70b0D1Ev=0x082a70b0 _ZTV9C082a70b0=0x09461038 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct E0822c310 {
    virtual ~E0822c310();
    char m[2072];
};
struct C0822c310 {
    virtual void k();
    virtual ~C0822c310();
    E0822c310 arr[8];
};
C0822c310::~C0822c310()
{
}

struct E082a70b0 {
    virtual ~E082a70b0();
    char m[1792];
};
struct C082a70b0 {
    virtual void k();
    virtual ~C082a70b0();
    E082a70b0 arr[8];
};
C082a70b0::~C082a70b0()
{
}
