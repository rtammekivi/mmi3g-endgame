/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN17CHBComponentEntryC1ERKS_=0x08071308 */
#pragma interface
#include "CHBString.h"

void **hbThreadSlot(int key) __asm__("FUN_08080f34");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char proxyMuxFile[] __asm__("s_093d4d54");
extern const char statusHead[] __asm__("s_093d4d64");
extern const char statusLine[] __asm__("s_093d4d94");

struct CHBThreadAddress {
    unsigned short thread() const { return m_thread; }
    int process() const { return m_process; }
    int m_process;
    unsigned short m_thread;
};

struct CHBComponentEntry {
    CHBComponentEntry(const CHBComponentEntry &other);
    const char *m_name;
    CHBThreadAddress m_address;
    int m_interface;
    int m_16[3];
};

class CHBComponentRegistry {
public:
    int count() const { return m_count; }
    CHBComponentEntry at(int i) const { return m_entries[i]; }

private:
    CHBComponentEntry *m_entries;
    int m_count;
};

class CHBProxyMux {
public:
    const CHBComponentRegistry &registry() const { return m_registry; }

private:
    int m_0[4];
    CHBComponentRegistry m_registry;
};

class CHBProxyMuxLocal {
public:
    CHBProxyMux *get() const { return (CHBProxyMux *)*hbThreadSlot(m_key); }

private:
    int m_0[3];
    int m_key;
};

extern CHBProxyMuxLocal proxyMux __asm__("d_09a6b35c");

void hbProxyStatus(CHBString &text) __asm__("FUN_08071350");
void hbProxyStatus(CHBString &text)
{
    if (!proxyMux.get()) {
        hbAssertFailed(331, proxyMuxFile);
    } else {
        CHBString line(statusHead);
        text = text + line;
        for (int i = 0; i < proxyMux.get()->registry().count(); i++) {
            CHBComponentEntry entry = proxyMux.get()->registry().at(i);
            line.format(statusLine, entry.m_name, entry.m_address.thread() | entry.m_interface << 16, entry.m_address.process());
            text = text + line;
        }
    }
}
