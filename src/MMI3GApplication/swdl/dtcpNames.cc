/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
extern const char s_dtcpFunctionNamef00[] __asm__("s_095d0688");
extern const char s_dtcpFunctionNamef01[] __asm__("s_095d069c");
extern const char s_dtcpFunctionNamef02[] __asm__("s_095d0670");
extern const char s_dtcpFunctionNamef03[] __asm__("s_095d06a8");
extern const char s_dtcpFunctionNamef05[] __asm__("s_095d06c0");
extern const char s_dtcpFunctionNamef06[] __asm__("s_095d0664");
extern const char s_dtcpFunctionNamef07[] __asm__("s_095d06dc");
extern const char s_dtcpFunctionNamefa0[] __asm__("s_095d06ec");
extern const char s_dtcpFunctionNamefa1[] __asm__("s_095d06cc");
extern const char s_dtcpFunctionNamefa2[] __asm__("s_095d0710");
extern const char s_dtcpFunctionNamefa4[] __asm__("s_095d0700");
extern const char s_dtcpFunctionNamefa5[] __asm__("s_095d0720");
extern const char s_dtcpFunctionNameUnknown[] __asm__("s_095d0734");

const char *dtcpFunctionName(int value) __asm__("FUN_086f0858");
const char *dtcpFunctionName(int value)
{
    switch (value) {
    case 0xf00:
        return s_dtcpFunctionNamef00;
    case 0xf01:
        return s_dtcpFunctionNamef01;
    case 0xf02:
        return s_dtcpFunctionNamef02;
    case 0xf03:
        return s_dtcpFunctionNamef03;
    case 0xf05:
        return s_dtcpFunctionNamef05;
    case 0xf06:
        return s_dtcpFunctionNamef06;
    case 0xf07:
        return s_dtcpFunctionNamef07;
    case 0xfa0:
        return s_dtcpFunctionNamefa0;
    case 0xfa1:
        return s_dtcpFunctionNamefa1;
    case 0xfa2:
        return s_dtcpFunctionNamefa2;
    case 0xfa4:
        return s_dtcpFunctionNamefa4;
    case 0xfa5:
        return s_dtcpFunctionNamefa5;
    default:
        return s_dtcpFunctionNameUnknown;
    }
}

extern const char s_dtcpOperationName0[] __asm__("s_095d0750");
extern const char s_dtcpOperationName1[] __asm__("s_095d075c");
extern const char s_dtcpOperationName2[] __asm__("s_095d0760");
extern const char s_dtcpOperationNamec[] __asm__("s_095d0774");
extern const char s_dtcpOperationNamef[] __asm__("s_095d0784");
extern const char s_dtcpOperationName6[] __asm__("s_095d078c");
extern const char s_dtcpOperationName7[] __asm__("s_095d079c");
extern const char s_dtcpOperationName8[] __asm__("s_095d07a8");
extern const char s_dtcpOperationName9[] __asm__("s_095d07b4");
extern const char s_dtcpOperationNamed[] __asm__("s_095d07c0");
extern const char s_dtcpOperationNameUnknown[] __asm__("s_095d07cc");

const char *dtcpOperationName(unsigned value) __asm__("FUN_086f092c");
const char *dtcpOperationName(unsigned value)
{
    switch (value) {
    case 0:
        return s_dtcpOperationName0;
    case 1:
        return s_dtcpOperationName1;
    case 2:
        return s_dtcpOperationName2;
    case 12:
        return s_dtcpOperationNamec;
    case 15:
        return s_dtcpOperationNamef;
    case 6:
        return s_dtcpOperationName6;
    case 7:
        return s_dtcpOperationName7;
    case 8:
        return s_dtcpOperationName8;
    case 9:
        return s_dtcpOperationName9;
    case 13:
        return s_dtcpOperationNamed;
    default:
        return s_dtcpOperationNameUnknown;
    }
}
