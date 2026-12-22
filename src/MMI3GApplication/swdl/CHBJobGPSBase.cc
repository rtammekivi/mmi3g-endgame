/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZTV13CHBJobGPSBase=0x0994aa3c _ZN14CHBSWDLJobBaseC2Ev=0x08f9e198 _ZN14CHBSWDLJobBaseC2EP17CHBSWDLDataObject=0x08f9e148 _ZN14CHBSWDLJobBaseD2Ev=0x08f9e1b8 _ZN13CHBJobGPSBaseC1Ev=0x08fa1bd0 _ZN13CHBJobGPSBaseC1EP17CHBSWDLDataObject=0x08fa214c _ZN13CHBJobGPSBaseD0Ev=0x08fa1e14 _ZN13CHBJobGPSBaseD1Ev=0x08fa1d80 _ZN17CGSwdlIODeviceQNXC1ERK9CHBString=0x08fa0f0c memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBJobGPSBase.h"
#include "CHBSWDLDebugLog.h"
#include "CHBTrace.h"

extern "C" void *memcpy(void *destination, const void *source, unsigned size);
void *hbMemset(void *destination, int value, unsigned size) __asm__("FUN_0804b7cc");

extern CHBJobGPSBase *activeInstance __asm__("d_09a5c8e8");
extern int versionsRead __asm__("d_09a5c8ec");
extern int jobFinished __asm__("d_09a5c8f0");
extern unsigned lastProgress __asm__("d_09a5c8f4");
extern int dataSent __asm__("d_09a5c8f8");
extern int jobError __asm__("d_09a5c8fc");
extern const CHBTraceInfo traceIsOpened __asm__("d_09d77bb0");
extern const CHBTraceInfo traceGetStatus __asm__("d_09d77bc8");
extern const CHBTraceInfo traceGetVersions __asm__("d_09d77bd4");
extern const CHBTraceInfo traceDevctl __asm__("d_09d77be0");
extern const CHBTraceInfo traceRead __asm__("d_09d77bf8");
extern const CHBTraceInfo traceClose __asm__("d_09d77c04");
extern const CHBTraceInfo traceOpen __asm__("d_09d77c10");
extern const CHBTraceInfo traceExecute __asm__("d_09d77c1c");
extern const CHBTraceInfo traceInit __asm__("d_09d77c34");
extern const CHBTraceInfo traceDestructor __asm__("d_09d77c4c");
extern const CHBTraceInfo traceConstructor __asm__("d_09d77c64");
extern const char defaultName[] __asm__("s_0994aa64");
extern const char msgDefaultConstructor[] __asm__("s_0994aa70");
extern const char nullDevice[] __asm__("s_0994aaa4");
extern const char emptyName[] __asm__("s_0994aab0");
extern const char msgInitDriver[] __asm__("s_0994aab4");
extern const char msgInitFile[] __asm__("s_0994aad8");
extern const char msgInitNoName[] __asm__("s_0994ab0c");
extern const char msgInitNameNotStored[] __asm__("s_0994ab3c");
extern const char msgInitNoData[] __asm__("s_0994ab80");
extern const char msgInitNoDriver[] __asm__("s_0994aba8");
extern const char msgConstructor[] __asm__("s_0994abd8");
extern const char driverPath[] __asm__("s_0994ac08");
extern const char msgNotInitialized[] __asm__("s_0994ac1c");
extern const char msgClose[] __asm__("s_0994aca8");
extern const char msgCloseFailed[] __asm__("s_0994acd0");
extern const char msgCloseError[] __asm__("s_0994ad0c");
extern const char textYes[] __asm__("s_0994ad54");
extern const char textNo[] __asm__("s_0994ad58");
extern const char msgReadError[] __asm__("s_0994ad5c");
extern const char msgDevctlError[] __asm__("s_0994adcc");
extern const char msgVersionsNotOpened[] __asm__("s_0994ae10");
extern const char msgVersionsNullPointer[] __asm__("s_0994ae54");
extern const char msgBeforeDevctl[] __asm__("s_0994aea0");
extern const char msgAfterDevctl[] __asm__("s_0994aed0");
extern const char msgIllegalVersion[] __asm__("s_0994af00");
extern const char msgDevctlFalse[] __asm__("s_0994af40");
extern const char msgVersions[] __asm__("s_0994af84");
extern const char msgHardwareModel[] __asm__("s_0994afac");
extern const char msgHardwareVersion[] __asm__("s_0994afc4");
extern const char msgSoftwareVersion[] __asm__("s_0994afdc");
extern const char msgConfigFile[] __asm__("s_0994aff4");
extern const char msgConfigVersion[] __asm__("s_0994b00c");
extern const char msgSoftwareText[] __asm__("s_0994b030");
extern const char msgHardwareText[] __asm__("s_0994b048");
extern const char msgAuxiliaryText[] __asm__("s_0994b060");
extern const char msgOpen[] __asm__("s_0994b078");
extern const char msgOpenError[] __asm__("s_0994b0a4");
extern const char msgOpenFailed[] __asm__("s_0994b0f0");
extern const char msgOpenVersions[] __asm__("s_0994b128");
extern const char msgExecuteNotInitialized[] __asm__("s_0994b174");
extern const char msgExecuteFinished[] __asm__("s_0994b1b0");
extern const char msgExecuteOpen[] __asm__("s_0994b1e4");
extern const char msgExecuteOpenFailed[] __asm__("s_0994b210");
extern const char msgExecuteNotOpened[] __asm__("s_0994b24c");
extern const char msgExecuteOpened[] __asm__("s_0994b284");
extern const char msgExecuteSend[] __asm__("s_0994b2b4");
extern const char msgExecuteProgress[] __asm__("s_0994b2e8");
extern const char msgExecuteError[] __asm__("s_0994b314");
extern const char msgExecuteClose[] __asm__("s_0994b348");
extern const char msgStatus[] __asm__("s_0994b378");
extern const char msgStatusBefore[] __asm__("s_0994b398");
extern const char msgStatusAfter[] __asm__("s_0994b3dc");
extern const char msgStatusBeforeResult[] __asm__("s_0994b420");
extern const char msgStatusAfterResult[] __asm__("s_0994b464");
extern const char textTrue[] __asm__("s_0994b4a8");
extern const char textFalse[] __asm__("s_0994b4b0");
extern const char msgStatusReturned[] __asm__("s_0994b4b8");
extern const char msgStatusError[] __asm__("s_0994b4d0");

struct CGpsStatusRequest {
    int m_index;
    int m_status;
    int m_value;
};

enum { ErrorParameter = 0x1000, ErrorNotOpened = 0x2200 };

CHBJobGPSBase::CHBJobGPSBase()
    : m_driver(0)
    , m_driverName(defaultName)
    , m_instance(0)
    , m_initialized(0)
    , m_scale(1.0f)
    , m_length(0)
    , m_fileName(defaultName)
    , m_error(0)
{
    CHBTrace trace(&traceConstructor);
    m_initialized = 0;
    m_state = 0;
    m_instance = this;
    trace.info(msgDefaultConstructor);
    swdlDebugLog(msgDefaultConstructor);
}

CHBJobGPSBase::CHBJobGPSBase(CHBSWDLDataObject *dataObject)
    : CHBSWDLJobBase(dataObject)
    , m_driver(0)
    , m_driverName(defaultName)
    , m_instance(0)
    , m_initialized(0)
    , m_scale(1.0f)
    , m_length(0)
    , m_fileName(defaultName)
    , m_error(0)
{
    CHBTrace trace(&traceConstructor);
    CHBString driver(driverPath);
    m_initialized = 0;
    m_state = 0;
    m_instance = this;
    trace.info(msgConstructor, driver.c_str());
    swdlDebugLog(msgConstructor, driver.c_str());
    m_instance->init(dataObject, driver, 0);
}

CHBJobGPSBase::~CHBJobGPSBase()
{
    CHBTrace trace(&traceDestructor);
    release();
    m_fileName = nullDevice;
    m_driverName = emptyName;
    m_driver = 0;
    m_instance = 0;
}

void CHBJobGPSBase::init(CHBSWDLDataObject *dataObject, const CHBString &driver, int error)
{
    CHBTrace trace(&traceInit);
    m_error = error;
    m_scale = 1.0f;
    m_state = 1;
    if (!m_initialized) {
        int length = 0;
        int ready = 0;
        m_fileName = nullDevice;
        m_driverName = emptyName;
        m_driver = 0;
        m_length = 0;
        hbMemset(&m_versions, 0, sizeof(m_versions));
        m_dataObject = dataObject;
        if (m_dataObject) {
            m_length = m_dataObject->length();
        }
        m_scale = m_length;
        length = driver.length();
        if (length) {
            m_driverName = driver;
            trace.info(msgInitDriver, m_driverName.c_str());
            swdlDebugLog(msgInitDriver, m_driverName.c_str());
            m_driver = new CGSwdlIODeviceQNX(m_driverName);
            if (m_driver) {
                if (m_length && m_dataObject) {
                    m_fileName = m_dataObject->path().c_str();
                    trace.info(msgInitFile, m_fileName.c_str(), m_length / 1024);
                    swdlDebugLog(msgInitFile, m_fileName.c_str(), m_length / 1024);
                    ready = 1;
                } else if (m_error == 1) {
                    ready = 1;
                }
            }
        }
        if (ready) {
            m_initialized = 1;
            m_instance = this;
        } else {
            if (!length) {
                trace.info(msgInitNoName);
                swdlDebugLog(msgInitNoName);
            }
            if (m_driverName != driver) {
                trace.info(msgInitNameNotStored);
                swdlDebugLog(msgInitNameNotStored);
            }
            if (!m_length) {
                trace.info(msgInitNoData);
                swdlDebugLog(msgInitNoData);
            }
            if (!m_driver) {
                trace.info(msgInitNoDriver);
                swdlDebugLog(msgInitNoDriver);
            }
        }
    }
    setInitialProgress((unsigned)(m_scale * 100.0f));
}

int CHBJobGPSBase::isOpened()
{
    CHBTrace trace(&traceIsOpened);
    int result = 0;
    if (m_initialized == 1 && m_instance == activeInstance)
        result = 1;
    if (!m_initialized) {
        trace.info(msgNotInitialized);
        swdlDebugLog(msgNotInitialized);
    }
    return result;
}

int CHBJobGPSBase::close()
{
    CHBTrace trace(&traceClose);
    if (isOpened() && m_driver) {
        if (m_driver->isOpen() == 1) {
            trace.info(msgClose);
            swdlDebugLog(msgClose);
            m_driver->close();
            if (m_driver->isOpen() == 1) {
                trace.info(msgCloseFailed);
                swdlDebugLog(msgCloseFailed);
            }
            int error = m_driver->lastError();
            if (error > 2) {
                trace.info(msgCloseError, error);
                swdlDebugLog(msgCloseError, error);
            }
            hbSleep(50);
        }
        if (!m_driver->isOpen())
            activeInstance = 0;
    }
    return !m_instance->isOpened();
}

int CHBJobGPSBase::read(void *buffer, int size)
{
    CHBTrace trace(&traceRead);
    int result = 0;
    int opened = isOpened();
    if (opened && ((size != 0) & (buffer != 0)) != 0 && m_driver) {
        hbMemset(buffer, 0, size);
        result = m_driver->read(buffer, size, 2000);
    } else {
        trace.info(msgReadError, buffer, size, opened ? textYes : textNo);
        swdlDebugLog(msgReadError, buffer, size, opened ? textYes : textNo);
    }
    return result;
}

int CHBJobGPSBase::devctl(int command, void *buffer, int size, int *info)
{
    CHBTrace trace(&traceDevctl);
    int opened = isOpened();
    int result = 0;
    if (info)
        *info = 0;
    if (opened && ((size != 0) & (buffer != 0)) != 0 && m_driver) {
        result = m_driver->devctl(command, buffer, size, info, 2000);
    } else {
        trace.info(msgDevctlError, command, buffer, size, opened ? textYes : textNo);
        swdlDebugLog(msgDevctlError, command, buffer, size, opened ? textYes : textNo);
    }
    return result;
}

static inline int isIllegalVersion(unsigned version)
{
    return version == 0 || version == 0xffffffff;
}

int CHBJobGPSBase::getGpsHwSwVersions(CGpsVersions *versions)
{
    CHBTrace trace(&traceGetVersions);
    unsigned major;
    int error = 0;
    if (!isOpened()) {
        trace.info(msgVersionsNotOpened);
        swdlDebugLog(msgVersionsNotOpened);
        error = ErrorNotOpened;
    } else if (!versions || !m_driver) {
        trace.info(msgVersionsNullPointer);
        swdlDebugLog(msgVersionsNullPointer);
        error = ErrorParameter;
    } else {
        hbMemset(versions, 0, sizeof(*versions));
        int command = m_driver->controlCode(CGSwdlIODeviceQNX::ControlVersions);
        if (!versionsRead) {
            int info = error;
            trace.info(msgBeforeDevctl, command, sizeof(m_versions), info);
            swdlDebugLog(msgBeforeDevctl, command, sizeof(m_versions), info);
            int result = devctl(command, &m_versions, sizeof(m_versions), &info);
            trace.info(msgAfterDevctl, command, sizeof(m_versions), info);
            swdlDebugLog(msgAfterDevctl, command, sizeof(m_versions), info);
            if (result == 1) {
                if (isIllegalVersion(m_versions.m_softwareVersion)) {
                    trace.info(msgIllegalVersion, m_versions.m_softwareVersion);
                    swdlDebugLog(msgIllegalVersion, m_versions.m_softwareVersion);
                    error = ErrorNotOpened;
                } else {
                    versionsRead = 1;
                }
            } else {
                trace.info(msgDevctlFalse);
                swdlDebugLog(msgDevctlFalse);
                error = ErrorNotOpened;
            }
        }
        if (versionsRead == 1) {
            memcpy(versions, &m_versions, sizeof(m_versions));
            unsigned version = versions->m_configVersion;
            major = version >> 16;
            unsigned minor = (version >> 8) & 0xff;
            unsigned patch = version & 0xff;
            trace.info(msgVersions);
            swdlDebugLog(msgVersions);
            trace.info(msgHardwareModel, versions->m_hardwareModel);
            swdlDebugLog(msgHardwareModel, versions->m_hardwareModel);
            trace.info(msgHardwareVersion, versions->m_hardwareVersion);
            swdlDebugLog(msgHardwareVersion, versions->m_hardwareVersion);
            trace.info(msgSoftwareVersion, versions->m_softwareVersion);
            swdlDebugLog(msgSoftwareVersion, versions->m_softwareVersion);
            trace.info(msgConfigFile, versions->m_configFile);
            swdlDebugLog(msgConfigFile, versions->m_configFile);
            trace.info(msgConfigVersion, major, minor, patch);
            swdlDebugLog(msgConfigVersion, major, minor, patch);
            trace.info(msgSoftwareText, versions->m_software);
            swdlDebugLog(msgSoftwareText, versions->m_software);
            trace.info(msgHardwareText, versions->m_hardware);
            swdlDebugLog(msgHardwareText, versions->m_hardware);
            trace.info(msgAuxiliaryText, versions->m_auxiliary);
            swdlDebugLog(msgAuxiliaryText, versions->m_auxiliary);
            trace.info(msgAuxiliaryText, versions->m_auxiliary2);
            swdlDebugLog(msgAuxiliaryText, versions->m_auxiliary2);
        }
    }
    return error;
}

int CHBJobGPSBase::open(CGpsVersions *versions)
{
    CHBTrace trace(&traceOpen);
    if (!isBusy() && !isOpened() && m_initialized == 1 && m_driver) {
        if (!m_driver->isOpen()) {
            trace.info(msgOpen);
            swdlDebugLog(msgOpen);
            m_driver->open(CGSwdlIODeviceQNX::ReadWrite);
            hbSleep(100);
            int error = m_driver->lastError();
            if (error > 2) {
                trace.info(msgOpenError, error);
                swdlDebugLog(msgOpenError, error);
            }
            if (!m_driver->isOpen()) {
                trace.info(msgOpenFailed);
                swdlDebugLog(msgOpenFailed);
            }
        }
        if (m_driver->isOpen() == 1) {
            activeInstance = m_instance;
            hbMemset(versions, -1, sizeof(*versions));
            int error = getGpsHwSwVersions(versions);
            if (error) {
                trace.info(msgOpenVersions, error, error);
                swdlDebugLog(msgOpenVersions, error, error);
                return 0;
            }
        }
    }
    return isOpened();
}

void CHBJobGPSBase::execute()
{
    CHBTrace trace(&traceExecute);
    CGpsVersions versions;
    unsigned progress = 0;
    if (m_error) {
        jobError = ErrorParameter;
    } else if (!m_initialized) {
        trace.info(msgExecuteNotInitialized);
        swdlDebugLog(msgExecuteNotInitialized);
        if (!jobError)
            jobError = ErrorParameter;
    } else if (jobFinished == 1) {
        trace.info(msgExecuteFinished);
        swdlDebugLog(msgExecuteFinished);
    } else {
        m_state = 1;
        if (!isOpened() && !dataSent) {
            trace.info(msgExecuteOpen);
            swdlDebugLog(msgExecuteOpen);
            if (open(&versions) != 1) {
                trace.info(msgExecuteOpenFailed);
                swdlDebugLog(msgExecuteOpenFailed);
                jobError = ErrorNotOpened;
            }
            if (!isOpened()) {
                trace.info(msgExecuteNotOpened);
                swdlDebugLog(msgExecuteNotOpened);
                hbSleep(100);
            } else {
                trace.info(msgExecuteOpened);
                swdlDebugLog(msgExecuteOpened);
            }
        }
        if (isOpened() == 1 && !jobError && m_state == 1) {
            if (!dataSent) {
                trace.info(msgExecuteSend);
                swdlDebugLog(msgExecuteSend);
                sendData(m_fileName);
                dataSent = 1;
            }
            jobError = scanProgress(&progress);
            if (progress > 100)
                progress = 100;
            trace.info(msgExecuteProgress, progress);
            swdlDebugLog(msgExecuteProgress, progress);
        }
    }
    if (isFinished() == 1 || jobError) {
        if (jobError) {
            trace.info(msgExecuteError);
            swdlDebugLog(msgExecuteError);
        }
        if (isOpened() == 1 && m_initialized == 1) {
            trace.info(msgExecuteClose);
            swdlDebugLog(msgExecuteClose);
            close();
        }
        jobFinished = 1;
        progress = 100;
    }
    CHBSWDLJobBase::progress((unsigned)((progress - lastProgress) * m_scale));
    lastProgress = progress;
    if (jobFinished == 1 && m_state == 1) {
        finish(jobError);
        hbSleep(100);
    }
}

int CHBJobGPSBase::getStatus(char *status, int size)
{
    CHBTrace trace(&traceGetStatus);
    int opened = isOpened();
    int result = 0;
    if (opened && ((size != 0) & (status != 0)) != 0) {
        trace.info(msgStatus);
        swdlDebugLog(msgStatus);
        hbMemset(status, 0, size);
        if (isControlOnly()) {
            CGpsStatusRequest request;
            CGpsStatusRequest *data = &request;
            int command = m_driver->controlCode(CGSwdlIODeviceQNX::ControlFinish);
            int info = 0;
            for (int i = 0; i < size; i++) {
                int success;
                request.m_status = 0;
                request.m_value = 0;
                info = 0;
                request.m_index = i;
                hbSleep(50);
                if (request.m_index != 3) {
                    trace.info(msgStatusBefore, command, request.m_index, request.m_value, data->m_status, sizeof(request), info);
                    swdlDebugLog(msgStatusBefore, command, request.m_index, request.m_value, data->m_status, sizeof(request), info);
                    success = devctl(command, data, sizeof(request), &info);
                    trace.info(msgStatusAfter, command, request.m_index, request.m_value, data->m_status, sizeof(request), info);
                    swdlDebugLog(msgStatusAfter, command, request.m_index, request.m_value, data->m_status, sizeof(request), info);
                } else {
                    trace.info(msgStatusBeforeResult, command, request.m_index, request.m_value, data->m_status, sizeof(request), info);
                    swdlDebugLog(msgStatusBeforeResult, command, request.m_index, request.m_value, data->m_status, sizeof(request), info);
                    success = devctl(command, data, sizeof(request), &info);
                    trace.info(msgStatusAfterResult, command, request.m_index, request.m_value, data->m_status, sizeof(request), info);
                    swdlDebugLog(msgStatusAfterResult, command, request.m_index, request.m_value, data->m_status, sizeof(request), info);
                }
                trace.info(msgStatusReturned, success == 1 ? textTrue : textFalse);
                swdlDebugLog(msgStatusReturned, success == 1 ? textTrue : textFalse);
                status[i] = request.m_value;
                result++;
            }
            hbSleep(50);
        } else {
            result = read(status, size);
        }
    } else {
        trace.info(msgStatusError, status, size, opened ? textYes : textNo);
        swdlDebugLog(msgStatusError, status, size, opened ? textYes : textNo);
    }
    return result;
}
