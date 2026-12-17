/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN25CBTConnectionHistoryEntryC1Ev=0x08489164 _ZN25CBTConnectionHistoryEntryD1Ev=0x08489188 _ZN20CBTConnectionHistoryC1Ev=0x0847fc84 _ZN20CBTConnectionHistoryD1Ev=0x084805a4 */
#include "CHBString.h"
#include "CHBTrace.h"

extern "C" {
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int strcmp(const char *a, const char *b);
char *strncpy(char *d, const char *s, unsigned n);
void *memcpy(void *d, const void *s, unsigned n);
void *memmove(void *d, const void *s, unsigned n);
}

class CHBStringList {
public:
    int count() const { return m_count; }
    const CHBString &operator[](int i) const __asm__("FUN_0806c590");

private:
    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
};

class CBTDevice {
public:
    CHBString getAddress() const __asm__("FUN_08f6e854");
    int setAddress(const CHBString &address) __asm__("FUN_08f6eac4");

private:
    int m_0[5];
};

struct CBTConnectionHistoryEntry {
    CBTConnectionHistoryEntry();
    ~CBTConnectionHistoryEntry();
    CBTDevice device;
    unsigned short uuid;
    unsigned short pad;
};

class CBTConnectionHistory {
public:
    CBTConnectionHistory();
    ~CBTConnectionHistory();
    void append(const CBTConnectionHistoryEntry &entry) __asm__("FUN_08480c28");

private:
    int m_count;
    int m_capacity;
    CBTConnectionHistoryEntry *m_data;
    CBTConnectionHistoryEntry m_default;
};

struct HistoryNameEntry {
    char addr[20];
    char service[36];
    unsigned short uuid;
};

static struct {
    unsigned count;
    unsigned owner;
} historyNamesLock __attribute__((section(".newdata"))) = { 0x80000000, 0xffffffff };

static HistoryNameEntry *historyNames;
static int historyNamesCount;
static int historyNamesCap;

extern const CHBTraceInfo traceSGBluetoothDevice __asm__("d_09cdc998");
extern const char msgRemoveHistoryEntry[] __asm__("s_0951ea48");
extern const char msgRespHistoryGet[] __asm__("s_0951ef4c");
extern const char msgUnknownHistoryService[] __asm__("s_0951efcc");

unsigned short idOf(const CHBString &name) __asm__("FUN_08485fe0");
CHBString nameOf(const unsigned short &id) __asm__("FUN_08486038");
int callRemoveConnectionHistoryEntry(void *gapApi, const CHBString &addr, const CHBString &service, void *cb)
    __asm__("FUN_084823e0");

void respConnectionHistoryGet(char *self, const CHBStringList &addressList, const CHBStringList &serviceList,
                              const int &error, int gcfResult) __asm__("FUN_08480c50");
void reqRemoveConnectionHistoryEntry(char *self, const CBTDevice &device, const unsigned short &uuid)
    __asm__("FUN_0847ff28");

static void historyNamesPush(const char *addr, const char *service, unsigned short uuid)
{
    pthread_mutex_lock(&historyNamesLock);
    if (historyNamesCount == historyNamesCap) {
        int newCap = historyNamesCap ? historyNamesCap * 2 : 32;
        HistoryNameEntry *next = new HistoryNameEntry[newCap];
        if (next != 0) {
            if (historyNames != 0) {
                memcpy(next, historyNames, historyNamesCount * sizeof(HistoryNameEntry));
                delete[] historyNames;
            }
            historyNames = next;
            historyNamesCap = newCap;
        }
    }
    if (historyNamesCount < historyNamesCap) {
        HistoryNameEntry &e = historyNames[historyNamesCount++];
        strncpy(e.addr, addr, sizeof(e.addr) - 1);
        e.addr[sizeof(e.addr) - 1] = 0;
        strncpy(e.service, service, sizeof(e.service) - 1);
        e.service[sizeof(e.service) - 1] = 0;
        e.uuid = uuid;
    }
    pthread_mutex_unlock(&historyNamesLock);
}

static int historyNamesTake(const char *addr, unsigned short uuid, char *out, unsigned outSize)
{
    int found = 0;
    pthread_mutex_lock(&historyNamesLock);
    for (int i = historyNamesCount - 1; i >= 0; i--) {
        if (historyNames[i].uuid == uuid && strcmp(historyNames[i].addr, addr) == 0) {
            strncpy(out, historyNames[i].service, outSize - 1);
            out[outSize - 1] = 0;
            if (i + 1 < historyNamesCount)
                memmove(&historyNames[i], &historyNames[i + 1],
                        (historyNamesCount - i - 1) * sizeof(HistoryNameEntry));
            historyNamesCount--;
            found = 1;
            break;
        }
    }
    pthread_mutex_unlock(&historyNamesLock);
    return found;
}

typedef void (*RespHistoryFn)(void *, const int &, CBTConnectionHistory &);

void respConnectionHistoryGet(char *self, const CHBStringList &addressList, const CHBStringList &serviceList,
                              const int &error, int gcfResult)
{
    CHBTrace trace(&traceSGBluetoothDevice);
    trace.info(msgRespHistoryGet, gcfResult, addressList.count(), serviceList.count(), error);
    CBTConnectionHistory hist;
    void *stub = self + 0xb0;
    void (**vtable)() = *(void (***)())stub;
    if (gcfResult != 0 || addressList.count() != serviceList.count()) {
        int err = 4;
        ((RespHistoryFn)vtable[16])(stub, err, hist);
        return;
    }
    pthread_mutex_lock(&historyNamesLock);
    historyNamesCount = 0;
    pthread_mutex_unlock(&historyNamesLock);
    for (int i = 0; i < addressList.count(); i++) {
        CBTConnectionHistoryEntry entry;
        entry.device.setAddress(addressList[i]);
        unsigned short uuid = idOf(serviceList[i]);
        entry.uuid = uuid;
        if (uuid != 0xffff) {
            hist.append(entry);
            historyNamesPush(addressList[i].c_str(), serviceList[i].c_str(), uuid);
        } else {
            trace.warning(msgUnknownHistoryService, serviceList[i].c_str(), addressList[i].c_str());
        }
    }
    ((RespHistoryFn)vtable[16])(stub, error, hist);
}

void reqRemoveConnectionHistoryEntry(char *self, const CBTDevice &device, const unsigned short &uuid)
{
    CHBTrace trace(&traceSGBluetoothDevice);
    trace.info(msgRemoveHistoryEntry);
    CHBString addr = device.getAddress();
    char saved[36];
    if (historyNamesTake(addr.c_str(), uuid, saved, sizeof(saved))) {
        CHBString service(saved);
        callRemoveConnectionHistoryEntry(self + 20, addr, service, 0);
    } else {
        CHBString service = nameOf(uuid);
        callRemoveConnectionHistoryEntry(self + 20, addr, service, 0);
    }
}
