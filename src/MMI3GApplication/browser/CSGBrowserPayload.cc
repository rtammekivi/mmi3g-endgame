/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CBrowserVersionC1Ev=0x08c7aa10 _ZN13CBrowserStateC1Ev=0x08f663c4 _ZN18CBrowserFilterListC1Ev=0x08f6f5c0 _ZN18CBrowserEntryStateC1Ev=0x08f66aa0 _ZN17CBrowserSelectionC1Ev=0x08f66838 _ZN17CSGBrowserPayloadC1ER12CValueStream=0x08f6be34 */
#include "CBrowserState.h"

struct CBrowserVersion {
    CBrowserVersion();
    int m_value;
};

struct CBrowserFilterList {
    CBrowserFilterList();
    int m_values[12];
};

struct CBrowserEntryState {
    CBrowserEntryState();
    int m_values[67];
};

struct CBrowserSelection {
    CBrowserSelection();
    int m_values[23];
};

struct CSGBrowserPayload {
    CSGBrowserPayload(CValueStream &stream);

    CBrowserVersion m_0;
    CHBString m_4;
    int m_8;
    int m_12;
    CHBString m_16;
    CHBString m_20;
    int m_24;
    CHBString m_28;
    int m_32;
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    CBrowserState m_80;
    CBrowserFilterList m_548;
    CBrowserEntryState m_596;
    int m_864;
    int m_868;
    int m_872;
    int m_876;
    int m_880;
    int m_884;
    CHBString m_888;
    CHBString m_892;
    CHBString m_896;
    CHBString m_900;
    CHBString m_904;
    CHBString m_908;
    CHBString m_912;
    CHBString m_916;
    int m_920;
    int m_924;
    CBrowserSelection m_928;
    CHBString m_1020;
};

CValueStream &operator>>(CValueStream &stream, CSGBrowserPayload &payload) __asm__("FUN_08f6bb88");

CSGBrowserPayload::CSGBrowserPayload(CValueStream &stream)
{
    stream >> *this;
}
