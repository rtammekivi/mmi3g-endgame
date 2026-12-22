/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 _Znaj=0x0807e760 */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceCheckChecksum __asm__("d_09ce4730");
extern const CHBTraceInfo traceCheckMetaInfo __asm__("d_09ce4658");
extern const CHBTraceInfo traceReadBlock __asm__("d_09ce42f8");
extern const CHBTraceInfo traceReadStream __asm__("d_09ce3e3c");
extern const CHBTraceInfo traceReadMetaInfo __asm__("d_09ce4700");
extern const char sCASWDownloadCtrlDataContainerCpp[] __asm__("s_095b7760");
extern const char sSkipCRC[] __asm__("s_095b812c");
extern const char sEmpty[] __asm__("s_095b7830");
extern const char sZlibVersion[] __asm__("s_095b7e58");

int formatText(char *text, const char *format, ...) __asm__("FUN_0804bf58");
int scanValue(const char *text, const char *format, unsigned *value) __asm__("FUN_0804b4d8");
void *copyMemory(void *to, const void *from, unsigned size) __asm__("FUN_08049910");
int *errorNumber() __asm__("FUN_0804acc0");
int startInflate(CSwdlInflateData *data, const char *version, int size) __asm__("FUN_08f4c908");
int inflate(CSwdlInflateData *data, int flush) __asm__("FUN_08f4c9e8");

void CASWDownloadCtrlDataContainer::readFile(int size, int handle)
{
    CSwdlLock lock(&containerMutex);
    if (m_isReadStopped)
        return;
    unsigned id = m_fileModes.idOf(handle);
    if (currentDevices()->defaultMode(id) != 2)
        return;
    currentDevices()->setFileSize(id, size);
    char *cache = currentDevices()->cache(id);
    if (!cache) {
        cache = new char[0x80000];
        currentDevices()->setCache(id, cache);
        if (!cache) {
            hbAssertFailed(1619, sCASWDownloadCtrlDataContainerCpp);
            int state = currentDevices()->fileState(id);
            if (state == 1) {
                currentDevices()->setDownloadError(deviceIds()->mmiId(), 8);
                notifyStarted(0);
                return;
            }
            if (state == 2) {
                notifyFile(2, handle);
                return;
            }
        }
    }
    int count = currentDevices()->fileSize(id) > 0x80000 ? 0x80000 : currentDevices()->fileSize(id);
    currentDevices()->setReadSize(id, count);
    currentDevices()->setCachePosition(id, 0);
    CSwdlOpenRequest *request = currentDevices()->openRequest(id);
    if (!request)
        hbAssertFailed(1650, sCASWDownloadCtrlDataContainerCpp);
    int readHandle = m_fileSystem->read(cache, 1, count, request->m_handle, id);
    m_fileModes.setClientHandle(readHandle, m_fileModes.clientHandleOf(handle));
    m_fileModes.setMode(readHandle, m_fileModes.idOf(handle));
    currentDevices()->setMode(id, 4);
}

void CASWDownloadCtrlDataContainer::checkChecksum(int readHandle)
{
    CHBTrace trace(&traceCheckChecksum);
    CSwdlLock lock(&containerMutex);
    int handle = m_fileModes.clientHandleOf(readHandle);
    unsigned id = m_fileModes.idOf(readHandle);
    char *cache = currentDevices()->cache(id);
    if (!cache)
        hbAssertFailed(2066, sCASWDownloadCtrlDataContainerCpp);
    int isValid = 1;
    int isSkipped = metaInfo()->isSet(CSwdlString(sSkipCRC));
    if (!isSkipped) {
        if (currentDevices()->checksumPosition(id) == 0)
            isValid = startChecksum(handle);
        else
            isValid = continueChecksum(handle);
    }
    unsigned position = currentDevices()->cachePosition(id);
    int size = currentDevices()->readSize(id);
    if (!isValid || (isSkipped || currentDevices()->checksumPosition(id) >= size)) {
        int state = currentDevices()->fileState(id);
        if (state == 3) {
            if (!isValid) {
                mmiControl()->notify(14, id, CSwdlString(sEmpty), 0);
            } else {
                if (isTransparentDecompression()) {
                    CSwdlInflateData &data = currentDevices()->inflateData(id, 1);
                    data.m_availableIn = currentDevices()->cachedSize(id);
                    data.m_nextIn = (unsigned char *)cache;
                    currentDevices()->setRepositioning(id, 1);
                } else {
                    int offset = currentDevices()->readPosition(id) - position;
                    char *buffer = currentDevices()->clientBuffer(id);
                    if (buffer) {
                        int count = currentDevices()->clientSize(id);
                        copyMemory(buffer, cache + offset, count);
                    }
                    notifyFile(3, handle);
                }
                mmiControl()->notify(27, 0xffff, CSwdlString(sEmpty), 0);
            }
        } else if (state == 2) {
            if (!isValid) {
                mmiControl()->notify(14, id, CSwdlString(sEmpty), 0);
                continueOpen(id, currentDevices()->clientHandle(id));
            } else {
                if (isTransparentDecompression()) {
                    CSwdlInflateData &data = currentDevices()->inflateData(id, 1);
                    data.m_allocate = 0;
                    data.m_free = 0;
                    data.m_opaque = 0;
                    data.m_availableOut = 0;
                    data.m_availableIn = currentDevices()->cachedSize(id);
                    data.m_nextIn = (unsigned char *)cache;
                    if (startInflate(&data, sZlibVersion, sizeof(data)) != 0) {
                        currentDevices()->setDownloadError(id, 35);
                        mmiControl()->notify(14, id, CSwdlString(sEmpty), 0);
                        currentDevices()->setFileState(id, 0);
                        return;
                    }
                }
                notifyFile(1, handle);
                mmiControl()->notify(27, 0xffff, CSwdlString(sEmpty), 0);
            }
        }
        currentDevices()->setFileState(id, 0);
    }
}

