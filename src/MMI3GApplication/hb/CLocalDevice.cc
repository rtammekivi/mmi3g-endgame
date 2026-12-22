/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CIODevice.h"

class CHBMutex {
public:
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");
};

class CHBMutexGuard {
public:
    CHBMutexGuard(CHBMutex &mutex) : m_mutex(&mutex) { mutex.lock(); }
    ~CHBMutexGuard() { m_mutex->unlock(); }

private:
    CHBMutex *m_mutex;
};

class CLocalDevice {
public:
    virtual int status() = 0;
    virtual int open(const char *path, int flags) = 0;
    virtual int isOpen() = 0;
    virtual int close() = 0;
    virtual int read(void *data, int size, int timeout) = 0;
    virtual int write(const void *data, int size, int timeout) = 0;
    virtual int devctl(int command, void *data, int size, int *info, int timeout) = 0;
};

class CLocalDeviceMap {
public:
    int count() const { return m_count; }
    const int &keyAt(int index) const __asm__("FUN_0808276c");
    const CHBString &nameAt(int index) const __asm__("FUN_080827a4");

private:
    int m_count;
};

extern CHBMutex s_deviceLock __asm__("d_09a6b5bc");
extern CLocalDeviceMap s_devices __asm__("d_09a6b59c");

CLocalDevice *findLocalDevice(int *device) __asm__("FUN_08082970");
int hbLocalOpen(int *device, const char *path, int flags) __asm__("FUN_08082bd4");
int hbLocalStatus(int *device) __asm__("FUN_08082cb8");
int hbLocalControl(int *device, int command, void *data, int size, int *info, int timeout) __asm__("FUN_080829c8");

int hbLocalControl(int *device, int command, void *data, int size, int *info, int timeout)
{
    int result = 0;
    CHBMutexGuard guard(s_deviceLock);
    CLocalDevice *local = findLocalDevice(device);
    if (local)
        result = local->devctl(command, data, size, info, timeout);
    return result;
}

int hbLocalWrite(int *device, const void *data, int size, int timeout)
{
    int result = -1;
    CHBMutexGuard guard(s_deviceLock);
    CLocalDevice *local = findLocalDevice(device);
    if (local)
        result = local->write(data, size, timeout);
    return result;
}

int hbLocalRead(int *device, void *data, int size, int timeout)
{
    int result = -1;
    CHBMutexGuard guard(s_deviceLock);
    CLocalDevice *local = findLocalDevice(device);
    if (local)
        result = local->read(data, size, timeout);
    return result;
}

int hbLocalOpen(int *device, const char *path, int flags)
{
    int result = 0;
    *device = -1;
    if (s_devices.count() != 0) {
        CHBMutexGuard guard(s_deviceLock);
        int index = s_devices.count();
        while (index-- > 0) {
            if (s_devices.nameAt(index) == path) {
                *device = s_devices.keyAt(index);
                index = -1;
            }
        }
        CLocalDevice *local = findLocalDevice(device);
        if (local)
            result = local->open(path, flags);
    }
    return result;
}

int hbLocalStatus(int *device)
{
    CHBMutexGuard guard(s_deviceLock);
    int result = 3;
    CLocalDevice *local = findLocalDevice(device);
    if (local)
        result = local->status();
    return result;
}
