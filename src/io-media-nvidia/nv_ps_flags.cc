/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvPsFlags {
    int x0[9];
    int x36;
    char pad40[0x150];
    NvPsFlags();
    ~NvPsFlags();
};

NvPsFlags::NvPsFlags()
{
    x36 = 0;
}

NvPsFlags::~NvPsFlags()
{
}

__asm__(".global FUN_08125020\n.set FUN_08125020, _ZN9NvPsFlagsC1Ev");
__asm__(".global FUN_08125060\n.set FUN_08125060, _ZN9NvPsFlagsD1Ev");
