/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fno-gcse -fno-cse-skip-blocks */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN20CSwdlFlashStatisticsC1Ev=0x086e3288 _ZN20CSwdlFlashStatisticsD1Ev=0x086e32a4  */
#pragma interface

class CSwdlFlashStatistics {
public:
    CSwdlFlashStatistics();
    ~CSwdlFlashStatistics();
    void count(int result) __asm__("FUN_086e32d8");
    int result() const __asm__("FUN_086e3330");
    int m_0[3];
};

struct CSwdlDeviceState {
    int m_0[4];
    int m_isApplicationValid;
    int m_isLoaderValid;
};

struct CSwdlDeviceInfo {
    void setState(const CSwdlDeviceState &state) __asm__("FUN_086df45c");
    int m_0[15];
    int &loader() { return m_loader; }
    int &application() { return m_application; }
    int m_application;
    int m_loader;
    int m_result;
};

void CSwdlDeviceInfo::setState(const CSwdlDeviceState &state)
{
    if (m_loader != 2 && m_loader != 3)
        loader() = !state.m_isLoaderValid;
    if (m_application != 2 && m_application != 3)
        application() = !state.m_isApplicationValid;
    CSwdlFlashStatistics statistics;
    statistics.count(m_loader);
    statistics.count(m_application);
    m_result = statistics.result();
}
