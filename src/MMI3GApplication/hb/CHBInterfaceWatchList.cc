/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN19CHBInterfaceWatchC1Ev=0x08070088 _ZN17CHBInterfaceWatchC1Ev=0x08070088 _ZN17CHBInterfaceWatchC1ERK16CHBThreadAddressi=0x08070028 _ZN17CHBInterfaceWatchaSERKS_=0x080700e0 _Z10hbListCopyI17CHBInterfaceWatchEvPT_PKS1_i=0x08070350 _ZN7CHBListI17CHBInterfaceWatchE6insertEiiPKS0_=0x0807048c _ZN7CHBListI17CHBInterfaceWatchE7squeezeEv=0x080703cc _ZN16CHBThreadAddressC1Eti=0x08073d1c _ZN9CHBStringC1Ev=0x08077ff8 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBList.h"
#define CHBSTRING_IMPL
#include "CHBString.h"

void *operator new[](__SIZE_TYPE__ size) throw();
void operator delete[](void *p);

struct CHBThreadAddress {
    CHBThreadAddress(unsigned short thread, int process);
    CHBThreadAddress(const CHBThreadAddress &other);
    bool operator!=(const CHBThreadAddress &other) const __asm__("FUN_0806d740");

    int m_process;
    unsigned short m_thread;
};

extern const CHBThreadAddress noThread __asm__("d_09a6b3b0");

struct CHBInterfaceWatch {
    CHBInterfaceWatch();
    CHBInterfaceWatch(const CHBThreadAddress &address, int event);
    ~CHBInterfaceWatch() {}
    CHBInterfaceWatch &operator=(const CHBInterfaceWatch &other);

    int m_process;
    int m_thread;
    int m_event;
};

template void CHBList<CHBInterfaceWatch>::squeeze();
template void CHBList<CHBInterfaceWatch>::insert(int index, int n, const CHBInterfaceWatch *values);

class CHBMutex {
public:
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");
};

class CHBMutexLock {
public:
    CHBMutexLock(CHBMutex &mutex) : m_mutex(&mutex) { m_mutex->lock(); }
    ~CHBMutexLock() { m_mutex->unlock(); }

private:
    CHBMutex *m_mutex;
};

int hbAddWatch(CHBList<CHBInterfaceWatch> &list, const CHBInterfaceWatch &watch) __asm__("FUN_080705ec");
void hbRemoveWatch(CHBList<CHBInterfaceWatch> &list, const CHBInterfaceWatch &watch) __asm__("FUN_08070a7c");
void hbClearWatches(CHBList<CHBInterfaceWatch> &list) __asm__("FUN_08070970");

class CHBComponentRegistry {
public:
    const CHBThreadAddress &address(const char *component, const char *name) const __asm__("FUN_0806dbb8");
};

class CHBTraceParameter;
class CHBTraceCommand {
public:
    void argument(const CHBTraceParameter &parameter, int &value) const __asm__("FUN_0807c07c");
    void argument(const CHBTraceParameter &parameter, CHBString &value) const __asm__("FUN_0807c09c");
};

extern CHBMutex watchLock __asm__("d_09a6b1dc");
extern CHBList<CHBInterfaceWatch> watches __asm__("d_09a6b1e4");
extern CHBComponentRegistry *componentRegistry __asm__("d_09a31274");
extern const CHBTraceCommand addByAddress __asm__("d_09a6b2e8");
extern const CHBTraceParameter addThread __asm__("d_09a6b2d8");
extern const CHBTraceParameter addProcess __asm__("d_09a6b2c8");
extern const CHBTraceParameter addEvent __asm__("d_09a6b2b8");
extern const CHBTraceCommand addByName __asm__("d_09a6b334");
extern const CHBTraceParameter addComponent __asm__("d_09a6b324");
extern const CHBTraceParameter addInterface __asm__("d_09a6b314");
extern const CHBTraceParameter addNamedEvent __asm__("d_09a6b304");
extern const CHBTraceCommand removeByAddress __asm__("d_09a6b250");
extern const CHBTraceParameter removeThread __asm__("d_09a6b240");
extern const CHBTraceParameter removeProcess __asm__("d_09a6b230");
extern const CHBTraceParameter removeEvent __asm__("d_09a6b220");
extern const CHBTraceCommand removeByName __asm__("d_09a6b29c");
extern const CHBTraceParameter removeComponent __asm__("d_09a6b28c");
extern const CHBTraceParameter removeInterface __asm__("d_09a6b27c");
extern const CHBTraceParameter removeNamedEvent __asm__("d_09a6b26c");

int hbWatchAddress() __asm__("FUN_08070660");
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

bool hbWatchInterface(const CHBString &component, const CHBString &interface, int event) __asm__("FUN_08070708");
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

int hbWatchNamedInterface() __asm__("FUN_080707a4");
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

void hbClearInterfaceWatches() __asm__("FUN_080709a0");
void hbClearInterfaceWatches()
{
    CHBMutexLock lock(watchLock);
    hbClearWatches(watches);
    watches.squeeze();
}

int hbUnwatchAddress() __asm__("FUN_08070ab4");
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

int hbUnwatchNamedInterface() __asm__("FUN_08070b5c");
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
