/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Znaj=0x080550c8 _ZN17CHBInterfaceWatchC1Ev=0x08049df0 _ZN17CHBInterfaceWatchC1ERK16CHBThreadAddressi=0x08049d90 _ZN17CHBInterfaceWatchaSERKS_=0x08049e48 _Z10hbListCopyI17CHBInterfaceWatchEvPT_PKS1_i=0x0804a0b8 _ZN7CHBListI17CHBInterfaceWatchE6insertEiiPKS0_=0x0804a1f4 _ZN7CHBListI17CHBInterfaceWatchE7squeezeEv=0x0804a134 _ZN16CHBThreadAddressC1Eti=0x0804c9a4 _ZN9CHBStringD1Ev=0x0804fd4c */
#include "CHBList.h"
#define CHBSTRING_IMPL
#include "CHBString.h"

struct CHBThreadAddress {
    CHBThreadAddress(unsigned short thread, int process);
    CHBThreadAddress(const CHBThreadAddress &other);
    bool operator!=(const CHBThreadAddress &other) const __asm__("FUN_080490a0");

    int m_process;
    unsigned short m_thread;
};

extern const CHBThreadAddress noThread __asm__("d_08080504");

struct CHBInterfaceWatch {
    CHBInterfaceWatch();
    CHBInterfaceWatch(const CHBThreadAddress &address, int event);
    ~CHBInterfaceWatch() {}
    CHBInterfaceWatch &operator=(const CHBInterfaceWatch &other);

    int m_process;
    int m_thread;
    int m_event;
};
extern template void CHBList<CHBInterfaceWatch>::insert(int index, int n, const CHBInterfaceWatch *values);
extern template void CHBList<CHBInterfaceWatch>::squeeze();

class CHBMutex {
public:
    void lock() __asm__("FUN_080470d0");
    void unlock() __asm__("FUN_08047128");
};

class CHBMutexLock {
public:
    CHBMutexLock(CHBMutex &mutex) : m_mutex(&mutex) { m_mutex->lock(); }
    ~CHBMutexLock() { m_mutex->unlock(); }

private:
    CHBMutex *m_mutex;
};

int hbAddWatch(CHBList<CHBInterfaceWatch> &list, const CHBInterfaceWatch &watch) __asm__("FUN_0804a354");
void hbRemoveWatch(CHBList<CHBInterfaceWatch> &list, const CHBInterfaceWatch &watch) __asm__("FUN_0804a7e4");
void hbClearWatches(CHBList<CHBInterfaceWatch> &list) __asm__("FUN_0804a6d8");

class CHBComponentRegistry {
public:
    const CHBThreadAddress &address(const char *component, const char *name) const __asm__("FUN_08049448");
};

class CHBTraceParameter;
class CHBTraceCommand {
public:
    void argument(const CHBTraceParameter &parameter, int &value) const __asm__("FUN_08052e78");
    void argument(const CHBTraceParameter &parameter, CHBString &value) const __asm__("FUN_08052e98");
};

extern CHBMutex watchLock __asm__("d_08080358");
extern CHBList<CHBInterfaceWatch> watches __asm__("d_08080360");
extern CHBComponentRegistry *componentRegistry __asm__("d_0807f4ec");
extern const CHBTraceCommand addByAddress __asm__("d_08080464");
extern const CHBTraceParameter addThread __asm__("d_08080454");
extern const CHBTraceParameter addProcess __asm__("d_08080444");
extern const CHBTraceParameter addEvent __asm__("d_08080434");
extern const CHBTraceCommand addByName __asm__("d_080804b0");
extern const CHBTraceParameter addComponent __asm__("d_080804a0");
extern const CHBTraceParameter addInterface __asm__("d_08080490");
extern const CHBTraceParameter addNamedEvent __asm__("d_08080480");
extern const CHBTraceCommand removeByAddress __asm__("d_080803cc");
extern const CHBTraceParameter removeThread __asm__("d_080803bc");
extern const CHBTraceParameter removeProcess __asm__("d_080803ac");
extern const CHBTraceParameter removeEvent __asm__("d_0808039c");
extern const CHBTraceCommand removeByName __asm__("d_08080418");
extern const CHBTraceParameter removeComponent __asm__("d_08080408");
extern const CHBTraceParameter removeInterface __asm__("d_080803f8");
extern const CHBTraceParameter removeNamedEvent __asm__("d_080803e8");

int hbWatchAddress() __asm__("FUN_0804a3c8");
int hbWatchAddress()
{
    int thread = 0;
    int process = 0;
    int event = 0;
    addByAddress.argument(addThread, thread);
    addByAddress.argument(addProcess, process);
    addByAddress.argument(addEvent, event);
    CHBThreadAddress address(thread, process);
    CHBMutexLock lock(watchLock);
    hbAddWatch(watches, CHBInterfaceWatch(address, event));
    return 0;
}

bool hbWatchInterface(const CHBString &component, const CHBString &interface, int event) __asm__("FUN_0804a470");
bool hbWatchInterface(const CHBString &component, const CHBString &interface, int event)
{
    bool added = false;
    if (componentRegistry) {
        const CHBThreadAddress &address = componentRegistry->address(component.c_str(), interface.c_str());
        if (address != noThread) {
            CHBMutexLock lock(watchLock);
            hbAddWatch(watches, CHBInterfaceWatch(address, event));
            added = true;
        }
    }
    return added;
}

int hbWatchNamedInterface() __asm__("FUN_0804a50c");
int hbWatchNamedInterface()
{
    CHBString component;
    CHBString interface;
    int event = -1;
    addByName.argument(addComponent, component);
    addByName.argument(addInterface, interface);
    addByName.argument(addNamedEvent, event);
    return hbWatchInterface(component, interface, event) ? 0 : -1;
}

void hbClearInterfaceWatches() __asm__("FUN_0804a708");
void hbClearInterfaceWatches()
{
    CHBMutexLock lock(watchLock);
    hbClearWatches(watches);
    watches.squeeze();
}

int hbUnwatchAddress() __asm__("FUN_0804a81c");
int hbUnwatchAddress()
{
    int thread = 0;
    int process = 0;
    int event = 0;
    removeByAddress.argument(removeThread, thread);
    removeByAddress.argument(removeProcess, process);
    removeByAddress.argument(removeEvent, event);
    CHBThreadAddress address(thread, process);
    CHBMutexLock lock(watchLock);
    hbRemoveWatch(watches, CHBInterfaceWatch(address, event));
    return 0;
}

int hbUnwatchNamedInterface() __asm__("FUN_0804a8c4");
int hbUnwatchNamedInterface()
{
    CHBString component;
    CHBString interface;
    int event = -1;
    removeByName.argument(removeComponent, component);
    removeByName.argument(removeInterface, interface);
    removeByName.argument(removeNamedEvent, event);
    if (componentRegistry) {
        const CHBThreadAddress &address = componentRegistry->address(component.c_str(), interface.c_str());
        if (address != noThread) {
            CHBMutexLock lock(watchLock);
            hbRemoveWatch(watches, CHBInterfaceWatch(address, event));
            return 0;
        }
        return -1;
    }
    return -1;
}
