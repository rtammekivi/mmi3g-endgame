/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceReadBlock __asm__("d_09ce42f8");
extern const CHBTraceInfo traceReadStream __asm__("d_09ce3e3c");
extern const CHBTraceInfo traceReadMetaInfo __asm__("d_09ce4700");
extern const char sStartProcessMetaInfo[] __asm__("s_095b8040");
extern const char sPrefix[] __asm__("s_095b7af0");
extern const char sMFileSystemPtrIs0[] __asm__("s_095b805c");
extern const char sNoCDInsertedFSStateIsNot[] __asm__("s_095b8078");
extern const char sMetaInfoName[] __asm__("s_095b80ac");
extern const char sRb[] __asm__("s_095b7ea0");
extern const char sText[] __asm__("s_095b7e8c");

int scanValue(const char *text, const char *format, unsigned *value) __asm__("FUN_0804b4d8");
void *copyMemory(void *to, const void *from, unsigned size) __asm__("FUN_08049910");
int *errorNumber() __asm__("FUN_0804acc0");
int startInflate(CSwdlInflateData *data, const char *version, int size) __asm__("FUN_08f4c908");
int inflate(CSwdlInflateData *data, int flush) __asm__("FUN_08f4c9e8");

int CASWDownloadCtrlDataContainer::readMetaInfo()
{
    CHBTrace trace(&traceReadMetaInfo);
    CSwdlLock lock(&containerMutex);
    trace.info(sStartProcessMetaInfo, sPrefix);
    m_isReadStopped = 0;
    currentDevices()->setDownloadError(deviceIds()->mmiId(), 0);
    metaInfo()->clear();
    if (!m_fileSystem) {
        trace.info(sMFileSystemPtrIs0, sPrefix);
        return 0;
    }
    int state = currentDevices()->defaultMode(deviceIds()->mmiId());
    if (state != 1) {
        trace.info(sNoCDInsertedFSStateIsNot, sPrefix, state);
        return 0;
    }
    CSwdlOpenRequest *request = currentDevices()->openRequest(deviceIds()->mmiId());
    int handle = m_fileSystem->open(&request->m_handle, (m_mediumDirectory + CSwdlString(sMetaInfoName)).c_str(), sRb,
                                    deviceIds()->mmiId());
    m_metaInfoPath = m_fileSystem->root() + CSwdlString(sText) + m_mediumDirectory + CSwdlString(sMetaInfoName);
    m_fileModes.setClientHandle(handle, handle);
    m_fileModes.setMode(handle, deviceIds()->mmiId());
    currentDevices()->setClientHandle(deviceIds()->mmiId(), handle);
    currentDevices()->setMode(deviceIds()->mmiId(), 2);
    currentDevices()->setFileState(deviceIds()->mmiId(), 1);
    return 1;
}
