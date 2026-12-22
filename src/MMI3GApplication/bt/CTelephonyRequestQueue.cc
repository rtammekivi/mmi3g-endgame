/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

class CIntList {
public:
    int count() const { return m_count; }
    const int &operator[](int i) const __asm__("FUN_084b4028");

private:
    int m_count;
    int m_4[3];
};

class CTriggerMap {
public:
    void insert(const int &trigger, const int &kind) __asm__("FUN_09219d28");

private:
    int m_0[7];
};

class CTelephonyRequestQueue {
public:
    int request(const int &kind, const int &operation, const int &type, const int &storage, const CIntList &entries,
                 const int &userData, const CHBString &name) __asm__("FUN_08983b6c");

private:
    void requestEntry(const int &on, const int &operation, const int &type, const int &storage, const int &entry,
                      const int &userData) __asm__("FUN_08983954");

    char m_0[16];
    CTriggerMap m_triggers;
    char m_44[260];
    int m_requests;
    CHBString m_name;
};

int CTelephonyRequestQueue::request(const int &kind, const int &operation, const int &type, const int &storage,
                                     const CIntList &entries, const int &userData, const CHBString &name)
{
    int trigger = 14;
    switch (operation) {
    case 0:
        trigger = 14;
        break;
    case 1:
        trigger = 15;
        break;
    case 2:
        trigger = 16;
        break;
    case 3:
        trigger = 17;
        break;
    case 4:
        trigger = 18;
        break;
    case 5:
        trigger = 19;
        break;
    }
    m_triggers.insert(trigger, kind);
    for (int i = 0; i < entries.count(); i++) {
        if (kind == 3) {
            const int &entry = entries[i];
            requestEntry(1, operation, type, storage, entry, userData);
        } else if (kind == 4) {
            const int &entry = entries[i];
            requestEntry(0, operation, type, storage, entry, userData);
        }
    }
    m_name = name;
    return ++m_requests;
}
