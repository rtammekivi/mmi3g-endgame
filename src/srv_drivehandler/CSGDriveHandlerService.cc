/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/srv_drivehandler/hb -Isrc/srv_drivehandler */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _Znwj=0x080550a0 _ZdlPv=0x08054dcc _ZN9CHBStringD1Ev=0x0804fd4c _ZN15CLoaderSettingsC1Ev=0x080672d8 _ZN15CLoaderSettingsD1Ev=0x0806733c _ZN10CHBServiceC2Ev=0x0804d9b4 _ZN10CHBServiceD2Ev=0x0804d9e0 _ZN23CSGDriveHandlerStubBaseC2Ev=0x08068740 _ZN23CSGDriveHandlerStubBaseD2Ev=0x0806876c _ZN22CSPLoaderControlClientC2EPKc=0x080734c8 _ZN22CSPLoaderControlClientD2Ev=0x08073534 _ZN17CHBRecursiveMutexC1Eii=0x0805ae04 _ZN17CHBRecursiveMutexD1Ev=0x0805ae18 _ZN20CGPosixDeviceHandlerC1EP19CSGDriveHandlerImpl=0x0806a9c8 _ZN14CHBPOSIXDeviceC1EPKcjP17CHBDeviceListenerS1_=0x080708f0 _ZTV19CSGDriveHandlerImpl=0x0807aad0 _ZN19CSGDriveHandlerImplC1Ev=0x08067478 _ZN19CSGDriveHandlerImplD1Ev=0x08067578 _ZN19CSGDriveHandlerImplD0Ev=0x080676fc _ZN19CSGDriveHandlerImpl5startERK14CDriveSettings=0x0806789c _ZN19CSGDriveHandlerImpl4stopEv=0x08067a98 _ZN19CSGDriveHandlerImpl17loaderInfoChangedERK10LoaderInfoRKi=0x08067b90 _ZN19CSGDriveHandlerImpl16driveInfoChangedERK9DriveInfoRKi=0x08067e88 _ZN19CSGDriveHandlerImpl17connectionChangedERKiS1_=0x0806801c _ZThn20_N19CSGDriveHandlerImplD1Ev=0x0806756c _ZThn20_N19CSGDriveHandlerImplD0Ev=0x080676f0 _ZThn20_N19CSGDriveHandlerImpl5startERK14CDriveSettings=0x08067890 _ZThn20_N19CSGDriveHandlerImpl4stopEv=0x08067a8c _ZThn128_N19CSGDriveHandlerImplD1Ev=0x08067560 _ZThn128_N19CSGDriveHandlerImplD0Ev=0x080676e4 _ZThn128_N19CSGDriveHandlerImpl17loaderInfoChangedERK10LoaderInfoRKi=0x08067b84 _ZThn128_N19CSGDriveHandlerImpl16driveInfoChangedERK9DriveInfoRKi=0x08067e7c _ZThn128_N19CSGDriveHandlerImpl17connectionChangedERKiS1_=0x08068010 _ZThn144_N19CSGDriveHandlerImplD1Ev=0x08067550 _ZThn144_N19CSGDriveHandlerImplD0Ev=0x080676d4 */
#include "CHBTrace.h"
#include "CSGDriveHandlerImpl.h"
#include "CHBPOSIXDevice.h"

extern "C" char *strncpy(char *to, const char *from, unsigned size);
extern "C" int open(const char *path, int flags, ...);
extern "C" int close(int fd);
void *operator new(unsigned size) throw();

extern void hbShutdown() __asm__("FUN_08046874");

extern const CHBTraceInfo traceConnectionChanged __asm__("d_08080af0");
extern const CHBTraceInfo traceDriveInfoChanged __asm__("d_08080afc");
extern const CHBTraceInfo traceLoaderInfoChanged __asm__("d_08080b08");
extern const CHBTraceInfo traceDtor __asm__("d_08080b14");
extern const CHBTraceInfo traceStop __asm__("d_08080b20");
extern const CHBTraceInfo traceStart __asm__("d_08080b2c");

class CGPosixDeviceHandler : public CHBDeviceListener {
public:
    CGPosixDeviceHandler(CSGDriveHandlerImpl *service);
    void queueLoaderInfo() __asm__("FUN_0806ab8c");
    void notifyClients() __asm__("FUN_0806b9d0");
    void rejectClients(int error) __asm__("FUN_0806bbcc");

private:
    int m_4[18];
};

CSGDriveHandlerImpl::CSGDriveHandlerImpl()
    : CSPLoaderControlClient("LoaderControl"), m_handler(0), m_device(0), m_fd(0), m_loaderInfoReady(0),
      m_receivedChanges(0), m_driveInfoReady(0), m_connected(0), m_driveAccess(1), m_mutex(1, 0)
{
    m_loaderInfo.init();
    m_driveInfo.init();
}

CSGDriveHandlerImpl::~CSGDriveHandlerImpl()
{
    CHBTrace trace(&traceDtor);
    trace.info("Destructor of CSGDriveHandlerImpl called");
    if (m_fd != 0) {
        trace.info("Closing device %s...", m_deviceName.c_str());
        if (close(m_fd) == -1) {
            trace.error("Error: function close() failed");
            hbShutdown();
        }
        trace.info("Device %s successfully closed!", m_deviceName.c_str());
    }
    if (m_device != 0) {
        delete m_device;
        m_device = 0;
    }
    if (m_handler != 0) {
        delete m_handler;
        m_handler = 0;
    }
}

void CSGDriveHandlerImpl::start(const CDriveSettings &settings)
{
    CHBTrace trace(&traceStart);
    trace.info("Application started!");
    m_deviceName = settings.m_deviceName;
    m_dllPath = settings.m_dllPath;
    m_softwareVersion = settings.m_softwareVersion;
    m_softwareDate = settings.m_softwareDate;
    m_softwareTime = settings.m_softwareTime;
    m_handler = new CGPosixDeviceHandler(this);
    m_device = new CHBPOSIXDevice(m_deviceName.c_str(), 0666, m_handler, "PosixDeviceThread");
    trace.info("Opening device %s...", m_deviceName.c_str());
    m_fd = open(m_deviceName.c_str(), 2);
    if (m_fd == -1) {
        trace.error("Error: function open() failed");
        trace.info("Application shutting down...");
        hbShutdown();
    }
    trace.info("Device %s successfully opened!", m_deviceName.c_str());
    CLoaderSettings loader;
    loader.m_dllPath = settings.m_dllPath;
    loader.m_simulation = settings.m_simulation;
    loader.m_pollingInterval = settings.m_pollingInterval;
    loader.m_retries = settings.m_retries;
    if (m_dllPath.size() != -1) {
        CSPLoaderControlClient::start(loader);
        request(0xc0000000, true);
        request(0xc0000001, true);
        request(0xc0000002, true);
    } else {
        trace.error("Error: DLL path name not specified!");
        trace.info("Application shutting down...");
        hbShutdown();
    }
}

void CSGDriveHandlerImpl::stop()
{
    CHBTrace trace(&traceStop);
    trace.info("Application shutting down...");
    CSPLoaderControlClient::stop();
    if (m_fd != 0) {
        trace.info("Closing device %s...", m_deviceName.c_str());
        if (close(m_fd) == -1) {
            trace.error("Error: function close() failed");
            hbShutdown();
        }
        trace.info("Device %s successfully closed!", m_deviceName.c_str());
    }
}

void CSGDriveHandlerImpl::loaderInfoChanged(const LoaderInfo &info, const int &)
{
    CHBTrace trace(&traceLoaderInfoChanged);
    lock();
    trace.info("<--Notification arrived in DriveHandler service-->");
    m_receivedChanges |= info.m_changed;
    m_loaderInfo.m_changed = info.m_changed;
    trace.info("Loader info changed");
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
    switch (info.m_changed) {
    case LoaderInfo::MECHANICAL:
        m_loaderInfo.m_mechanical = info.m_mechanical;
        break;
    case LoaderInfo::DOOR:
        m_loaderInfo.m_door = info.m_door;
        break;
    case LoaderInfo::DISC_STATUS:
        m_loaderInfo.m_discStatus = info.m_discStatus;
        break;
    case LoaderInfo::SLOTS:
        m_loaderInfo.m_slots.assign(info.m_slots);
        break;
    case LoaderInfo::DISC:
        m_loaderInfo.m_disc.assign(info.m_disc);
        break;
    case LoaderInfo::TEMPERATURE:
        m_loaderInfo.m_temperature.assign(info.m_temperature);
        break;
    case LoaderInfo::ERROR_CODE:
        m_loaderInfo.m_errorCode = info.m_errorCode;
        break;
    default:
        trace.error("Error: unknown change mask!");
        break;
    }
    if (!m_loaderInfoReady && (m_receivedChanges & LoaderInfo::SLOTS) && (m_receivedChanges & LoaderInfo::MECHANICAL)
        && (m_receivedChanges & LoaderInfo::DISC_STATUS) && (m_receivedChanges & LoaderInfo::TEMPERATURE)
        && (m_receivedChanges & LoaderInfo::ERROR_CODE)) {
        trace.info("!!!Loader info ready!!!");
        m_loaderInfoReady = 1;
    }
    unlock();
    if (m_handler)
        m_handler->queueLoaderInfo();
    if (m_handler)
        m_handler->notifyClients();
}

void CSGDriveHandlerImpl::driveInfoChanged(const DriveInfo &info, const int &)
{
    CHBTrace trace(&traceDriveInfoChanged);
    trace.info("<--Notification arrived in DriveHandler service-->");
    lock();
    m_driveInfo.assign(info);
    strncpy(m_driveInfo.m_softwareVersion, m_softwareVersion.c_str(), m_softwareVersion.size() + 1);
    strncpy(m_driveInfo.m_softwareDate, m_softwareDate.c_str(), m_softwareDate.size() + 1);
    strncpy(m_driveInfo.m_softwareTime, m_softwareTime.c_str(), m_softwareTime.size() + 1);
    trace.info("Drive info changed");
    trace.info("-  Software version: %s", m_driveInfo.m_softwareVersion);
    trace.info("-  Software date: %s", m_driveInfo.m_softwareDate);
    trace.info("-  Software time: %s", m_driveInfo.m_softwareTime);
    trace.info("-  Drive id: %d", (unsigned char)m_driveInfo.m_driveId);
    trace.info("-  Number of slots: %d", m_driveInfo.m_slotCount);
    trace.info("-  Vendor id: %s", m_driveInfo.m_vendorId);
    trace.info("-  Vendor specific: %s", m_driveInfo.m_vendorSpecific);
    trace.info("-  Vendor specific additional: %s", m_driveInfo.m_vendorSpecificAdditional);
    trace.info("-  Product id: %s", m_driveInfo.m_productId);
    trace.info("-  Product version: %s", m_driveInfo.m_productVersion);
    if (!m_driveInfoReady) {
        trace.info("!!!Drive info ready!!!");
        m_driveInfoReady = 1;
    }
    unlock();
}

void CSGDriveHandlerImpl::connectionChanged(const int &connection, const int &)
{
    CHBTrace trace(&traceConnectionChanged);
    trace.info("<--Notification arrived in DriveHandler service-->");
    trace.info("Connection status changed");
    lock();
    bool connected = connection == 1;
    m_connected = connected;
    trace.info("-  Connection status: %s", connectionStatusName(connected));
    if (connection == 4) {
        trace.info("Loader info and drive info re-initialized!");
        m_loaderInfo.init();
        m_driveInfo.init();
        m_loaderInfoReady = 0;
        m_driveInfoReady = 0;
    }
    unlock();
    if (m_handler && !m_connected)
        m_handler->rejectClients(5);
}
