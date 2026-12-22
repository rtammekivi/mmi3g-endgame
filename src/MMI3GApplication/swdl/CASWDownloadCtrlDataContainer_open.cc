/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceOpen __asm__("d_09ce4340");
extern const CHBTraceInfo traceOpenSystem __asm__("d_09ce4334");
extern const CHBTraceInfo traceStartChecksum __asm__("d_09ce3f44");
extern const CHBTraceInfo traceFileError __asm__("d_09ce4754");
extern const char sText[] __asm__("s_095b7e8c");
extern const char sBackslash[] __asm__("s_095b7e90");
extern const char sOpen[] __asm__("s_095b79f8");
extern const char sOptions[] __asm__("s_095b7e94");
extern const char sRb[] __asm__("s_095b7ea0");
extern const char sOpenFileCanTPROCESSOPENFILE[] __asm__("s_095b7ea4");
extern const char sOpenFileI32FileHandle[] __asm__("s_095b7ecc");
extern const char sOpenFileError[] __asm__("s_095b7eec");
extern const char sPrefix[] __asm__("s_095b7af0");
extern const char sOpenFileI32FileHandle2[] __asm__("s_095b7f00");
extern const char sOpenFileMFileSystemPtr[] __asm__("s_095b7f1c");
extern const char sOpenFileFile[] __asm__("s_095b7f3c");
extern const char sOpenFileFileNameIsEmpty[] __asm__("s_095b7f54");
extern const char sEmpty[] __asm__("s_095b7830");
extern const char sDeviceEntry0[] __asm__("s_095b8454");
extern const char sDonTKnowThisModule[] __asm__("s_095b8470");
extern const char sText2[] __asm__("s_095b8498");
extern const char sOpenSystemFileTryOpeningBootloaderFile[] __asm__("s_095b849c");
extern const char sOpenSystemFile[] __asm__("s_095b84cc");
extern const char sClose[] __asm__("s_095b79fc");
extern const char sOpenSystemFileTryOpeningApplicationFile[] __asm__("s_095b84e4");
extern const char sCannotOpenSystemFile[] __asm__("s_095b8518");
extern const char sProcessFileErrorMMoreCDsIsTrueSearchCD[] __asm__("s_095b81ac");
extern const char sProcessFileError[] __asm__("s_095b81e4");
extern const char sErrorFor0x[] __asm__("s_095b81fc");

static inline bool isValid(int i)
{
    return i >= 0;
}

int formatText(char *text, const char *format, ...) __asm__("FUN_0804bf58");
const char *languageDirectory(int language) __asm__("FUN_086df084");

int CASWDownloadCtrlDataContainer::openFile(unsigned id, const CSwdlString &path, int isRetry)
{
    CHBTrace trace(&traceOpen);
    CSwdlLock lock(&containerMutex);
    if (currentDevices()->defaultMode(id) != 1)
        return 0;
    int handle = currentDevices()->clientHandle(id);
    CSwdlOpenRequest *request = currentDevices()->openRequest(id);
    if (handle == 0 && m_fileSystem && request->m_handle == -1 && !path.isEmpty()) {
        currentDevices()->setFileName(id, path);
        currentDevices()->setOpenTime(id, 0);
        if (isRetry) {
            CSwdlString name(path);
            if ((path.startsWith(CSwdlString(sText)) || path.startsWith(CSwdlString(sBackslash))) != 0)
                name = path.substr(1);
            name = name.replaced('/', '\\');
            currentDevices()->setSection(id, CSwdlString(sOpen) + name + CSwdlString(sOptions));
        }
        handle = m_fileSystem->open(&request->m_handle, (m_mediumDirectory + path).c_str(), sRb, id);
        if (handle == 0) {
            trace.info(sOpenFileCanTPROCESSOPENFILE, sPrefix);
            return 0;
        }
        trace.info(sOpenFileI32FileHandle, sPrefix, handle);
        currentDevices()->setMode(id, 2);
        m_fileModes.setClientHandle(handle, handle);
        m_fileModes.setMode(handle, id);
        currentDevices()->setClientHandle(id, handle);
        currentDevices()->setFileState(id, 2);
        return handle;
    }
    trace.info(sOpenFileError, sPrefix);
    if (handle != 0)
        trace.info(sOpenFileI32FileHandle2, sPrefix);
    if (!m_fileSystem)
        trace.info(sOpenFileMFileSystemPtr, sPrefix);
    if (request->m_handle != -1)
        trace.info(sOpenFileFile, sPrefix, request->m_handle);
    if (path.isEmpty())
        trace.info(sOpenFileFileNameIsEmpty, sPrefix);
    return 0;
}

int CASWDownloadCtrlDataContainer::openSystemFile(unsigned id, const CSwdlString &name, const CSwdlString &moduleName, int hardware, int isBootloader)
{
    CHBTrace trace(&traceOpenSystem);
    CSwdlLock lock(&containerMutex);
    int handle = 0;
    CSwdlDevice *device = m_deviceTable->findByBusId(id, CSwdlString(sEmpty));
    if (!device) {
        trace.info(sDeviceEntry0, sPrefix);
        return 0;
    }
    int i = moduleIndex(*device, moduleName);
    if (i < 0) {
        trace.info(sDonTKnowThisModule, sPrefix, moduleName.c_str());
        return 0;
    }
    if ((isValid(i) & 1) && i < device->m_type) {
        const CSwdlModule &module = device->modules()[i];
        CSwdlString section = CSwdlString(sOpen) + name + CSwdlString(sBackslash) + moduleName + CSwdlString(sBackslash);
        char index[12];
        formatText(index, sText2, hardware);
        section.append(index + CSwdlString(languageDirectory(device->targetLanguage())) + CSwdlString(sBackslash));
        if (isBootloader == 1) {
            trace.info(sOpenSystemFileTryOpeningBootloaderFile, sPrefix);
            trace.info(sOpenSystemFile, sPrefix, module.bootloaderPath().c_str());
            handle = openFile(id, module.bootloaderPath(), 0);
            section.append(metaInfo()->findBootloaderVariant(name, module, device->targetLanguage()) + CSwdlString(sClose));
        } else if (isBootloader == 0) {
            trace.info(sOpenSystemFileTryOpeningApplicationFile, sPrefix);
            trace.info(sOpenSystemFile, sPrefix, module.applicationPath().c_str());
            handle = openFile(id, module.applicationPath(), 0);
            section.append(metaInfo()->findApplicationVariant(name, module, device->targetLanguage()) + CSwdlString(sClose));
        }
        currentDevices()->setSection(id, section);
    } else {
        trace.info(sCannotOpenSystemFile, sPrefix);
    }
    currentDevices()->setOpenTime(id, 0);
    return handle;
}

void CASWDownloadCtrlDataContainer::processFileError(int error, int handle, int code, const CSwdlString &text)
{
    CHBTrace trace(&traceFileError);
    CSwdlLock lock(&containerMutex);
    unsigned id = m_fileModes.idOf(handle);
    int state = currentDevices()->fileState(id);
    if (state == 1 && m_hasMoreMedia) {
        trace.info(sProcessFileErrorMMoreCDsIsTrueSearchCD, sPrefix);
        m_fileModes.setMode(0, id);
        closeFile(deviceIds()->mmiId());
        readMetaInfo();
        return;
    }
    int reason = 0;
    currentDevices()->setErrorCode(id, code);
    int isClosed = 1;
    currentDevices()->setErrorText(id, text);
    if (error == 3)
        reason = 20;
    else if (error == 13)
        reason = 15;
    else if (error == 2)
        reason = 19;
    else if (error == 0)
        reason = 22;
    else if (error == 14)
        reason = 18;
    else if (error == 6)
        reason = 25;
    else if (error == 7)
        reason = 26;
    else if (error == 9)
        reason = 13;
    else if (error == 8)
        reason = 12;
    else if ((error == 15 || error == 1) != 0)
        reason = 17;
    else if (error == 11)
        reason = 39;
    else if (error == 5)
        reason = 24;
    else if (error == 4)
        reason = 23;
    else if (error == 12)
        reason = 16;
    else if (error == 16)
        reason = 21;
    else if (error == 10)
        reason = 14;
    else if (error == 17) {
        reason = 37;
        isClosed = 0;
    } else if (error == 18) {
        reason = 38;
        isClosed = 0;
    }
    currentDevices()->setDownloadError(id, reason);
    trace.info(sProcessFileError, sPrefix);
    trace.info(sErrorFor0x, id, reason, state);
    if (isClosed)
        m_fileModes.setMode(0, id);
    if (retryStoppedUpdate(state))
        return;
    if (state == 1) {
        closeFile(deviceIds()->mmiId());
        notifyStarted(0);
        return;
    }
    if (state == 2) {
        mmiControl()->notify(14, id, CSwdlString(sEmpty), 0);
        return;
    }
    if (state == 3) {
        mmiControl()->notify(14, id, CSwdlString(sEmpty), 0);
        return;
    }
}
