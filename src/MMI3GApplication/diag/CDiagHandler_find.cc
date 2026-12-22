/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
struct CMemoryRange {
    unsigned address() const __asm__("FUN_086f5fc0");
    unsigned size() const __asm__("FUN_086f5fd0");
};

struct CMemoryRanges {
    int count() const { return m_count; }
    const CMemoryRange &at(int index) const __asm__("FUN_086f6208");
    int m_count;
};

extern CMemoryRanges s_ranges __asm__("d_09cf5c50");
extern CMemoryRanges s_modules __asm__("d_09cf5c6c");
extern CMemoryRanges s_blocks __asm__("d_09cf5c88");

struct CDiagHandler {
    int findRange(unsigned address, unsigned size) __asm__("FUN_086f6240");
    int findModule(unsigned address, unsigned size) __asm__("FUN_086f7288");
    int findBlock(unsigned address, unsigned size) __asm__("FUN_086f731c");
};

inline int findIn(CMemoryRanges &ranges, unsigned address, unsigned size)
{
    int result = -2;
    int count = ranges.count();
    for (int i = 0; i < count; i++) {
        unsigned start = ranges.at(i).address();
        unsigned length = ranges.at(i).size();
        if (address == start || (address > start && address < start + length)) {
            if (address + size > start + length) {
                result = -1;
                i = count;
            } else {
                result = i;
                i = count;
            }
        }
    }
    return result;
}

int CDiagHandler::findRange(unsigned address, unsigned size)
{
    return findIn(s_ranges, address, size);
}

int CDiagHandler::findModule(unsigned address, unsigned size)
{
    return findIn(s_modules, address, size);
}

int CDiagHandler::findBlock(unsigned address, unsigned size)
{
    return findIn(s_blocks, address, size);
}
