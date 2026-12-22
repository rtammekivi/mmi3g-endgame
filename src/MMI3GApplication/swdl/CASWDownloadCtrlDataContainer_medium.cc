/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN20CSwdlLocalFileSystemC1EP14CSwdlFileModesi=0x0869b19c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CACtrlSoftwareDownload.h"
#include "CSwdlDataTarget.h"

extern const CHBTraceInfo traceReset __asm__("d_09ce434c");
extern const CHBTraceInfo traceClose __asm__("d_09ce431c");
extern const CHBTraceInfo traceFileSystem __asm__("d_09ce45d4");
extern const CHBTraceInfo traceRetryStopped __asm__("d_09ce3f5c");
extern const CHBTraceInfo traceReject __asm__("d_09ce3f68");
extern const CHBTraceInfo traceToggle __asm__("d_09ce437c");
extern const CHBTraceInfo traceIncrement __asm__("d_09ce3ce0");
extern const CHBTraceInfo traceStart __asm__("d_09ce3ed8");
extern const CHBTraceInfo traceSize __asm__("d_09ce4310");
extern const char sCASWDownloadCtrlDataContainerResetFileSystemCalls[] __asm__("s_095b7f74");
extern const char sFile[] __asm__("s_095b7760");
extern const char sSetFileSystem[] __asm__("s_095b7fac");
extern const char sPrefix[] __asm__("s_095b7af0");
extern const char sSetFileSystem2[] __asm__("s_095b7fc4");
extern const char sCheckForVirtualCDOrRepeatedUpdateStoppedRetryReadingMetainfoIn5Secs[] __asm__("s_095b8158");
extern const char sStopVirtualCDOrRepeatedUpdate[] __asm__("s_095b8134");
extern const char sText[] __asm__("s_095b7830");
extern const char sToggleFileSelectionApplication[] __asm__("s_095b85a0");
extern const char sToggleFileSelectionBootloader[] __asm__("s_095b85c8");
extern const char sDecimal[] __asm__("s_095b798c");
extern const char sTCPIP[] __asm__("s_095b83ac");
extern const char sSelectTCPIPAsServer[] __asm__("s_095b83b4");
extern const char sVirtualCDIsActiveAfterStartup[] __asm__("s_095b83d4");
extern const char sText2[] __asm__("s_095b7e8c");
extern const char sAutoStartSWDL[] __asm__("s_095b8400");
extern const char sAutoStartSWDLIsActiveAfterStartup[] __asm__("s_095b8410");
extern const char sFileSize[] __asm__("s_095b7d20");

int scanValue(const char *text, const char *format, int *value) __asm__("FUN_0804b4d8");
int endInflate(CSwdlInflateData *data) __asm__("FUN_08f4db28");

static inline void resetInflate(CSwdlInflateData &data)
{
    if (data.m_allocate)
        endInflate(&data);
    data.m_allocate = 0;
    data.m_free = 0;
    data.m_opaque = 0;
    data.m_availableOut = 0;
}

void CASWDownloadCtrlDataContainer::closeFile(unsigned id)
{
    CHBTrace trace(&traceReset);
    CSwdlLock lock(&containerMutex);
    trace.info(sCASWDownloadCtrlDataContainerResetFileSystemCalls);
    m_timers->stop();
    if (!m_fileSystem)
        hbAssertFailed(4747, sFile);
    m_fileSystem->reset(id);
    CSwdlOpenRequest *request = currentDevices()->openRequest(id);
    if (!request)
        hbAssertFailed(4753, sFile);
    if ((m_fileSystem && request) != 0 && request->m_handle != -1) {
        m_fileSystem->cancel(request->m_handle);
        m_fileSystem->close(request->m_handle);
        m_fileModes.removeHandle(currentDevices()->clientHandle(id));
        m_fileModes.remove(id);
    }
    currentDevices()->removeOpenRequest(id);
    currentDevices()->removeClientHandle(id);
    currentDevices()->clearInstance(id);
    currentDevices()->setOpenTime(id, 0);
    m_fileModes.setMode(0, id);
    CSwdlInflateData &data = currentDevices()->inflateData(id, 0);
    resetInflate(data);
    currentDevices()->setRepositioning(id, 0);
    if (currentDevices()->defaultMode(id) != 0)
        currentDevices()->setMode(id, 1);
}

int CASWDownloadCtrlDataContainer::continueOpen(unsigned id, int handle)
{
    CHBTrace trace(&traceClose);
    CSwdlLock lock(&containerMutex);
    int clientHandle = currentDevices()->clientHandle(id);
    currentDevices()->setMode(id, 1);
    CSwdlOpenRequest *request = currentDevices()->openRequest(id);
    if ((handle != 0 && handle == clientHandle) != 0 && m_fileSystem && request->m_handle != -1) {
        m_fileSystem->close(request->m_handle);
        m_fileModes.removeHandle(clientHandle);
        m_fileModes.remove(id);
        currentDevices()->removeOpenRequest(id);
        currentDevices()->removeClientHandle(id);
        currentDevices()->setOpenTime(id, 0);
        CSwdlInflateData &data = currentDevices()->inflateData(id, 0);
        resetInflate(data);
        return 1;
    }
    return 0;
}

int CASWDownloadCtrlDataContainer::openFileSystem()
{
    CHBTrace trace(&traceFileSystem);
    CSwdlLock lock(&containerMutex);
    trace.info(sSetFileSystem, sPrefix);
    if (m_fileSystem) {
        delete m_fileSystem;
        m_fileSystem = 0;
    }
    currentDevices()->resetModes();
    currentDevices()->setDefaultMode(0);
    if (m_fileSystemType == 1) {
        m_fileSystem = new CSwdlLocalFileSystem(&m_fileModes, m_128);
    } else {
        hbAssertFailed(3677, sFile);
        return 0;
    }
    if (!m_fileSystem)
        hbAssertFailed(3680, sFile);
    if (m_fileSystem)
        currentDevices()->setDefaultMode(1);
    trace.info(sSetFileSystem2, sPrefix);
    return m_fileSystem != 0;
}

int CASWDownloadCtrlDataContainer::retryStoppedUpdate(int isRetryAllowed)
{
    CHBTrace trace(&traceRetryStopped);
    CSwdlLock lock(&containerMutex);
    int error = currentDevices()->downloadError(deviceIds()->mmiId());
    if ((error == 19 || error == 20 || error == 13 || error == 12 || error == 14 || error == 39 || error == 23 || error == 24) != 0 &&
        (!m_mediumDirectory.isEmpty() || isRepeatedUpdate()) && isRetryAllowed == 1) {
        if (hasRestartFile() || isRepeatedUpdate()) {
            trace.info(sCheckForVirtualCDOrRepeatedUpdateStoppedRetryReadingMetainfoIn5Secs, sPrefix);
            m_timers->startMetaInfoRetry();
        } else {
            rejectMedium();
        }
        return 1;
    }
    return 0;
}

void CASWDownloadCtrlDataContainer::rejectMedium()
{
    CHBTrace trace(&traceReject);
    CSwdlLock lock(&containerMutex);
    trace.info(sStopVirtualCDOrRepeatedUpdate, sPrefix);
    if (hasRestartFile())
        currentDevices()->setDownloadError(deviceIds()->mmiId(), 27);
    else if (isRepeatedUpdate())
        currentDevices()->setDownloadError(deviceIds()->mmiId(), 28);
    m_mediumDirectory = CSwdlString(sText);
    m_isVirtualCdActive = 0;
    removeFile(virtualCdPath());
    removeFile(restartPath());
    removeFile(repeatCounterPath());
    removeFile(serverPath());
    notifyStarted(0);
}

int CASWDownloadCtrlDataContainer::toggleSelection(int mode)
{
    int isSelected = 0;
    int isApplicationSelected = 0;
    CHBTrace trace(&traceToggle);
    CSwdlLock lock(&containerMutex);
    CSwdlDevice &device = (*m_deviceTable)[(unsigned char)m_currentDevice];
    CSwdlModule &module = device.m_modules[(unsigned char)m_currentModule];
    if (mode == 1) {
        trace.info(sToggleFileSelectionApplication, sPrefix);
        int state = module.m_isApplicationCurrent;
        if (state == 0) {
            if (module.m_application == 0)
                selectApplication(2);
            else
                selectApplication(1);
            isSelected = 0;
        } else if (state == 1) {
            selectApplication(0);
            isSelected = 1;
        } else if (state == 2 && module.m_targetApplication != 0) {
            selectApplication(0);
            isSelected = 1;
        }
    } else {
        trace.info(sToggleFileSelectionBootloader, sPrefix);
        int state = module.m_isBootloaderCurrent;
        if (state == 0) {
            if (module.m_bootloader == 0)
                selectBootloader(2);
            else
                selectBootloader(1);
            isSelected = 0;
        } else if (state == 1) {
            selectBootloader(0);
            isApplicationSelected = 1;
            isSelected = 1;
        } else if (state == 2 && module.m_targetBootloader != 0) {
            selectBootloader(0);
            isSelected = 1;
        }
    }
    device.selectBootloader(module, isApplicationSelected);
    refreshSelection();
    return isSelected;
}

void CASWDownloadCtrlDataContainer::incrementRepeatCounter()
{
    CHBTrace trace(&traceIncrement);
    CSwdlLock lock(&containerMutex);
    CAGetFFSDataTarget file;
    if ((file.open(repeatCounterPath(), 1, 1) && file.read(m_repeatCount)) != 0) {
        file.close();
        int count = 0;
        scanValue(m_repeatCount.c_str(), sDecimal, &count);
        if (saveCounter(repeatCounterPath(), (unsigned char)(count + 1)))
            m_muInfo.m_repeatCounter = count + 1;
    }
}

void CASWDownloadCtrlDataContainer::startAfterRestart()
{
    CHBTrace trace(&traceStart);
    CSwdlLock lock(&containerMutex);
    CAGetFFSDataTarget file;
    CSwdlString server;
    if ((file.open(serverPath(), 1, 1) && file.read(server) && server == sTCPIP) != 0) {
        trace.info(sSelectTCPIPAsServer, sPrefix);
        file.close();
        m_fileSystemType = 2;
    }
    if ((file.open(virtualCdPath(), 1, 1) && file.read(m_mediumDirectory)) != 0) {
        trace.info(sVirtualCDIsActiveAfterStartup, sPrefix, m_mediumDirectory.c_str());
        file.close();
        m_mediumDirectory = CSwdlString(sText2) + m_mediumDirectory;
        m_isVirtualCdActive = 1;
        int index = 0;
        scanValue(m_mediumDirectory.substr(1).c_str(), sDecimal, &index);
        m_muInfo.m_subDirIndex = index;
    }
    CSwdlString mode;
    if (file.open(autoStartPath(), 1, 1)) {
        if (file.read(mode) && mode == sAutoStartSWDL) {
            trace.info(sAutoStartSWDLIsActiveAfterStartup, sPrefix);
            file.close();
            m_isVirtualCdActive = 1;
        }
        removeFile(autoStartPath());
    }
    incrementRepeatCounter();
    m_timers->startAfterRestart();
}

int CASWDownloadCtrlDataContainer::fileSize(unsigned id, int handle, int &size) const
{
    CHBTrace trace(&traceSize);
    CSwdlLock lock(&containerMutex);
    CSwdlOpenRequest *request = currentDevices()->openRequest(id);
    int clientHandle = currentDevices()->clientHandle(id);
    if ((handle != 0 && handle == clientHandle) != 0 && m_fileSystem && request->m_handle != -1) {
        if (isTransparentDecompression()) {
            CSwdlString section = currentDevices()->section(id);
            CSwdlString value = metaInfo()->value(section, CSwdlString(sFileSize));
            if (value.length() != 0) {
                scanValue(value.c_str(), sDecimal, &size);
                return 1;
            }
        } else {
            size = currentDevices()->fileSize(id);
            return 1;
        }
    }
    return 0;
}
