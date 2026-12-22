/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN20CHBThreadAddressListC1Ev=0x0806ddec _ZN20CHBThreadAddressListD1Ev=0x0806db2c */
#pragma interface
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char componentRegistryFile[] __asm__("s_093d494c");
extern const char nameSeparator[] __asm__("s_093d49fc");

struct CHBThreadAddress {
    int m_process;
    unsigned short m_thread;
};

struct CHBComponentEntry {
    const char *m_name;
    CHBThreadAddress m_address;
    int m_12[4];
};

class CHBThreadAddressList {
public:
    CHBThreadAddressList();
    ~CHBThreadAddressList();
    void append(const CHBThreadAddress &address) __asm__("FUN_0806e3cc");
    int find(const CHBThreadAddress &address) const __asm__("FUN_0806db68");

private:
    int m_0[5];
};

class CHBStringList {
public:
    void clear() __asm__("FUN_0806e1c4");
    void append(const CHBString &text) __asm__("FUN_08064d54");
};

class CHBComponentRegistry {
public:
    void interfaces(const CHBString &component, CHBStringList &names) const __asm__("FUN_0806e3e8");

private:
    CHBComponentEntry *m_entries;
    int m_count;
};

void CHBComponentRegistry::interfaces(const CHBString &component, CHBStringList &names) const
{
    names.clear();
    if (component.isNull()) {
        hbAssertFailed(252, componentRegistryFile);
    } else {
        int i = m_count;
        const CHBComponentEntry *entries = m_entries;
        CHBThreadAddressList found;
        CHBString name;
        while (i-- > 0) {
            name = entries[i].m_name;
            CHBStringIterator at = name.findLast(nameSeparator);
            if ((name.mid(++at) == CHBString(component) && found.find(entries[i].m_address) < 0) != 0) {
                found.append(entries[i].m_address);
                at.advance(at, -1);
                names.append(name.left(at));
            }
        }
    }
}
