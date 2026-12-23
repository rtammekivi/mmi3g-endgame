/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CSwdlStringListC1Ev=0x080642b0 _ZN15CSwdlStringListD1Ev=0x0804d4b0 _ZN13CSwdlByteListC1Ev=0x08085636 _ZN13CSwdlByteListD1Ev=0x0808588c _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 sscanf=0x0804b4d8 _ZdlPv=0x0807e414 memset=0x0804b7cc _ZN16CSWDLDevCtrlBaseD2Ev=0x080753b4 _ZN23CSwdlVersionEventClientD2Ev=0x0860cb80 _ZThn20_N20CSWDLDevCtrlProgressD1Ev=0x0861df60 _ZThn20_N20CSWDLDevCtrlProgressD0Ev=0x0861dcc4 _ZThn224_N20CSWDLDevCtrlProgressD1Ev=0x0861df50 _ZThn224_N20CSWDLDevCtrlProgressD0Ev=0x0861dcb4 _ZThn240_N20CSWDLDevCtrlProgressD1Ev=0x0861df40 _ZThn240_N20CSWDLDevCtrlProgressD0Ev=0x0861dca4 _ZThn256_N20CSWDLDevCtrlProgressD1Ev=0x0861df30 _ZThn256_N20CSWDLDevCtrlProgressD0Ev=0x0861dc94 _ZThn268_N20CSWDLDevCtrlProgressD1Ev=0x0861df20 _ZThn268_N20CSWDLDevCtrlProgressD0Ev=0x0861dc84 _ZThn284_N20CSWDLDevCtrlProgressD1Ev=0x0861df10 _ZThn284_N20CSWDLDevCtrlProgressD0Ev=0x0861dc74 _ZThn296_N20CSWDLDevCtrlProgressD1Ev=0x0861df00 _ZThn296_N20CSWDLDevCtrlProgressD0Ev=0x0861dc64 _ZThn312_N20CSWDLDevCtrlProgressD1Ev=0x0861def0 _ZThn312_N20CSWDLDevCtrlProgressD0Ev=0x0861dc54 _ZThn328_N20CSWDLDevCtrlProgressD1Ev=0x0861dee0 _ZThn328_N20CSWDLDevCtrlProgressD0Ev=0x0861dc44 _ZN20CSWDLDevCtrlProgressD1Ev=0x0861df6c _ZN20CSWDLDevCtrlProgressD0Ev=0x0861dcd0 _ZN20CSWDLDevCtrlProgressC1Ev=0x0861e6e4 _ZTV20CSWDLDevCtrlProgress=0x095a7a78 _ZN20CSWDLDevCtrlProgress12onPopupEventERK15CSwdlPopupEvent=0x0861d288 _ZThn224_N20CSWDLDevCtrlProgress12onPopupEventERK15CSwdlPopupEvent=0x0861d278 _ZN20CSWDLDevCtrlProgress7onTimerEi=0x0861eb0c _ZThn328_N20CSWDLDevCtrlProgress7onTimerEi=0x0861eafc _ZN19CSwdlConnectionInfoC1Ev=0x087253a0 _ZN19CSwdlConnectionInfoD1Ev=0x08725420 _ZN20CSwdlModuleStateListC1Ev=0x0861cb5c _ZN20CSwdlModuleStateListD1Ev=0x0861d890 _ZN21CSwdlDownloadProgressC1Ev=0x0861ca34 _ZN15CSwdlFlashStateC1Ev=0x0861ca58 _ZN13CSwdlTimerMapC1Ev=0x0861e648 _ZN13CSwdlTimerMapD1Ev=0x0861db94 _ZN15CSwdlCounterMapC1Ev=0x0861e6cc _ZN15CSwdlCounterMapD1Ev=0x0861dc2c _ZN15CSwdlMediumListC1Ev=0x0810f770 _ZN15CSwdlMediumListD1Ev=0x08111b6c _ZN10CSwdlTimerC1EP18CSwdlTimerListenerRK9CHBString=0x086ed008 _ZN10CSwdlTimerD1Ev=0x086ed054 _ZN20CSPHSwdlProgressStubC2Ev=0x0862e674 _ZN20CSPHSwdlProgressStubD2Ev=0x0862e6a4 _ZN21CSwdlPopupEventClientC2Ev=0x0861d928 _ZN21CSwdlPopupEventClientD2Ev=0x0861d8e8 _ZN21CSwdlFlashEventClientC2Ev=0x0861d94c _ZN21CSwdlFlashEventClientD2Ev=0x0861d908 _ZN23CSwdlVersionEventClientC2Ev=0x0860cbc0 _ZN18CSwdlTimerListenerC2Ev=0x0808581c _ZN18CSwdlTimerListenerD2Ev=0x080857fc _ZN27CSPHSwdlSelectionClientBaseC2EPv=0x087282a0 _ZN27CSPHSwdlSelectionClientBaseD2Ev=0x0872830c _ZN24CSPSwdlDevCtrlClientBaseC2EPv=0x086c070c _ZN24CSPSwdlDevCtrlClientBaseD2Ev=0x086c0778 _ZN16CSWDLDevCtrlBaseC2Ev=0x08075388 _stricmp=0x0804c7c4 system=0x085d08d4 statvfs64=0x086e90b4 open=0x086e86f4 devctl=0x086e8bdc close=0x086e8aac __get_errno_ptr=0x0804acc0 */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainerClient.h"
#include "CSWDLDevCtrlProgress.h"

extern const CHBTraceInfo tiFormatDisk __asm__("d_09ce315c");
extern const CHBTraceInfo tiRequestUserInput __asm__("d_09ce3168");
extern const CHBTraceInfo tiUserFeedback __asm__("d_09ce3174");
extern const CHBTraceInfo tiTaskOfModule __asm__("d_09ce3180");
extern const CHBTraceInfo tiTaskOfDevice __asm__("d_09ce318c");
extern const CHBTraceInfo tiProgressTimer __asm__("d_09ce3198");

extern const char sRequestUserInput[] __asm__("s_095a7e6c");
extern const char sSoftwareDownloadSelection[] __asm__("s_095a8098");
extern const char sSoftwareDownloadPresCtrl[] __asm__("s_095a80b4");
extern const char sSWDLProgressCheckDevicesReconnected[] __asm__("s_095a80d0");
extern const char sSWDLCustomerFeedback[] __asm__("s_095a80f4");
extern const char sText26[] __asm__("s_095a810c");
extern const char sText0[] __asm__("s_095a7ef0");
extern const char sSWDLDialogActiveAndCustomerFeedbackTimedOutE[] __asm__("s_095a8110");
extern const char sColon[] __asm__("s_095a7df0");
extern const char sCSWDLDevCtrlProgressCpp[] __asm__("s_095a7dd0");
extern const char sText9d[] __asm__("s_095a8158");
extern const char sFlashTimeoutTimerExipredUpdateVs[] __asm__("s_095a815c");
extern const char sFlashTimeoutTimerNotFound[] __asm__("s_095a81a0");
extern const char sDinitStatvfs64Failed[] __asm__("s_095a7ef4");
extern const char sQnx4[] __asm__("s_095a7f18");
extern const char sQnx6[] __asm__("s_095a7f20");
extern const char sDinitWrongFs[] __asm__("s_095a7f28");
extern const char sDinitOpenFailed[] __asm__("s_095a7f40");
extern const char sDinitMountedOnFailed[] __asm__("s_095a7f5c");
extern const char sHDDFormatFromSWDL[] __asm__("s_095a7f80");
extern const char sDinitHQ[] __asm__("s_095a7f98");
extern const char sFS4[] __asm__("s_095a7fa8");
extern const char sDinitCall[] __asm__("s_095a7fb0");
extern const char sDinitFinished[] __asm__("s_095a7fc8");
extern const char sHDD[] __asm__("s_095a7fd8");
extern const char sMkqnx6fsQ[] __asm__("s_095a7fdc");
extern const char sFS6[] __asm__("s_095a7fec");
extern const char sMkqnx6fsCall[] __asm__("s_095a7ff4");
extern const char sMkqnx6fsFinished[] __asm__("s_095a8010");
extern const char sReactivateUserSwdlAfterLateUserFeedback[] __asm__("s_095a7e9c");
extern const char sReceivedUserFeedbackWithinTime[] __asm__("s_095a7ecc");
extern const char sReturnInvalidTaskIdFor[] __asm__("s_095a7e10");
extern const char sNumber[] __asm__("s_095a7df4");
extern const char sFound0xFor[] __asm__("s_095a7df8");
extern const char sSlash[] __asm__("s_095a7dec");

struct CSwdlFileSystemInfo {
    int m_0[15];
    char m_type[16];
    int m_4c[23];
};

extern "C" int sscanf(const char *s, const char *format, ...);
extern "C" void *memset(void *s, int c, unsigned n);
extern "C" int _stricmp(const char *a, const char *b);
extern "C" int system(const char *command);
extern "C" int statvfs64(const char *path, CSwdlFileSystemInfo *info);
extern "C" int open(const char *path, int flags, int mode);
extern "C" int devctl(int fd, int command, void *data, unsigned size, int *info);
extern "C" int close(int fd);
extern "C" int *__get_errno_ptr();
void logEvent(const char *device, int id, const char *text, int, int) __asm__("FUN_09027c40");

enum { DEVCTL_MOUNTED_ON = 0x41000210 };

CSWDLDevCtrlProgress::CSWDLDevCtrlProgress()
    : CSPHSwdlSelectionClientBase((void *)sSoftwareDownloadSelection),
      CSPSwdlDevCtrlClientBase((void *)sSoftwareDownloadPresCtrl),
      m_reconnectTimer(this, sSWDLProgressCheckDevicesReconnected), m_feedbackTimer(this, sSWDLCustomerFeedback),
      m_feedbackExpired(0), m_rebooting(0)
{
    subscribePopupEvents();
    subscribeVersionEvents();
    subscribeFlashEvents();
    CSPHSwdlSelectionClientBase::request(0xc0000000, true);
    CSPHSwdlSelectionClientBase::request(0xc0000000, false);
    CSPSwdlDevCtrlClientBase::request(0xc0000000, true);
    CSPSwdlDevCtrlClientBase::request(0xc0000000, false);
}

CSWDLDevCtrlProgress::~CSWDLDevCtrlProgress()
{
    unsubscribePopupEvents();
    unsubscribeVersionEvents();
    unsubscribeFlashEvents();
}

void CSWDLDevCtrlProgress::onTimer(int timer)
{
    CHBTrace trace(&tiProgressTimer);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    if (m_reconnectTimer.isExpired(timer)) {
        if (missingDevices().count() > 0) {
            CHBString text;
            for (int i = 0; i < missingDevices().count(); i++) {
                if (text.isEmpty())
                    text = missingDevices()[i];
                else
                    text.append(CHBString(sText26) + missingDevices()[i]);
            }
            requestUserInput(5, sText0, 0, 0, 0, text);
        }
    } else if (m_feedbackTimer.isExpired(timer)) {
        trace.warning(sSWDLDialogActiveAndCustomerFeedbackTimedOutE);
        m_feedbackExpired = 1;
        container->variant()->setUserSwdlActive(0);
    } else {
        for (int i = 0; i < m_flashTimers.count(); i++) {
            CSwdlTimer *flashTimer = m_flashTimers.at(i);
            if (flashTimer && flashTimer->isExpired(timer)) {
                CHBString name = flashTimer->name();
                int index = m_timeouts.indexOf(name);
                if (index != -1) {
                    m_timeouts.at(index)++;
                    CSwdlString key(name);
                    int colon = key.indexOf(sColon, 0);
                    if (colon == -1)
                        hbAssert(552, sCSWDLDevCtrlProgressCpp);
                    CHBString hex = key.mid(colon + 1).string();
                    int address = 0;
                    sscanf(hex.c_str(), sText9d, &address);
                    CASWDLDownloadQueue *queue = container->downloadQueue();
                    int update = m_updateTarget.isEmpty()
                        || m_updateTarget.begin() == m_updateTarget.find(queue->targetName(address).string());
                    if (update)
                        container->variant()->reportProgress(5, address, sText0, 0);
                    if (trace.isEnabled(64))
                        trace.debug(sFlashTimeoutTimerExipredUpdateVs, name.c_str(), update,
                                    m_updateTarget.c_str(), queue->targetName(address).c_str(), hex.c_str(),
                                    m_updateTarget.isEmpty());
                    break;
                }
                trace.warning(sFlashTimeoutTimerNotFound, name.c_str());
            }
        }
    }
}

int CSWDLDevCtrlProgress::errorOfFile(int file)
{
    int error = 1;
    CHBString name = timerName(file);
    if (m_flashTimers.indexOf(name) != -1) {
        error = 22;
    } else {
        switch (CASWDownloadCtrlDataContainer::instance()->downloadQueue()->state(file)) {
        case 17:
            error = 2;
            break;
        case 18:
            error = 3;
            break;
        case 19:
            error = 4;
            break;
        case 20:
            error = 5;
            break;
        case 7:
            error = 7;
            break;
        case 8:
            error = 6;
            break;
        }
    }
    return error;
}

void CSWDLDevCtrlProgress::formatDisk(const CHBString &device)
{
    CHBTrace trace(&tiFormatDisk);
    CHBString path = CSwdlString(device).devicePath().string();
    CSwdlFileSystemInfo info;
    int result = statvfs64(path.c_str(), &info);
    if (result != 0) {
        hbAssert(1372, sCSWDLDevCtrlProgressCpp);
        do {
            trace.error(sDinitStatvfs64Failed, path.c_str(), result, *__get_errno_ptr());
        } while (0);
        return;
    }
    if (_stricmp(info.m_type, sQnx4) != 0 && _stricmp(info.m_type, sQnx6) != 0) {
        hbAssert(1380, sCSWDLDevCtrlProgressCpp);
        trace.error(sDinitWrongFs, path.c_str(), info.m_type);
        return;
    }
    char disk[400];
    memset(disk, 0, sizeof disk);
    int fd = open(path.c_str(), 0, 0);
    if (fd == -1) {
        hbAssert(1391, sCSWDLDevCtrlProgressCpp);
        trace.error(sDinitOpenFailed, path.c_str(), *__get_errno_ptr());
        return;
    }
    result = devctl(fd, DEVCTL_MOUNTED_ON, disk, sizeof disk, 0);
    if (result != 0) {
        hbAssert(1401, sCSWDLDevCtrlProgressCpp);
        trace.error(sDinitMountedOnFailed, path.c_str(), result, *__get_errno_ptr());
        close(fd);
        return;
    }
    close(fd);
    CSwdlString message(sHDDFormatFromSWDL);
    message.append(CSwdlString(disk));
    if (_stricmp(info.m_type, sQnx4) == 0) {
        CSwdlString command(sDinitHQ);
        command.append(CSwdlString(disk));
        message.append(CSwdlString(sFS4));
        if (trace.isEnabled(64))
            trace.debug(sDinitCall, command.c_str(), path.c_str());
        system(command.c_str());
        trace.info(sDinitFinished);
        logEvent(sHDD, 69, message.c_str(), 0, 0);
    } else if (_stricmp(info.m_type, sQnx6) == 0) {
        CSwdlString command(sMkqnx6fsQ);
        command.append(CSwdlString(disk));
        message.append(CSwdlString(sFS6));
        if (trace.isEnabled(64))
            trace.debug(sMkqnx6fsCall, command.c_str(), path.c_str());
        system(command.c_str());
        trace.info(sMkqnx6fsFinished);
        logEvent(sHDD, 69, message.c_str(), 0, 0);
    } else {
        hbAssert(1436, sCSWDLDevCtrlProgressCpp);
    }
}

void CSWDLDevCtrlProgress::onPopupEvent(const CSwdlPopupEvent &event)
{
    const CSwdlPopup &popup = event.m_event;
    if (popup.state() == 2) {
        m_rebooting = 1;
        setDownloadState(1);
    } else if (popup.state() == 1) {
        setDownloadState(0);
    } else if (popup.state() == 3) {
        setDownloadState(3);
    } else if (popup.state() == 4) {
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        startFeedbackTimer();
        setDownloadState(2);
        container->confirmReboot();
    } else if (popup.state() == 7) {
        setPendingDevices(popup.devices());
    } else if (popup.state() == 6) {
        int id = popup.id();
        CHBString text = popup.text();
        int timeout = popup.timeout();
        int button = popup.defaultButton();
        CHBString buttons = popup.buttons();
        requestUserInput(id, text, 0, timeout, button, buttons);
    } else if (popup.state() == 5) {
        CHBString text = popup.text();
        setError(popup.id(), text);
    } else if (popup.state() == 8) {
        onUserFeedback();
    } else {
        hbAssert(211, sCSWDLDevCtrlProgressCpp);
    }
}

void CSWDLDevCtrlProgress::onUserFeedback()
{
    CHBTrace trace(&tiUserFeedback);
    if (CASWDownloadCtrlDataContainer::instance()->isUserSwdl()) {
        if (m_feedbackExpired) {
            trace.info(sReactivateUserSwdlAfterLateUserFeedback);
            m_feedbackExpired = 0;
            CASWDownloadCtrlDataContainer::instance()->variant()->setUserSwdlActive(1);
        } else {
            trace.info(sReceivedUserFeedbackWithinTime);
            m_feedbackTimer.stop();
        }
    } else if (m_feedbackTimer.isRunning()) {
        hbAssert(1270, sCSWDLDevCtrlProgressCpp);
    }
}

int CSWDLDevCtrlProgress::taskOfDevice(const CHBString &text)
{
    CHBTrace trace(&tiTaskOfDevice);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CASWDLTaskTable *tasks = container->tasks();
    if ((unsigned)text.length() < 2) {
        if (trace.isEnabled(64))
            trace.debug(sReturnInvalidTaskIdFor, text.c_str());
        return tasks->invalidTask();
    }
    int instance = 0;
    if (sscanf(text.mid(1).c_str(), sNumber, &instance) != 1) {
        if (trace.isEnabled(64))
            trace.debug(sReturnInvalidTaskIdFor, text.c_str());
        return tasks->invalidTask();
    }
    CSwdlString name(text.left(text.length() - 2));
    CASWDLDeviceEntry *device = container->deviceTable()->find(name, instance);
    int task = device ? device->taskId() : tasks->invalidTask();
    if (trace.isEnabled(64))
        trace.debug(sFound0xFor, task, name.c_str(), instance);
    return task;
}

int CSWDLDevCtrlProgress::taskOfModule(const CHBString &text)
{
    CHBTrace trace(&tiTaskOfModule);
    CSwdlString name(text.c_str());
    int position = name.indexOf(sSlash, 0);
    if (position != -1)
        name = name.mid(0, position);
    int instance = 0;
    position = name.indexOf(sColon, 0);
    if (position != -1) {
        sscanf(name.mid(position + 1).c_str(), sNumber, &instance);
        name = name.mid(0, position);
    }
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CASWDLDeviceEntry *device = container->deviceTable()->find(name, instance);
    CASWDLTaskTable *tasks = container->tasks();
    int task = device ? device->taskId() : tasks->invalidTask();
    if (trace.isEnabled(64))
        trace.debug(sFound0xFor, task, name.c_str(), instance);
    return task;
}

void CSWDLDevCtrlProgress::updateConnectionInfo()
{
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CSwdlConnectionInfo info;
    info.m_connection = container->connectionState();
    info.m_valid = 1;
    info.m_network = container->networkState();
    container->diagnosisState(&info.m_diagnosis, &info.m_session, &info.m_locked);
    if (info.m_network)
        info.m_online = 1;
    else
        info.m_online = 0;
    if (connectionInfo() != info)
        setConnectionInfo(info);
}

void CSWDLDevCtrlProgress::requestUserInput(const int &id, const CHBString &text, int timeout, int button, const int count,
                                            const CHBString &buttons)
{
    CHBTrace trace(&tiRequestUserInput);
    if (m_rebooting) {
        if (trace.isEnabled(64))
            trace.debug(sRequestUserInput, id, text.c_str(), timeout, button, count, buttons.c_str());
    } else {
        CSPHSwdlProgressStub::requestUserInput(id, text, timeout, button, count, buttons);
        startFeedbackTimer();
    }
}
