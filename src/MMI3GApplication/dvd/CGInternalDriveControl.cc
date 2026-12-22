/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CHBIODeviceC1Ev=0x0807ff34 _ZN11CHBIODeviceD1Ev=0x0807ff4c _ZN16CDriveLoaderInfoC1Ev=0x08f6fa48 _ZN16CDriveLoaderInfoD1Ev=0x08f6fa14 _ZN17CDriveInformationC1Ev=0x08f6fb84 _ZN17CDriveInformationD1Ev=0x08f6fbb8 _ZN19CSGDriveControlStubC2Ev=0x084496e4 _ZN19CSGDriveControlStubD2Ev=0x08449710 _ZN22CGInternalDriveControl11requestInitEv=0x083cf104 _ZN22CGInternalDriveControl13setDriveSpeedERKiS1_=0x083ce9b8 _ZN22CGInternalDriveControl15requestDiscInfoEv=0x083ce8a8 _ZN22CGInternalDriveControl16requestDriveInfoEv=0x083ce640 _ZN22CGInternalDriveControl17requestSelectSlotERKi=0x083ce38c _ZN22CGInternalDriveControl21requestDiagnosticInfoEv=0x083ce4f0 _ZN22CGInternalDriveControlC1Ei=0x083ceddc _ZN22CGInternalDriveControlD0Ev=0x083cec08 _ZN22CGInternalDriveControlD1Ev=0x083cecec _ZN23CGInternalDriveListenerC2Ev=0x083cedb8 _ZN23CGInternalDriveListenerD2Ev=0x083cebdc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV22CGInternalDriveControl=0x094f6e34 _ZThn108_N22CGInternalDriveControlD0Ev=0x083cebfc _ZThn108_N22CGInternalDriveControlD1Ev=0x083cece0 _ZdlPv=0x0807e414 */
#include "CGInternalDriveControl.h"

extern const char s_closeError[] __asm__("s_094f74d0");
extern const char s_workerName[] __asm__("s_094f74fc");
extern const char s_workerStarted[] __asm__("s_094f7510");
extern const char s_init[] __asm__("s_094f7554");
extern const char s_select[] __asm__("s_094f7070");
extern const char s_selectError[] __asm__("s_094f70a8");
extern const char s_diagnostic[] __asm__("s_094f7144");
extern const char s_gotDiagnostic[] __asm__("s_094f718c");
extern const char s_temperatureStatus[] __asm__("s_094f71a8");
extern const char s_temperature[] __asm__("s_094f71c0");
extern const char s_errorCode[] __asm__("s_094f71d4");
extern const char s_diagnosticError[] __asm__("s_094f71e4");
extern const char s_drive[] __asm__("s_094f7238");
extern const char s_gotDrive[] __asm__("s_094f7264");
extern const char s_numberOfSlots[] __asm__("s_094f727c");
extern const char s_driveType[] __asm__("s_094f7290");
extern const char s_productId[] __asm__("s_094f72a0");
extern const char s_productVersion[] __asm__("s_094f72b0");
extern const char s_softwareDate[] __asm__("s_094f72c8");
extern const char s_softwareTime[] __asm__("s_094f72d8");
extern const char s_softwareVersion[] __asm__("s_094f72e8");
extern const char s_vendorId[] __asm__("s_094f72f8");
extern const char s_driveError[] __asm__("s_094f7308");
extern const char s_disc[] __asm__("s_094f7344");
extern const char s_gotDisc[] __asm__("s_094f7384");
extern const char s_discType[] __asm__("s_094f7398");
extern const char s_discError[] __asm__("s_094f73a8");
extern const char s_speed[] __asm__("s_094f73f8");
extern const char s_speedError[] __asm__("s_094f7428");
extern const char s_access[] __asm__("s_094f7464");
extern const char s_accessError[] __asm__("s_094f7494");

extern const CHBTraceInfo traceRequest __asm__("d_09cd9f68");
extern const CHBTraceInfo traceDtor __asm__("d_09cd9f50");
extern const CHBTraceInfo traceStart __asm__("d_09cd9f44");

int *errorNumber() __asm__("FUN_0804acc0");
#define errno (*errorNumber())
unsigned tickRate() __asm__("FUN_08084014");
short startInternalDriveWorker(int configuration, const char *name) __asm__("FUN_083ceef4");

CGInternalDriveControl::CGInternalDriveControl(int configuration)
    : m_configuration(configuration), m_workerContext(32767), m_mechanicalStatus(0), m_discStatus(0), m_doorStatus(0)
{
    m_timeout = tickRate() * 4 / 10;
    if (m_timeout == 0 || m_timeout > 10000)
        m_timeout = 10000;
    if (m_timeout < 1000)
        m_timeout = 1000;
}

CGInternalDriveControl::~CGInternalDriveControl()
{
    CHBTrace trace(&traceDtor);
    terminateWorker();
    if (m_device.isOpen() && !m_device.close())
        trace.error(s_closeError, errno);
}

void CGInternalDriveControl::startWorker()
{
    CHBTrace trace(&traceStart);
    if (m_workerContext == 32767) {
        connect();
        m_workerContext = startInternalDriveWorker(m_configuration, s_workerName);
        trace.info(s_workerStarted);
    }
}

void CGInternalDriveControl::requestInit()
{
    CHBTrace trace(&traceRequest);
    trace.info(s_init);
    m_mechanicalStatus = 0;
    m_discStatus = 0;
    m_doorStatus = 0;
    m_loaderInfo.setSlot(-1);
    m_loaderInfo.m_slots.resize(0, 0);
    openDevice();
    startWorker();
    responseInit();
}

void CGInternalDriveControl::requestSelectSlot(const int &slot)
{
    CHBTrace trace(&traceRequest);
    if (slot >= 0) {
        unsigned char number = slot + 1;
        trace.info(s_select, number);
        if (!m_device.control(0x80010503, &number, sizeof(number), 0, m_timeout)) {
            int error = errno;
            trace.error(s_selectError, error);
            if (error == 13)
                responseFatalError(8);
        }
    }
}

void CGInternalDriveControl::requestDiagnosticInfo()
{
    CHBTrace trace(&traceRequest);
    trace.info(s_diagnostic);
    CDriverLoaderInfo info;
    if (m_device.control(0xc10c0506, &info, sizeof(info), 0, m_timeout)) {
        int temperatureStatus = temperatureStatusFromDriver(info.m_temperatureStatus);
        int errorCode = errorCodeFromDriver(info.m_errorCode);
        trace.info(s_gotDiagnostic);
        trace.info(s_temperatureStatus, temperatureStatusName(temperatureStatus));
        trace.info(s_temperature, info.m_temperature);
        trace.info(s_errorCode, errorCodeName(errorCode));
        responseDiagnosticInfo(temperatureStatus, info.m_temperature, errorCode);
    } else {
        int error = errno;
        trace.error(s_diagnosticError, error);
        if (error == 13)
            responseFatalError(8);
    }
}

void CGInternalDriveControl::requestDriveInfo()
{
    CHBTrace trace(&traceRequest);
    trace.info(s_drive);
    CDriverDriveInfo info;
    if (m_device.control(0x417c0508, &info, sizeof(info), 0, m_timeout)) {
        CDriveInformation drive;
        drive.setNumberOfSlots(info.m_numberOfSlots);
        drive.setDriveType(driveTypeFromDriver(info.m_driveType));
        drive.setProductId(CHBString(info.m_productId));
        drive.setProductVersion(CHBString(info.m_productVersion));
        drive.setSoftwareDate(CHBString(info.m_softwareDate));
        drive.setSoftwareTime(CHBString(info.m_softwareTime));
        drive.setSoftwareVersion(CHBString(info.m_softwareVersion));
        drive.setVendorId(CHBString(info.m_vendorId));
        if (trace.isEnabled(8)) {
            trace.info(s_gotDrive);
            trace.info(s_numberOfSlots, drive.m_numberOfSlots);
            trace.info(s_driveType, driveTypeName(drive.m_driveType));
            trace.info(s_productId, drive.m_productId.c_str());
            trace.info(s_productVersion, drive.m_productVersion.c_str());
            trace.info(s_softwareDate, drive.m_softwareDate.c_str());
            trace.info(s_softwareTime, drive.m_softwareTime.c_str());
            trace.info(s_softwareVersion, drive.m_softwareVersion.c_str());
            trace.info(s_vendorId, drive.m_vendorId.c_str());
        }
        responseDriveInfo(drive);
    } else {
        int error = errno;
        trace.error(s_driveError, error);
        if (error == 13)
            responseFatalError(8);
    }
}

void CGInternalDriveControl::requestDiscInfo()
{
    CHBTrace trace(&traceRequest);
    trace.info(s_disc);
    CDriverLoaderInfo info;
    if (m_device.control(0xc10c0506, &info, sizeof(info), 0, m_timeout)) {
        int discType = discTypeFromDriver(info.m_discType);
        if (trace.isEnabled(8)) {
            trace.info(s_gotDisc);
            trace.info(s_discType, discTypeName(discType));
        }
        responseDiscInfo(discType);
    } else {
        int error = errno;
        trace.error(s_discError, error);
        if (error == 13)
            responseFatalError(8);
    }
}

void CGInternalDriveControl::setDriveSpeed(const int &discType, const int &speed)
{
    CHBTrace trace(&traceRequest);
    if (speed == 2) {
        responseFatalError(9);
        return;
    }
    struct {
        int m_discType;
        int m_speed;
    } setting;
    setting.m_discType = discTypeToDriver(discType);
    setting.m_speed = driveSpeedToDriver(speed);
    trace.info(s_speed);
    if (!m_device.control(0x8008050d, &setting, sizeof(setting), 0, m_timeout)) {
        int error = errno;
        trace.error(s_speedError, error);
        switch (error) {
        case 13:
            responseFatalError(8);
            break;
        case 48:
            responseFatalError(9);
            break;
        case 5:
            break;
        default:
            responseFatalError(6);
            break;
        }
    }
}

void CGInternalDriveControl::setDriveAccess(int access)
{
    CHBTrace trace(&traceRequest);
    trace.info(s_access);
    if (!m_device.control(0x8004050b, &access, sizeof(access), 0, m_timeout)) {
        int error = errno;
        trace.error(s_accessError, error);
        if (error == 48)
            responseFatalError(9);
        else
            responseFatalError(6);
    }
}
