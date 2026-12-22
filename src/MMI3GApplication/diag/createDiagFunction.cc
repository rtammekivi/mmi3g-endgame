/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN16CDiagKeyFunctionC1EPvS0_=0x086f9338 _ZN18CDiagTimedFunctionC1EPvS0_=0x086f90c4 _ZN18CDiagStateFunctionC1EPvS0_=0x086f8ef4 _ZN18CDiagRangeFunctionC1EPvS0_=0x086f8a3c _ZN19CDiagModuleFunctionC1EPvS0_=0x086f7d40 _ZN19CDiagMemoryFunctionC1EPvS0_=0x086f6b04 */
typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size);

struct CDiagFunction {
    int m_0[2];
};

struct CDiagKeyFunction : public CDiagFunction {
    CDiagKeyFunction(void *owner, void *listener);
};

struct CDiagTimedFunction : public CDiagFunction {
    CDiagTimedFunction(void *owner, void *listener);
    int m_8[2];
};

struct CDiagStateFunction : public CDiagFunction {
    CDiagStateFunction(void *owner, void *listener);
    int m_8;
};

struct CDiagRangeFunction : public CDiagFunction {
    CDiagRangeFunction(void *owner, void *listener);
};

struct CDiagModuleFunction : public CDiagFunction {
    CDiagModuleFunction(void *owner, void *listener);
};

struct CDiagMemoryFunction : public CDiagFunction {
    CDiagMemoryFunction(void *owner, void *listener);
};

CDiagFunction *createDiagFunction(int, unsigned kind, void *listener, void *owner) __asm__("FUN_086f4d08");

CDiagFunction *createDiagFunction(int, unsigned kind, void *listener, void *owner)
{
    switch (kind) {
    case 0:
        return new CDiagKeyFunction(owner, listener);
    case 1:
        return new CDiagTimedFunction(owner, listener);
    case 2:
        return new CDiagStateFunction(owner, listener);
    case 3:
        return new CDiagRangeFunction(owner, listener);
    case 4:
        return new CDiagModuleFunction(owner, listener);
    case 5:
        return new CDiagMemoryFunction(owner, listener);
    default:
        return 0;
    }
}
