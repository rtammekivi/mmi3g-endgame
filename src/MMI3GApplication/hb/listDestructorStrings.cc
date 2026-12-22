/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListI13NamedDabValueED1Ev=0x09168460 _ZN7CHBListI14NamedDabRecordED1Ev=0x0916cdd4 _ZN7CHBListI13NamedSmsEntryED1Ev=0x091a2cf8 */
#include "CHBString.h"
#include "CHBList.h"

struct NamedDabValue {
    int m_0;
    CHBString m_name;
};

struct NamedDabRecord {
    int m_0;
    CHBString m_name;
    int m_8;
};

struct NamedSmsEntry {
    int m_0;
    int m_4;
    CHBString m_name;
};

template CHBList<NamedDabValue>::~CHBList();
template CHBList<NamedDabRecord>::~CHBList();
template CHBList<NamedSmsEntry>::~CHBList();
