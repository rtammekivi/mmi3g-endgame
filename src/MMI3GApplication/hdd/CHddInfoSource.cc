/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CHddInfoListC1Ei=0x085336bc _ZN12CHddInfoListD1Ev=0x084a65b4 _ZN13CHddInfoEntryC1Ev=0x08fb92c8 _ZN13CHddInfoEntryD1Ev=0x08fb935c _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 */
#define CHBSTRING_CAPACITY_CTOR
#include "CHddMgrInt.h"

class CHddInfoEntry {
public:
    CHddInfoEntry();
    ~CHddInfoEntry();

    CHBString m_name;
    CHBString m_value;
    int m_type;
};

class CHddInfoList {
public:
    CHddInfoList(int capacity);
    ~CHddInfoList();
    void append(const CHddInfoEntry &entry) __asm__("FUN_084a67f4");

private:
    int m_data[6];
};

class CHddInfoSource {
public:
    void updateInfo() __asm__("FUN_0853372c");

private:
    void setInfo(const CHddInfoList &list) __asm__("FUN_08fb9a54");

    int m_0[27];
    CHddMgrInt *m_manager;
    unsigned m_counter;
};

extern const char s_model[] __asm__("s_09551dc8");
extern const char s_serial[] __asm__("s_09551dd4");
extern const char s_firmware[] __asm__("s_09551de4");
extern const char s_initialising[] __asm__("s_09551df8");

void CHddInfoSource::updateInfo()
{
    CHddInfoList list(3);
    CHddInfoEntry entry;
    entry.m_type = 0;
    const CHddDriveIdentity &identity = m_manager->identity();
    if (m_manager->isIdentityValid() == 1) {
        entry.m_name = s_model;
        entry.m_value = identity.m_model;
        list.append(entry);
        entry.m_name = s_serial;
        entry.m_value = identity.m_serial;
        list.append(entry);
        entry.m_name = s_firmware;
        entry.m_value = identity.m_firmware;
        list.append(entry);
    } else {
        CHBString text(20);
        text.format(s_initialising, m_counter + 100);
        entry.m_name = s_model;
        entry.m_value = text;
        list.append(entry);
    }
    setInfo(list);
}
