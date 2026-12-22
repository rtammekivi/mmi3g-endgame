/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN16CNavValue8e3ca5cC1Ev=0x08e3ca5c _ZN16CNavValue8defe44C1Ei=0x08defe44 _ZN16CNavValue81d59d4C1Ev=0x081d59d4 _ZN16CNavValue81d5a9cC1Ev=0x081d5a9c _ZN16CNavValue81d5c34C1Ev=0x081d5c34 _ZN16CNavValue81d5cdcC1Ev=0x081d5cdc _ZN16CNavValue81d5bccC1Ev=0x081d5bcc _ZN12CProxyHandleC1Ev=0x08defd08 _ZN21CNavSelectionCriteriaC1Ev=0x08e3a9fc _ZN13CHBByteBufferC1Ev=0x0807dd08 _ZN22CSNCNavPositioningDataC1ERKS_=0x081d707c __movstrSI12_i4=0x0804d180 */
#include "CSNCNavPositioningData.h"

CSNCNavPositioningData::CSNCNavPositioningData(const CSNCNavPositioningData &other)
{
    m_0 = other.m_0;
    m_48 = other.m_48;
    m_84 = other.m_84;
    m_90 = other.m_90;
    m_92 = other.m_92;
    m_132 = other.m_132;
    m_136 = other.m_136;
    m_180 = other.m_180;
    m_184 = other.m_184;
    m_240 = other.m_240;
    m_256 = other.m_256;
    m_268 = other.m_268;
    m_324 = other.m_324;
    m_328 = other.m_328;
    m_332 = other.m_332;
    m_336 = other.m_336;
}
