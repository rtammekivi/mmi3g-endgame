/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
struct CDiagBuffer {
    void addShort(unsigned short value) __asm__("FUN_08fd7054");
    void addLong(unsigned value) __asm__("FUN_08fd6fe4");
};

CDiagBuffer *createBuffer(int, int) __asm__("FUN_08fd6fa4");

struct CMemoryRange {
    unsigned address() const __asm__("FUN_086f5fc0");
    unsigned size() const __asm__("FUN_086f5fd0");
    int id() const __asm__("FUN_086f5fe0");
};

struct CMemoryRanges {
    int count() const { return m_count; }
    const CMemoryRange &at(int index) const __asm__("FUN_086f6208");
    int m_count;
};

extern CMemoryRanges s_ranges __asm__("d_09cf5c50");

struct CDiagHandler {
    int describeRanges(int, CDiagBuffer **result) __asm__("FUN_086f68d8");
};

int CDiagHandler::describeRanges(int, CDiagBuffer **result)
{
    int code = 2;
    *result = createBuffer(0, 0);
    if (*result) {
        int count = s_ranges.count();
        (*result)->addShort(count);
        for (int i = 0; i < count; i++) {
            (*result)->addShort(s_ranges.at(i).id());
            (*result)->addLong(s_ranges.at(i).address());
            (*result)->addLong(s_ranges.at(i).size());
        }
        code = 0;
    }
    return code;
}
