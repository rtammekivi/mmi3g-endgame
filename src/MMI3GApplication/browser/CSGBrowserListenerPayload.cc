/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN25CSGBrowserListenerPayloadC1Ev=0x08f65898 _ZN25CSGBrowserListenerPayloadC1ER12CValueStream=0x08f65b14 */
#include "CHBString.h"

struct CValueStream;

struct CSGBrowserListenerPayload {
    CSGBrowserListenerPayload();
    CSGBrowserListenerPayload(CValueStream &stream);

    CHBString m_0;
    CHBString m_4;
    int m_8;
    int m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
    int m_28;
    int m_32;
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    CHBString m_48;
    int m_52;
    int m_56;
    CHBString m_60;
    CHBString m_64;
    CHBString m_68;
    int m_72;
    int m_76;
    int m_80;
    int m_84;
    int m_88;
    int m_92;
    int m_96;
    int m_100;
    CHBString m_104;
    int m_108;
    int m_112;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    int m_132;
    int m_136;
    int m_140;
    int m_144;
    CHBString m_148;
    int m_152;
    int m_156;
};

CValueStream &operator>>(CValueStream &stream, CSGBrowserListenerPayload &payload) __asm__("FUN_08f65948");

CSGBrowserListenerPayload::CSGBrowserListenerPayload()
{
}

CSGBrowserListenerPayload::CSGBrowserListenerPayload(CValueStream &stream)
{
    stream >> *this;
}
