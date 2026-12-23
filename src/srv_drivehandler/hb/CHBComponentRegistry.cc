/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08050088 _ZN9CHBStringC1ERKS_=0x08050474 _ZN9CHBStringD1Ev=0x0804fd4c _ZN15CHBFormatStringC1EPKcz=0x080494e8 _ZN15CHBFormatStringD1Ev=0x0804931c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _Znaj=0x080550c8 */
#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"

extern "C" unsigned strlen(const char *text);
extern "C" int strcmp(const char *a, const char *b);
extern "C" int sprintf(char *text, const char *format, ...);
extern "C" unsigned __stackavail();
#define alloca(size) ((((size) + 3) & ~3) < __stackavail() ? __builtin_alloca(size) : 0)
char *hbFindLastCharacter(const char *text, int character) __asm__("FUN_08042b80");
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_08055810");
int hbThreadId() __asm__("FUN_08059818");
const char *const *hbProcessName() __asm__("FUN_08043804");
const char *const *hbLoaderProcessName() __asm__("FUN_0804caf0");
int hbMayAccessComponent(const char *const *process, int index) __asm__("FUN_0804cb4c");
int hbCurrentComponent() __asm__("FUN_0804da68");

extern const char registryFile[] __asm__("s_080762c8");
extern const char accessDenied[] __asm__("s_080762e4");
extern const char componentNotFound[] __asm__("s_08076314");
extern const char qualifiedNameFormat[] __asm__("s_08076328");
extern const char interfaceNotFound[] __asm__("s_08076330");
extern const CHBTraceInfo registryTrace __asm__("d_0808033c");
extern const CHBString emptyString __asm__("d_08080614");

class CHBThreadAddress {
public:
    CHBThreadAddress(int thread, int process);
    CHBThreadAddress(const CHBThreadAddress &other);
    bool operator==(const CHBThreadAddress &other) const __asm__("FUN_0804c938");
    bool operator!=(const CHBThreadAddress &other) const __asm__("FUN_080490a0");

    int thread() const { return m_thread; }

    int m_process;
    unsigned short m_thread;
};

extern const CHBThreadAddress noThread __asm__("d_08080504");

struct CHBComponentEntry {
    const char *m_name;
    CHBThreadAddress m_address;
    int m_interface;
    int m_16;
    int m_priority;
    int m_24;
};

class CHBIndexList {
public:
    void resize(int count, const int &fill) __asm__("FUN_080495e4");
    void append(const int &value) __asm__("FUN_08049750");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

CHBString hbQualifiedName(const char *component, const char *name) __asm__("FUN_0804933c");

class CHBComponentRegistry {
public:
    const CHBThreadAddress &address(const char *name) const __asm__("FUN_08049160");
    const CHBThreadAddress &address(const char *component, const char *name) const __asm__("FUN_08049448");
    const char *name(const CHBThreadAddress &address) const __asm__("FUN_08049268");
    int interface(const CHBThreadAddress &address) const __asm__("FUN_080492c0");
    int priority(const CHBThreadAddress &address) const __asm__("FUN_0804948c");
    void componentIndices(CHBIndexList &indices, const char *name, int interface) const __asm__("FUN_0804976c");

private:
    CHBComponentEntry *m_entries;
    int m_count;
};

const CHBThreadAddress &CHBComponentRegistry::address(const char *name) const
{
    const CHBThreadAddress *result = &noThread;
    const CHBComponentEntry *entries = m_entries;
    if (name) {
        int i = m_count;
        while (i-- > 0 && entries[i].m_name && strcmp(name, entries[i].m_name) != 0)
            ;
        if (i >= 0) {
            if (hbProcessName() != hbLoaderProcessName() && hbMayAccessComponent(hbProcessName(), i)) {
                CHBTrace trace(&registryTrace);
                const char *process = *hbProcessName();
                trace.error(accessDenied, name, process, hbCurrentComponent());
            }
            result = &entries[i].m_address;
        } else {
            CHBTrace trace(&registryTrace);
            trace.error(componentNotFound, name);
        }
    }
    return *result;
}

const char *CHBComponentRegistry::name(const CHBThreadAddress &address) const
{
    int i = m_count;
    const CHBComponentEntry *entries = m_entries;
    while (i-- > 0 && !(address == entries[i].m_address))
        ;
    return i >= 0 ? entries[i].m_name : 0;
}

int CHBComponentRegistry::interface(const CHBThreadAddress &address) const
{
    int count = m_count;
    const CHBComponentEntry *entries = m_entries;
    int i = count;
    while (i-- > 0 && address != entries[i].m_address)
        ;
    return i >= 0 ? entries[i].m_interface : -1;
}

CHBString hbQualifiedName(const char *component, const char *name)
{
    if (name == 0) {
        hbAssertFailed(195, registryFile);
    } else if (component == 0) {
        hbAssertFailed(195, registryFile);
    } else {
        char *allocated = 0;
        unsigned size = strlen(component) + strlen(name) + 2;
        char *stack = size ? (char *)alloca(size) : 0;
        char *text = stack;
        if (stack == 0) {
            allocated = new char[size];
            text = allocated;
        }
        sprintf(text, qualifiedNameFormat, component, name);
        text[size - 1] = 0;
        CHBString result(text);
        if (allocated)
            delete[] allocated;
        return result;
    }
    return emptyString;
}

int CHBComponentRegistry::priority(const CHBThreadAddress &address) const
{
    int i = m_count;
    const CHBComponentEntry *entries = m_entries;
    while (i-- > 0 && address != entries[i].m_address)
        ;
    return i >= 0 ? entries[i].m_priority : 0;
}

void CHBComponentRegistry::componentIndices(CHBIndexList &indices, const char *name, int interface) const
{
    indices.resize(0, int());
    int unnamed = name == 0;
    int invalid = interface < 0;
    if (invalid | unnamed) {
        hbAssertFailed(171, registryFile);
        return;
    }
    int i = m_count;
    const CHBComponentEntry *entries = m_entries;
    int thread = hbThreadId();
    while (i-- > 0) {
        if (interface == entries[i].m_interface && thread == entries[i].m_address.thread()) {
            const char *dot = hbFindLastCharacter(entries[i].m_name, '.');
            const char *shortName = dot ? dot + 1 : entries[i].m_name;
            if (strcmp(name, shortName) == 0)
                indices.append(int(entries[i].m_address.m_process));
        }
    }
    if (indices.count() <= 0) {
        CHBFormatString text(interfaceNotFound, name);
        hbCheckFailed(187, registryFile, text.c_str());
    }
}
