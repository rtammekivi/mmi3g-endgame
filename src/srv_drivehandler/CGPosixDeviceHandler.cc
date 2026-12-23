/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/srv_drivehandler/hb -Isrc/srv_drivehandler */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _Znwj=0x080550a0 _ZdlPv=0x08054dcc _ZTV20CGPosixDeviceHandler=0x0807b394 _ZN17CHBDeviceListenerD2Ev=0x0806efa4 _ZN15CLoaderInfoRingC1Ej=0x0806a73c _ZN15CLoaderInfoRingD1Ev=0x0806a6ec _ZN18CWaitingClientListD1Ev=0x0806a89c _ZN14CRingDirectoryD1Ev=0x0806a958 _ZN20CGPosixDeviceHandlerD1Ev=0x0806adc8 _ZN20CGPosixDeviceHandlerD0Ev=0x0806acf0 _ZN20CGPosixDeviceHandler7onCloseEP14CHBPOSIXDevicej=0x0806b11c _ZN20CGPosixDeviceHandler9onUnblockEP14CHBPOSIXDeviceRK18CHBDeviceRequestId=0x0806b2ec _ZN20CGPosixDeviceHandler8onDevctlEP14CHBPOSIXDeviceRK18CHBDeviceRequestIdRKi=0x0806c344 _ZN17CHBDeviceListener7onCloseEP14CHBPOSIXDevicej=0x0806effe _ZN17CHBDeviceListener9onUnblockEP14CHBPOSIXDeviceRK18CHBDeviceRequestId=0x0806f060 _ZN17CHBDeviceListener8onDevctlEP14CHBPOSIXDeviceRK18CHBDeviceRequestIdRKi=0x0806f044 */
#include "CHBTrace.h"
#include "CSGDriveHandlerImpl.h"
#include "CHBPOSIXDevice.h"
#include <errno.h>

extern "C" void *memcpy(void *to, const void *from, unsigned size);
void *operator new(unsigned size) throw();

extern void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

extern const CHBTraceInfo traceWaitingClients __asm__("d_08080b88");
extern const CHBTraceInfo tracePrintLoaderInfo __asm__("d_08080b94");
extern const CHBTraceInfo traceDestroyRing __asm__("d_08080ba0");
extern const CHBTraceInfo traceCreateRing __asm__("d_08080bac");
extern const CHBTraceInfo traceGetDriveInfo __asm__("d_08080bb8");
extern const CHBTraceInfo traceGetLoaderInfoQueued __asm__("d_08080bc4");
extern const CHBTraceInfo traceGetLoaderInfo __asm__("d_08080bd0");
extern const CHBTraceInfo traceSetDriveSpeed __asm__("d_08080bdc");
extern const CHBTraceInfo traceGetDriveAccess __asm__("d_08080be8");
extern const CHBTraceInfo traceCloseDoor __asm__("d_08080c00");
extern const CHBTraceInfo traceEjectSlot __asm__("d_08080c0c");
extern const CHBTraceInfo traceSelectSlot __asm__("d_08080c18");
extern const CHBTraceInfo traceEject __asm__("d_08080c24");
extern const CHBTraceInfo traceLoad __asm__("d_08080c30");
extern const CHBTraceInfo traceRetract __asm__("d_08080c3c");
extern const CHBTraceInfo traceQueueLoaderInfo __asm__("d_08080c48");
extern const CHBTraceInfo traceNotifyClients __asm__("d_08080c54");
extern const CHBTraceInfo traceRejectClients __asm__("d_08080c60");
extern const CHBTraceInfo traceUnblock __asm__("d_08080c6c");
extern const CHBTraceInfo traceDevctl __asm__("d_08080c78");
extern const CHBTraceInfo traceClose __asm__("d_08080c84");
extern const CHBTraceInfo traceDtor __asm__("d_08080c9c");

enum {
    DCMD_HBDRV_INSERT = 0x500,
    DCMD_HBDRV_LOAD = 0x501,
    DCMD_HBDRV_EJECT = 0x502,
    DCMD_HBDRV_SELECTSLOT = 0x80010503,
    DCMD_HBDRV_EJECTSLOT = 0x80010504,
    DCMD_HBDRV_CLOSEDOOR = 0x505,
    DCMD_HBDRV_GETLOADERINFO = 0xc10c0506,
    DCMD_HBDRV_GETLOADERINFO_QUEUED = 0xc10c0507,
    DCMD_HBDRV_GETDRIVEINFO = 0x417c0508,
    DCMD_HBDRV_CREATE_NOTIFICATION_BUF = 0xc0040509,
    DCMD_HBDRV_DESTROY_NOTIFICATION_BUF = 0x8004050a,
    DCMD_HBDRV_SETDRIVEACCESS = 0x8004050b,
    DCMD_HBDRV_GETDRIVEACCESS = 0x4004050c,
    DCMD_HBDRV_SETDRIVESPEED = 0x8008050d
};

class CLoaderInfoRing {
public:
    CLoaderInfoRing(unsigned capacity);
    ~CLoaderInfoRing();
    int pop(LoaderInfo *info) __asm__("FUN_08069a8c");
    int push(const LoaderInfo *info) __asm__("FUN_08069b10");
    void replaceLast(const LoaderInfo *info) __asm__("FUN_08069ba8");
    int count() const { return m_count; }

private:
    unsigned m_capacity;
    unsigned m_head;
    unsigned m_tail;
    unsigned m_count;
    LoaderInfo *m_items;
};

struct CWaitingClient {
    const CHBDeviceRequestId &id() const { return m_id; }
    const int &handle() const { return m_handle; }

    CHBDeviceRequestId m_id;
    int m_handle;
};

class CWaitingClientList {
public:
    ~CWaitingClientList();
    int count() const { return m_count; }
    const CWaitingClient &operator[](int i) const __asm__("FUN_0806aafc");
    int &handle(int i) __asm__("FUN_0806ab10");
    int indexOf(const CHBDeviceRequestId &id) const __asm__("FUN_0806b2a8");
    void add(const CHBDeviceRequestId &id, const int &handle) __asm__("FUN_0806b61c");
    void removeAt(int i) __asm__("FUN_0806b104");
    void clear() __asm__("FUN_0806b994");

private:
    int m_count;
    int m_4[8];
};

struct CRingEntry {
    int m_handle;
    CLoaderInfoRing *m_ring;
};

class CRingDirectory {
public:
    ~CRingDirectory();
    int count() const { return m_count; }
    const CRingEntry &operator[](int i) const __asm__("FUN_0806ab78");
    CLoaderInfoRing *&ring(int i) __asm__("FUN_0806ab60");
    int indexOf(const int &handle) const __asm__("FUN_0806bd78");
    int add(const int &handle, CLoaderInfoRing *const &ring) __asm__("FUN_0806c1b4");
    void removeAt(int i) __asm__("FUN_0806be50");

private:
    int m_count;
    int m_4[6];
};

class CGPosixDeviceHandler : public CHBDeviceListener {
public:
    CGPosixDeviceHandler(CSGDriveHandlerImpl *service);
    virtual ~CGPosixDeviceHandler();
    virtual void onOpen(CHBPOSIXDevice *device, unsigned handle);
    virtual void onClose(CHBPOSIXDevice *device, unsigned handle);
    virtual void onDevctl(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command);
    virtual void onUnblock(CHBPOSIXDevice *device, const CHBDeviceRequestId &id);

    void queueLoaderInfo() __asm__("FUN_0806ab8c");
    void notifyClients() __asm__("FUN_0806b9d0");
    void rejectClients(int error) __asm__("FUN_0806bbcc");

private:
    void retract(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command) __asm__("FUN_08069e30");
    void load(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command) __asm__("FUN_08069d78");
    void eject(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command) __asm__("FUN_08069cc0");
    void selectSlot(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command) __asm__("FUN_0806a090");
    void ejectSlot(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command) __asm__("FUN_08069fb4");
    void closeDoor(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command) __asm__("FUN_08069c08");
    void getLoaderInfo(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command) __asm__("FUN_0806a5b4");
    void getLoaderInfoQueued(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command) __asm__("FUN_0806b654");
    void getDriveInfo(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command) __asm__("FUN_0806a330");
    void createRing(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command) __asm__("FUN_0806c1f0");
    void destroyRing(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command) __asm__("FUN_0806be68");
    void setDriveAccess(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command) __asm__("FUN_0806a16c");
    void getDriveAccess(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command) __asm__("FUN_0806a254");
    void setDriveSpeed(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command) __asm__("FUN_08069ee8");
    int nextHandle() __asm__("FUN_08069bf4");

    CSGDriveHandlerImpl *m_service;
    int m_lastHandle;
    CWaitingClientList m_waitingClients;
    CRingDirectory m_rings;
};

void printLoaderInfo(const LoaderInfo &info) __asm__("FUN_0806a438");
void printWaitingClients(const CWaitingClientList &clients) __asm__("FUN_0806aa68");
const CWaitingClient &waitingClientAt(const CWaitingClientList &clients, int i) __asm__("FUN_0806aa30");

int CLoaderInfoRing::pop(LoaderInfo *info)
{
    if (m_count == 0)
        return 0;
    if ((m_items == 0 || info == 0) == 0) {
        memcpy(info, m_items + m_head, sizeof(LoaderInfo));
        if (--m_count != 0)
            m_head = (m_head + 1) % m_capacity;
        return 1;
    }
    hbAssertFailed(141, "CGPosixDeviceHandler.cpp");
    return 0;
}

int CLoaderInfoRing::push(const LoaderInfo *info)
{
    if (m_count == m_capacity)
        return 0;
    if (m_count != 0)
        m_tail = (m_tail + 1) % m_capacity;
    if ((m_items == 0 || info == 0) == 0) {
        if ((m_items != 0 && info != 0) != 0)
            memcpy(m_items + m_tail, info, sizeof(LoaderInfo));
        m_count++;
        return 1;
    }
    hbAssertFailed(166, "CGPosixDeviceHandler.cpp");
    return 0;
}

void CGPosixDeviceHandler::closeDoor(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &)
{
    CHBTrace trace(&traceCloseDoor);
    trace.info("DCMD_HBDRV_CLOSEDOOR command called");
    if (m_service->isConnected() == 1) {
        trace.info("Calling function CloseDoor() of loadercontrol service...");
        m_service->closeDoor();
        device->reply(id, 0, 0, 0);
    } else {
        device->fail(id, EIO);
        trace.warning("DCMD_HBDRV_CLOSEDOOR returned %d because the communication with the drive is temporarily not possible!", EIO);
    }
}

void CGPosixDeviceHandler::eject(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &)
{
    CHBTrace trace(&traceEject);
    trace.info("DCMD_HBDRV_EJECT command called");
    if (m_service->isConnected() == 1) {
        trace.info("Calling function Eject() of loadercontrol service...");
        m_service->eject();
        device->reply(id, 0, 0, 0);
    } else {
        device->fail(id, EIO);
        trace.warning("DCMD_HBDRV_EJECT returned %d because the communication with the drive is temporarily not possible!", EIO);
    }
}

void CGPosixDeviceHandler::load(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &)
{
    CHBTrace trace(&traceLoad);
    trace.info("DCMD_HBDRV_LOAD command called");
    if (m_service->isConnected() == 1) {
        trace.info("Calling function Load() of loadercontrol service...");
        m_service->load();
        device->reply(id, 0, 0, 0);
    } else {
        device->fail(id, EIO);
        trace.warning("DCMD_HBDRV_LOAD returned %d because the communication with the drive is temporarily not possible!", EIO);
    }
}

void CGPosixDeviceHandler::retract(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &)
{
    CHBTrace trace(&traceRetract);
    trace.info("DCMD_HBDRV_INSERT command called");
    if (m_service->isConnected() == 1) {
        trace.info("Calling function Retract() of loadercontrol service...");
        m_service->retract();
        device->reply(id, 0, 0, 0);
    } else {
        device->fail(id, EIO);
        trace.warning("DCMD_HBDRV_INSERT returned %d because the communication with the drive is temporarily not possible!", EIO);
    }
}

void CGPosixDeviceHandler::setDriveSpeed(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &)
{
    CHBTrace trace(&traceSetDriveSpeed);
    trace.info("DCMD_HBDRV_SETDRIVESPEED command called");
    if (m_service->isConnected() == 1) {
        int speed[2];
        device->readData(id, speed, sizeof(speed));
        trace.info("Calling function SetDriveSpeed of loadercontrol service...");
        m_service->setDriveSpeed(speed);
        device->reply(id, 0, 0, 0);
    } else {
        device->fail(id, EIO);
        trace.warning("DCMD_HBDRV_SETDRIVESPEED returned %d because the communication with the drive is temporarily not possible!", EIO);
    }
}

void CGPosixDeviceHandler::ejectSlot(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &)
{
    CHBTrace trace(&traceEjectSlot);
    trace.info("DCMD_HBDRV_EJECTSLOT command called");
    int status = 0;
    unsigned char slot = status;
    if (m_service->isConnected() == 1) {
        device->readData(id, &slot, sizeof(slot));
        trace.info("Calling function EjectSlot(%d) of loadercontrol service...", slot);
        m_service->ejectSlot(slot);
        device->reply(id, 0, 0, 0);
    } else {
        device->fail(id, EIO);
        trace.warning("DCMD_HBDRV_EJECTSLOT returned %d because the communication with the drive is temporarily not possible!", EIO);
    }
}

void CGPosixDeviceHandler::selectSlot(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &)
{
    CHBTrace trace(&traceSelectSlot);
    trace.info("DCMD_HBDRV_SELECTSLOT command called");
    int status = 0;
    unsigned char slot = status;
    if (m_service->isConnected() == 1) {
        device->readData(id, &slot, sizeof(slot));
        trace.info("Calling function SelectSlot(%d) of loadercontrol service...", slot);
        m_service->selectSlot(slot);
        device->reply(id, 0, 0, 0);
    } else {
        device->fail(id, EIO);
        trace.warning("DCMD_HBDRV_SELECTSLOT returned %d because the communication with the drive is temporarily not possible!", EIO);
    }
}

void CGPosixDeviceHandler::getDriveAccess(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &)
{
    CHBTrace trace(&traceGetDriveAccess);
    trace.info("DCMD_HBDRV_GETDRIVEACCESS command called");
    if (m_service->isConnected() == 1) {
        int access = m_service->driveAccess() != 1;
        trace.info("Function getDriveAccess returned %s", driveAccessName(access));
        trace.info("Writing loader info to posix interface");
        device->writeData(id, &access, sizeof(access));
        device->reply(id, 0, 0, 0);
    } else {
        device->fail(id, EIO);
        trace.warning("DCMD_HBDRV_GETDRIVEACCESS returned %d because the communication with the drive is temporarily not possible!", EIO);
    }
}

void CGPosixDeviceHandler::getDriveInfo(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &)
{
    CHBTrace trace(&traceGetDriveInfo);
    trace.info("DCMD_HBDRV_GETDRIVEINFO command called");
    if (m_service->isConnected() == 1) {
        m_service->lock();
        if (m_service->isDriveInfoReady()) {
            trace.info("Writing drive info to posix interface");
            device->writeData(id, &m_service->driveInfo(), sizeof(DriveInfo));
            device->reply(id, 0, 0, 0);
        } else {
            trace.info("Drive info not ready!");
            device->fail(id, EAGAIN);
            trace.warning("DCMD_HBDRV_GETDRIVEINFO returned %d because the drive info is not available yet!", EAGAIN);
        }
        m_service->unlock();
    } else {
        device->fail(id, EIO);
        trace.warning("DCMD_HBDRV_GETDRIVEINFO returned %d because the communication with the drive is temporarily not possible!", EIO);
    }
}

void printLoaderInfo(const LoaderInfo &info)
{
    CHBTrace trace(&tracePrintLoaderInfo);
    trace.info("Loader info sent to Posix client");
    trace.info("-  Change mask: %s", changeMaskName(info.m_changed));
    trace.info("-  Mechanical status: %s", mechanicalStatusName(info.m_mechanical));
    trace.info("-  Disc status: %s", discStatusName(info.m_discStatus));
    trace.info("-  Door status: %s", doorStatusName(info.m_door));
    trace.info("-  Number of slots: %d", info.m_slots.m_count);
    trace.info("-  Current slot: %d", info.m_slots.m_current);
    for (unsigned i = 0; i < 10; i++)
        trace.info("-  Slot %d status: %s", i + 1, slotStatusName(info.m_slots.m_status[i]));
    trace.info("-  Disc type: %s", discTypeName(info.m_disc.m_type));
    trace.info("-  BCA code: %s", info.m_disc.m_bca);
    trace.info("-  Temperature status: %s", temperatureStatusName(info.m_temperature.m_status));
    trace.info("-  Temperature value: %d", info.m_temperature.m_value);
    trace.info("-  Error code: %s", errorCodeName(info.m_errorCode));
    trace.info("-  Flag: %s", flagName(info.m_overflow));
}

void CGPosixDeviceHandler::getLoaderInfo(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &)
{
    CHBTrace trace(&traceGetLoaderInfo);
    trace.info("DCMD_HBDRV_GETLOADERINFO command called");
    if (m_service->isConnected() == 1) {
        m_service->lock();
        if (m_service->isLoaderInfoReady()) {
            LoaderInfo info = m_service->loaderInfo();
            info.m_changed = LoaderInfo::ALL;
            trace.info("Writing loader info to posix interface");
            printLoaderInfo(info);
            device->writeData(id, &info, sizeof(info));
            device->reply(id, 0, 0, 0);
        } else {
            trace.info("Loader info not ready!");
            device->fail(id, EAGAIN);
            trace.warning("DCMD_HBDRV_GETLOADERINFO returned %d because the loader info is not available yet!", EAGAIN);
        }
        m_service->unlock();
    } else {
        device->fail(id, EIO);
        trace.warning("DCMD_HBDRV_GETLOADERINFO returned %d because the communication with the drive is temporarily not possible!", EIO);
    }
}

void printWaitingClients(const CWaitingClientList &clients)
{
    CHBTrace trace(&traceWaitingClients);
    trace.info("List of waiting clients");
    if (clients.count() > 0) {
        for (int i = 0; i < clients.count(); i++)
            trace.info("-  OpenId: %d, Handle: %d", waitingClientAt(clients, i).id().m_handle, waitingClientAt(clients, i).handle());
    } else {
        trace.info("-  Empty");
    }
}

void CGPosixDeviceHandler::queueLoaderInfo()
{
    CHBTrace trace(&traceQueueLoaderInfo);
    m_service->lock();
    trace.info("Number of queues to update %d", m_rings.count());
    for (int i = 0; i < m_rings.count(); i++) {
        trace.info("-  Queue number %d", i + 1);
        if (m_rings[i].m_ring->push(&m_service->loaderInfo())) {
            trace.info("     Added item to queue with handle = %d", m_rings[i].m_handle);
            trace.info("     Queued items = %d", m_rings[i].m_ring->count());
        } else {
            trace.info("     Error: queue with handle = %d is full", m_rings[i].m_handle);
            trace.info("     Queued items = %d", m_rings[i].m_ring->count());
            LoaderInfo info = m_service->loaderInfo();
            info.m_overflow = 1;
            m_rings[i].m_ring->replaceLast(&info);
            trace.info("     Overflow flag set");
            trace.info("     Overwritten last item in queue with handle = %d", m_rings[i].m_handle);
        }
    }
    m_service->unlock();
}

CGPosixDeviceHandler::~CGPosixDeviceHandler()
{
    CHBTrace trace(&traceDtor);
    for (int i = 0; i < m_rings.count(); i++) {
        if (m_rings.ring(i) != 0) {
            delete m_rings[i].m_ring;
            trace.info("Deleted queue with handle = %d", m_rings[i].m_handle);
        }
    }
}

void CGPosixDeviceHandler::onClose(CHBPOSIXDevice *device, unsigned handle)
{
    CHBTrace trace(&traceClose);
    trace.info("CGPosixDeviceHandler::close() called (OpenId = %d)", handle);
    m_service->lock();
    for (int i = 0; i < m_waitingClients.count(); i++) {
        if (m_waitingClients[i].m_id.m_handle == handle) {
            trace.info("Removed client with OpenId = %d using handle = %d from list of waiting clients", handle, m_waitingClients[i].m_handle);
            m_waitingClients.removeAt(i);
            printWaitingClients(m_waitingClients);
        }
    }
    m_service->unlock();
    CHBDeviceListener::onClose(device, handle);
}

void CGPosixDeviceHandler::onUnblock(CHBPOSIXDevice *device, const CHBDeviceRequestId &id)
{
    CHBTrace trace(&traceUnblock);
    trace.info("CGPosixDeviceHandler::unblock() called (OpenId = %d)", id.m_handle);
    m_service->lock();
    int i = m_waitingClients.indexOf(id);
    while (i >= 0) {
        trace.info("Removed client Id %d using handle = %d from list of waiting clients", id.m_handle, m_waitingClients.handle(i));
        m_waitingClients.removeAt(i);
        i = m_waitingClients.indexOf(id);
    }
    printWaitingClients(m_waitingClients);
    m_service->unlock();
    CHBDeviceListener::onUnblock(device, id);
}

void CGPosixDeviceHandler::getLoaderInfoQueued(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &)
{
    CHBTrace trace(&traceGetLoaderInfoQueued);
    int handle = 0;
    trace.info("DCMD_HBDRV_GETLOADERINFO_QUEUED blocking command called");
    if (m_service->isConnected() == 1) {
        LoaderInfo info;
        device->readData(id, &info, sizeof(info));
        handle = *(int *)&info;
        m_service->lock();
        if (m_service->isLoaderInfoReady()) {
            bool found = false;
            for (int i = 0; i < m_rings.count(); i++) {
                if (handle == m_rings[i].m_handle) {
                    trace.info("Queued items (before pop)= %d", m_rings[i].m_ring->count());
                    if (m_rings[i].m_ring->pop(&info)) {
                        printLoaderInfo(info);
                        device->writeData(id, &info, sizeof(info));
                        trace.info("Client with openID = %d notified using value from queue with handle = %d", id.m_handle, handle);
                        trace.info("Queued items (after pop)= %d", m_rings[i].m_ring->count());
                        device->acknowledge(id);
                        found = true;
                        break;
                    }
                }
            }
            if (!found) {
                trace.info("Client blocked waiting for update from drive");
                m_waitingClients.add(id, handle);
                trace.info("Added client with openId = %d using queue with handle = %d to the list of waiting clients", id.m_handle, handle);
                printWaitingClients(m_waitingClients);
            }
        } else {
            trace.info("Loader info not ready!");
            device->fail(id, EAGAIN);
            trace.warning("DCMD_HBDRV_GETLOADERINFO_QUEUED returned %d because the loader info is not available yet!", EAGAIN);
        }
        m_service->unlock();
    } else {
        device->fail(id, EIO);
        trace.warning("DCMD_HBDRV_GETLOADERINFO_QUEUED returned %d because the communication with the drive is temporarily not possible!", EIO);
    }
}

void CGPosixDeviceHandler::notifyClients()
{
    CHBTrace trace(&traceNotifyClients);
    int handle = 0;
    m_service->lock();
    trace.info("Number of clients to notify %d", m_waitingClients.count());
    for (int i = 0; i < m_waitingClients.count(); i++) {
        trace.info("-  Client number %d", i + 1);
        handle = m_waitingClients[i].m_handle;
        for (int j = 0; j < m_rings.count(); j++) {
            if (handle == m_rings[j].m_handle) {
                trace.info("     Queue with handle = %d", handle);
                trace.info("     Queued items (before pop)= %d", m_rings[j].m_ring->count());
                LoaderInfo info;
                if (m_rings[j].m_ring->pop(&info)) {
                    trace.info("     Queued items (after pop)= %d", m_rings[j].m_ring->count());
                    trace.info("     Writing loader info to posix interface");
                    printLoaderInfo(info);
                    const CHBDeviceRequestId &id = m_waitingClients[i].m_id;
                    m_service->device()->writeData(id, &info, sizeof(info));
                    trace.info("     Client with openID = %d notified using value from queue with handle = %d", m_waitingClients[i].m_id.m_handle, handle);
                    const CHBDeviceRequestId &answered = m_waitingClients[i].m_id;
                    m_service->device()->acknowledge(answered);
                }
            }
        }
    }
    m_waitingClients.clear();
    trace.info("Removed all items from the list of waiting clients");
    printWaitingClients(m_waitingClients);
    m_service->unlock();
}

void CGPosixDeviceHandler::rejectClients(int error)
{
    CHBTrace trace(&traceRejectClients);
    m_service->lock();
    trace.info("Number of clients to notify %d", m_waitingClients.count());
    for (int i = 0; i < m_waitingClients.count(); i++) {
        trace.info("-  Client number %d", i + 1);
        trace.info("     Error returned to client with openID = %d", m_waitingClients[i].m_id.m_handle);
        const CHBDeviceRequestId &id = m_waitingClients[i].m_id;
        m_service->device()->fail(id, error);
    }
    m_waitingClients.clear();
    trace.info("Removed all items from the list of waiting clients");
    printWaitingClients(m_waitingClients);
    m_service->unlock();
}

void CGPosixDeviceHandler::destroyRing(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &)
{
    CHBTrace trace(&traceDestroyRing);
    int handle = 0;
    trace.info("DCMD_HBDRV_DESTROY_NOTIFICATION_BUF command called");
    device->readData(id, &handle, sizeof(handle));
    m_service->lock();
    int i = m_rings.indexOf(handle);
    if (i >= 0) {
        delete m_rings.ring(i);
        trace.info("Deleted queue with handle = %d", handle);
        m_rings.removeAt(i);
        trace.info("Number of remained queues = %d", m_rings.count());
    }
    m_service->unlock();
    device->fail(id, 0);
}

void CGPosixDeviceHandler::createRing(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &)
{
    CHBTrace trace(&traceCreateRing);
    trace.info("DCMD_HBDRV_CREATE_NOTIFICATION_BUF command called");
    int value;
    device->readData(id, &value, sizeof(value));
    int entries = value;
    if (entries != 0) {
        m_service->lock();
        CLoaderInfoRing *ring = new CLoaderInfoRing(value);
        if (ring != 0) {
            value = nextHandle();
            m_rings.add(value, ring);
            trace.info("Created queue with %d entries and handle = %d", entries, value);
            trace.info("Pointer to queue = %d", ring);
            trace.info("Writing queue handle to posix interface");
            device->writeData(id, &value, sizeof(value));
            m_service->unlock();
            device->reply(id, 0, 0, 0);
        } else {
            trace.error("Error: Not enough memory to allocate the buffer!");
            m_service->unlock();
            device->fail(id, ENOMEM);
        }
    } else {
        trace.error("Error: Wrong parameter.The number of entries must be > 0!");
        device->fail(id, EIO);
    }
}

void CGPosixDeviceHandler::onDevctl(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command)
{
    CHBTrace trace(&traceDevctl);
    trace.info("CGPosixDeviceHandler::devctl() called (OpenId = %d)", id.m_handle);
    switch (command) {
    case DCMD_HBDRV_INSERT:
        retract(device, id, command);
        break;
    case DCMD_HBDRV_LOAD:
        load(device, id, command);
        break;
    case DCMD_HBDRV_EJECT:
        eject(device, id, command);
        break;
    case DCMD_HBDRV_SELECTSLOT:
        selectSlot(device, id, command);
        break;
    case DCMD_HBDRV_EJECTSLOT:
        ejectSlot(device, id, command);
        break;
    case DCMD_HBDRV_CLOSEDOOR:
        closeDoor(device, id, command);
        break;
    case DCMD_HBDRV_SETDRIVEACCESS:
        setDriveAccess(device, id, command);
        break;
    case DCMD_HBDRV_GETDRIVEACCESS:
        getDriveAccess(device, id, command);
        break;
    case DCMD_HBDRV_SETDRIVESPEED:
        setDriveSpeed(device, id, command);
        break;
    case DCMD_HBDRV_GETLOADERINFO:
        getLoaderInfo(device, id, command);
        break;
    case DCMD_HBDRV_GETLOADERINFO_QUEUED:
        getLoaderInfoQueued(device, id, command);
        break;
    case DCMD_HBDRV_GETDRIVEINFO:
        getDriveInfo(device, id, command);
        break;
    case DCMD_HBDRV_CREATE_NOTIFICATION_BUF:
        createRing(device, id, command);
        break;
    case DCMD_HBDRV_DESTROY_NOTIFICATION_BUF:
        destroyRing(device, id, command);
        break;
    default:
        CHBDeviceListener::onDevctl(device, id, command);
        break;
    }
}
