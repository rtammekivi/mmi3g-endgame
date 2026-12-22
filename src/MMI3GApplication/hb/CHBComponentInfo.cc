/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBProcessC1Ev=0x08072630 _ZN10CHBChannelC1Ev=0x08073cdc _ZN16CHBThreadAddressC1Eti=0x08073d1c _ZN16CHBThreadAddressC1EPKc=0x08073cf8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c strcmp=0x0804bcd4 */
#include "CHBTrace.h"

extern "C" int strcmp(const char *a, const char *b);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int hbThreadId() __asm__("FUN_08083014");
int *hbThreadSlot(int key) __asm__("FUN_08080f34");
int hbCurrentThreadSlots() __asm__("FUN_08080fa0");
void hbRunComponentHook(const int &id) __asm__("FUN_0806ff70");
const char *const *hbComponentName(const int &id) __asm__("FUN_08074a88");
const char *const *hbLoaderProcessName() __asm__("FUN_08073e68");

extern const char componentInfoFile[] __asm__("s_093d509c");
extern const char accessDenied[] __asm__("s_093d50b4");
extern const char componentIs[] __asm__("s_093d5174");
extern const char wrongThread[] __asm__("s_093d5198");
extern const CHBTraceInfo accessTrace __asm__("d_09a6b484");
extern const CHBTraceInfo componentTrace __asm__("d_09a6b4a0");

struct CHBAddressValue {
    int m_process;
    int m_thread;
};

extern const CHBAddressValue unknownProcess __asm__("d_093d4e6c");
extern const CHBAddressValue unknownChannel __asm__("d_093d5094");

class CHBProcess : public CHBAddressValue {
public:
    CHBProcess();
};

CHBProcess::CHBProcess() : CHBAddressValue(unknownProcess)
{
}

class CHBChannel : public CHBAddressValue {
public:
    CHBChannel();
};

CHBChannel::CHBChannel() : CHBAddressValue(unknownChannel)
{
}

extern "C" void *memset(void *to, int value, unsigned size);

class CHBThreadAddress {
public:
    CHBThreadAddress(const char *text);
    CHBThreadAddress(unsigned short thread, int process);

private:
    int m_process;
    union {
        int m_4;
        unsigned short m_thread;
    };
};

void hbParseAddress(const char *text, CHBThreadAddress &address) __asm__("FUN_08073740");

CHBThreadAddress::CHBThreadAddress(const char *text)
{
    memset(this, 0, sizeof(*this));
    hbParseAddress(text, *this);
}

CHBThreadAddress::CHBThreadAddress(unsigned short thread, int process)
{
    memset(this, 0, sizeof(*this));
    m_thread = thread;
    m_process = process;
    if (thread == 0x7fff)
        m_process = -1;
}

class CHBNameOrder {
public:
    int compare(const char *const &a, const char *const &b) const __asm__("FUN_08073e10");
};

int CHBNameOrder::compare(const char *const &a, const char *const &b) const
{
    int order;
    if (a && b) {
        order = strcmp(a, b);
    } else {
        hbAssertFailed(199, componentInfoFile);
        order = a > b ? -1 : b > a;
    }
    return order;
}

class CHBThreadLocalId {
public:
    int get() const __asm__("FUN_08075410");

private:
    void assign(const int &id) __asm__("FUN_08063b48");
    void set(int id) { assign(id); }

    int m_0[3];
    int m_key;
};

extern CHBThreadLocalId currentComponent __asm__("d_09a6b490");

int CHBThreadLocalId::get() const
{
    int id = 0x7fff7fff;
    const int *slot = hbThreadSlot(m_key);
    if (slot)
        id = *slot;
    return id;
}

int hbCurrentComponent() __asm__("FUN_0807543c");
int hbCurrentComponent()
{
    int id = 0xffff7fff;
    bool local = hbCurrentThreadSlots() != 0;
    if (local)
        id = currentComponent.get();
    return id;
}

class CHBComponentIdList {
public:
    int indexOf(const int &id) const __asm__("FUN_08073e94");

private:
    int m_0[6];
};

struct CHBProcessInfo {
    const char *m_name;
    int m_4[46];
    CHBComponentIdList m_components;
};

const CHBProcessInfo *hbProcessInfo() __asm__("FUN_0804d424");

bool hbMayAccessObject(int id) __asm__("FUN_08074ad4");
bool hbMayAccessObject(int id)
{
    bool allowed = hbProcessInfo()->m_components.indexOf(id) != -1;
    if (!allowed) {
        CHBTrace trace(&accessTrace);
        const char *name = hbProcessInfo()->m_name;
        trace.error(accessDenied, id, name, hbCurrentComponent());
    }
    return allowed;
}
