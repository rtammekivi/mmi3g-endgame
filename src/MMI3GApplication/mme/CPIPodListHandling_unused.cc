/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CIPodEntryIDListC1Ev=0x08787ffc _ZN16CIPodEntryIDListD1Ev=0x08788060 */
#include "CMediaQuery.h"

class CIPodEntryIDList {
public:
    CIPodEntryIDList();
    ~CIPodEntryIDList();
    const unsigned long long &operator[](int i) const __asm__("FUN_08788888");
    void append(const unsigned long long &id) __asm__("FUN_08789b58");
    int find(const unsigned long long &id) const __asm__("FUN_0878801a");
    void remove(int first, int last) __asm__("FUN_087889a4");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[2];
    unsigned long long m_default;
};

class CIPodSelectedEntries {
public:
    const unsigned long long &getRootID() const __asm__("FUN_08787e04");
    void removeAll(const unsigned long long &id) __asm__("FUN_08788a80");
};

struct SIPodListData {
    char m_0[116];
    CIPodSelectedEntries selected;
};

class CPIPodListHandling {
public:
    void removeUnusedEntries(const CFolderPath &old, const CFolderPath &current, const CFolderPath &requested)
        __asm__("FUN_08789b74");

private:
    int m_0[10];
    SIPodListData *m_data;
};

void CPIPodListHandling::removeUnusedEntries(const CFolderPath &old, const CFolderPath &current,
                                             const CFolderPath &requested)
{
    CIPodEntryIDList unused;
    int i;
    for (i = 0; i < old.size(); i++) {
        if (old[i].id != m_data->selected.getRootID())
            unused.append(old[i].id);
    }
    for (i = 0; i < current.size(); i++) {
        int at = unused.find(current[i].id);
        if (at >= 0)
            unused.remove(at, at);
    }
    for (i = 0; i < requested.size(); i++) {
        int at = unused.find(requested[i].id);
        if (at >= 0)
            unused.remove(at, at);
    }
    for (i = 0; i < unused.size(); i++)
        m_data->selected.removeAll(unused[i]);
}
