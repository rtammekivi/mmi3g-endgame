/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN10CHBAddressC1ERK16CHBThreadAddressS2_=0x0806fe78 _ZN10CHBAddressD1Ev=0x0806b194 _ZN10CHBAddressC2ERK16CHBThreadAddressS2_=0x0806fe78 _ZN10CHBAddressD2Ev=0x0806b194 _ZN10CHBMessageC1ERK10CHBAddressiii=0x0806fb50 _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdaPv=0x0807e79c strlen=0x0804cc08 strcmp=0x0804bcd4 sprintf=0x0804bf58 __stackavail=0x0804a080 */
#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"

extern "C" unsigned strlen(const char *text);
extern "C" int strcmp(const char *a, const char *b);
extern "C" int sprintf(char *text, const char *format, ...);
extern "C" unsigned __stackavail();
#define alloca(size) ((((size) + 3) & ~3) < __stackavail() ? __builtin_alloca(size) : 0)
const char *hbFindCharacter(const char *text, int character, unsigned size) __asm__("FUN_0804ac6c");
char *hbFindLastCharacter(const char *text, int character) __asm__("FUN_0804a550");
int hbCompareMemory(const void *a, const void *b, unsigned size) __asm__("FUN_0804b44c");
void *operator new(__SIZE_TYPE__ size) throw();
void *operator new[](__SIZE_TYPE__ size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
int hbThreadId() __asm__("FUN_08083014");
const char *const *hbProcessName() __asm__("FUN_0804d424");
const char *const *hbLoaderProcessName() __asm__("FUN_08073e68");
int hbMayAccessComponent(const char *const *process, int index) __asm__("FUN_08073ec4");
int hbCurrentComponent() __asm__("FUN_0807543c");
int hbComponentIndex(const char *name) __asm__("FUN_0806d64c");

extern const char registryFile[] __asm__("s_093d494c");
extern const char accessDenied[] __asm__("s_093d4968");
extern const char componentNotFound[] __asm__("s_093d4998");
extern const char qualifiedNameFormat[] __asm__("s_093d49ac");
extern const char interfaceNotFound[] __asm__("s_093d49b4");
extern const CHBTraceInfo registryTrace __asm__("d_09a6b1b0");
extern const CHBString emptyString __asm__("d_09a6b4c0");

class CHBThreadAddress {
public:
    CHBThreadAddress(int thread, int process);
    bool operator==(const CHBThreadAddress &other) const __asm__("FUN_08073cb0");
    bool operator!=(const CHBThreadAddress &other) const __asm__("FUN_0806d740");

    int thread() const { return m_thread; }

    int m_process;
    unsigned short m_thread;
};

extern const CHBThreadAddress noThread __asm__("d_09a6b3b0");

class CHBAddress {
public:
    CHBAddress(const CHBThreadAddress &from, const CHBThreadAddress &to);
    ~CHBAddress();

private:
    CHBThreadAddress m_from;
    CHBThreadAddress m_to;
};

class CHBMessage {
public:
    CHBMessage(const CHBAddress &address, int id, int a, int b);
    virtual ~CHBMessage();
    virtual void vf8();
    virtual void send();

private:
    int m_4[13];
};

struct CHBComponentEntry {
    const char *m_name;
    CHBThreadAddress m_address;
    int m_interface;
    int m_16;
    int m_priority;
    int m_24;
};

struct CHBLocalAddress {
    CHBLocalAddress(const CHBComponentEntry *entries, int i) : m_self(hbThreadId(), 0), m_address(m_self, entries[i].m_address) {}
    operator const CHBAddress &() const { return m_address; }

    CHBThreadAddress m_self;
    CHBAddress m_address;
};

class CHBIndexList {
public:
    void resize(int count, const int &fill) __asm__("FUN_0806de7c");
    void append(const int &value) __asm__("FUN_0806dfe8");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

CHBString hbQualifiedName(const char *component, const char *name) __asm__("FUN_0806da20");
int hbComponentIndex(const char *component, const char *name) __asm__("FUN_0806d6c8");

class CHBComponentRegistry {
public:
    const CHBThreadAddress &address(const char *name) const __asm__("FUN_0806d844");
    const CHBThreadAddress &address(const char *component, const char *name) const __asm__("FUN_0806dbb8");
    const char *name(const CHBThreadAddress &address) const __asm__("FUN_0806d94c");
    int interface(const CHBThreadAddress &address) const __asm__("FUN_0806d9a4");
    int priority(const CHBThreadAddress &address) const __asm__("FUN_0806dbfc");
    bool notify(const char *component) const __asm__("FUN_0806dc58");
    void componentIndices(CHBIndexList &indices, const char *name, int interface) const __asm__("FUN_0806e004");

private:
    CHBComponentEntry *m_entries;
    int m_count;
};

int hbComponentIndex(const char *component, const char *name)
{
    CHBString qualified = hbQualifiedName(component, name);
    return hbComponentIndex(qualified.c_str());
}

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

const CHBThreadAddress &CHBComponentRegistry::address(const char *component, const char *name) const
{
    CHBString qualified = hbQualifiedName(component, name);
    return address(qualified.c_str());
}

int CHBComponentRegistry::priority(const CHBThreadAddress &address) const
{
    int i = m_count;
    const CHBComponentEntry *entries = m_entries;
    while (i-- > 0 && address != entries[i].m_address)
        ;
    return i >= 0 ? entries[i].m_priority : 0;
}

bool CHBComponentRegistry::notify(const char *component) const
{
    bool found = false;
    if (component) {
        int i = m_count;
        const CHBComponentEntry *entries = m_entries;
        while (!found && i > 0) {
            i--;
            const char *name = entries[i].m_name;
            unsigned length = strlen(name);
            const char *dot = hbFindCharacter(name, '.', length);
            if (dot)
                length = dot - name;
            if (strlen(component) == length)
                found = hbCompareMemory(component, entries[i].m_name, length) == 0;
        }
        if (found) {
            CHBLocalAddress address(entries, i);
            CHBMessage *message = new CHBMessage(address, 0x103, 0, 0);
            message->send();
        }
    }
    return found;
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
