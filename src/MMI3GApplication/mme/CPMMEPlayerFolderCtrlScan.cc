/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceScanFind __asm__("d_09cf9de4");
extern const char msgScanNotReady[] __asm__("s_09610b54");

struct CPMMEScanElem {
    long long m_id;
    int m_value;
    unsigned long long m_stamp;
};

struct CPMMEScanList {
    CPMMEScanElem &operator[](int i) __asm__("FUN_0876f000");

    int m_count;
    int m_capacity;
    CPMMEScanElem *m_data;
    CPMMEScanElem m_default;
};

struct CPMMEScanOwner {
    char m_pad0[0xd8];
    CPMMEScanList m_list;
    char m_pad[0x108 - 0xd8 - sizeof(CPMMEScanList)];
    int m_state;
};

struct CPMMEPlayerFolderCtrlScan {
    long long findValue(const long long &id) __asm__("FUN_087ba524");

    char m_pad0[0x468];
    CPMMEScanOwner *m_owner;
};

long long CPMMEPlayerFolderCtrlScan::findValue(const long long &id)
{
    long long result = 0;
    CHBTrace trace(&traceScanFind);
    CPMMEScanOwner *owner = m_owner;
    CPMMEScanList &list = owner->m_list;
    if (owner->m_state == 2) {
        for (int i = 0; i < list.m_count; i++) {
            if (list[i].m_id == id) {
                result = list[i].m_value;
                break;
            }
        }
    } else {
        trace.warning(msgScanNotReady);
    }
    return result;
}
