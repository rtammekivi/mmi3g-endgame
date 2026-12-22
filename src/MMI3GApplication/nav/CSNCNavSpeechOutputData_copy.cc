/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CNavValue8e3b8acC1Ei=0x08e3b8ac _ZN16CNavValue81da55cC1Ev=0x081da55c _ZN17CNavFunctionStateC1Ev=0x08e3bfb4 _ZN12CProxyHandleC1Ev=0x08defd08 _ZN16CNavValue8e3274cC1Ei=0x08e3274c _ZN23CSNCNavSpeechOutputDataC1ERKS_=0x081cf55c __movstrSI12_i4=0x0804d180 */
#include "CSNCNavSpeechOutputData.h"

CSNCNavSpeechOutputData::CSNCNavSpeechOutputData(const CSNCNavSpeechOutputData &other)
{
    m_0 = other.m_0;
    m_48 = other.m_48;
    m_52 = other.m_52;
    m_64 = other.m_64;
    m_72 = other.m_72;
    m_76 = other.m_76;
    m_88 = other.m_88;
    m_152 = other.m_152;
    m_154 = other.m_154;
    m_156 = other.m_156;
    m_160 = other.m_160;
    m_164 = other.m_164;
}
