/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls -fno-defer-pop */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceReadBlock __asm__("d_09ce42f8");
extern const CHBTraceInfo traceReadStream __asm__("d_09ce3e3c");
extern const CHBTraceInfo traceReadMetaInfo __asm__("d_09ce4700");
extern const char sErrorFileHandle[] __asm__("s_095b7cd8");
extern const char sPrefix[] __asm__("s_095b7af0");
extern const char sErrorFilePos[] __asm__("s_095b7cfc");
extern const char sFileSize[] __asm__("s_095b7d20");
extern const char sText[] __asm__("s_095b7890");
extern const char sErrorFilePosDecompressed[] __asm__("s_095b7d2c");
extern const char sErrorFilePosFileSizeNotFoundInMetainfo[] __asm__("s_095b7d54");
extern const char sErrorMFileSystemPtr[] __asm__("s_095b7d8c");
extern const char sErrorFileIs1[] __asm__("s_095b7dac");
extern const char sErrorBuffer[] __asm__("s_095b7dc8");
extern const char sErrorBufferForDevice0x[] __asm__("s_095b7de0");
extern const char sErrorFsStateDeviceId0x[] __asm__("s_095b7e08");
extern const char sWeHaveToRepositionU[] __asm__("s_095b7e34");
extern const char s123[] __asm__("s_095b7e58");
extern const char sEmpty[] __asm__("s_095b7830");
extern const char sSeekFailed[] __asm__("s_095b7c00");
extern const char sWeDonTHaveToRepositionU[] __asm__("s_095b7e60");

int scanValue(const char *text, const char *format, unsigned *value) __asm__("FUN_0804b4d8");
void *copyMemory(void *to, const void *from, unsigned size) __asm__("FUN_08049910");
int *errorNumber() __asm__("FUN_0804acc0");
int startInflate(CSwdlInflateData *data, const char *version, int size) __asm__("FUN_08f4c908");
int inflate(CSwdlInflateData *data, int flush) __asm__("FUN_08f4c9e8");

int CASWDownloadCtrlDataContainer::readBlock(unsigned id, int handle, char *buffer, int, unsigned position, unsigned size)
{
    CHBTrace trace(&traceReadBlock);
    CSwdlLock lock(&containerMutex);
    int openHandle = currentDevices()->clientHandle(id);
    if (handle != openHandle) {
        trace.info(sErrorFileHandle, sPrefix, handle, openHandle);
        return 0;
    }
    unsigned fileSize = currentDevices()->fileSize(id);
    if (!isTransparentDecompression()) {
        if (position >= fileSize) {
            trace.info(sErrorFilePos, sPrefix, position, fileSize);
            return 0;
        }
    } else {
        CSwdlString section = currentDevices()->section(id);
        CSwdlString value = metaInfo()->value(section, CSwdlString(sFileSize));
        if (value.length() != 0) {
            unsigned uncompressedSize = 0;
            scanValue(value.c_str(), sText, &uncompressedSize);
            if (position >= uncompressedSize) {
                trace.info(sErrorFilePosDecompressed, sPrefix);
                return 0;
            }
        } else {
            trace.info(sErrorFilePosFileSizeNotFoundInMetainfo, sPrefix);
            return 0;
        }
    }
    if (!m_fileSystem) {
        trace.info(sErrorMFileSystemPtr, sPrefix);
        return 0;
    }
    CSwdlOpenRequest *request = currentDevices()->openRequest(id);
    if (request->m_handle == -1) {
        trace.info(sErrorFileIs1, sPrefix);
        return 0;
    }
    if (!buffer) {
        trace.info(sErrorBuffer, sPrefix);
        return 0;
    }
    char *cache = currentDevices()->cache(id);
    if (!cache) {
        trace.info(sErrorBufferForDevice0x, sPrefix, id);
        return 0;
    }
    int state = currentDevices()->defaultMode(id);
    if (state != 3 && state != 4) {
        trace.info(sErrorFsStateDeviceId0x, sPrefix, state, id);
        return 0;
    }
    currentDevices()->setReadPosition(id, position);
    if (isTransparentDecompression()) {
        CSwdlInflateData &data = currentDevices()->inflateData(id, 1);
        data.m_availableOut = size;
        data.m_nextOut = (unsigned char *)buffer;
        currentDevices()->setClientSize(id, 0);
        currentDevices()->setRequestedSize(id, size);
        if (data.m_totalOut > position) {
            trace.info(sWeHaveToRepositionU, sPrefix, data.m_totalOut, position);
            data.m_allocate = 0;
            data.m_free = 0;
            data.m_opaque = 0;
            data.m_availableOut = 0;
            if (startInflate(&data, s123, sizeof(data)) != 0) {
                currentDevices()->setDownloadError(id, 35);
                mmiControl()->notify(14, id, CSwdlString(sEmpty), 0);
                currentDevices()->setFileState(id, 0);
                return 0;
            }
            currentDevices()->setCachePosition(id, 0);
            unsigned count = fileSize;
            if (count > 0x80000)
                count = 0x80000;
            currentDevices()->setReadSize(id, count);
            int clientSize = size;
            if (clientSize > (int)count)
                clientSize = count;
            currentDevices()->setClientSize(id, clientSize);
            if (!m_fileSystem->seek(request->m_handle, 0, 0)) {
                trace.info(sSeekFailed, sPrefix, request->m_handle, 0, 0, *errorNumber());
                currentDevices()->setDownloadError(id, 36);
                mmiControl()->notify(14, id, CSwdlString(sEmpty), 0);
                currentDevices()->setFileState(id, 0);
                return 0;
            }
            int readHandle = m_fileSystem->read(cache, 1, count, request->m_handle, id);
            m_fileModes.setClientHandle(readHandle, handle);
            m_fileModes.setMode(readHandle, id);
            currentDevices()->setMode(id, 4);
            currentDevices()->setFileState(id, 3);
            return 1;
        }
        trace.info(sWeDonTHaveToRepositionU, sPrefix, data.m_totalOut, position);
        readFromStream(id, handle);
    } else {
        unsigned start = position & 0xfff80000;
        unsigned maximum = 0x80000;
        if (currentDevices()->cachePosition(id) == start) {
            int offset = position - start;
            int remaining = maximum - offset;
            int count = size;
            if (count > remaining)
                count = remaining;
            currentDevices()->setClientSize(id, count);
            copyMemory(buffer, cache + offset, count);
            notifyFile(3, handle);
        } else {
            currentDevices()->setCachePosition(id, start);
            currentDevices()->setClientBuffer(id, buffer);
            unsigned count = fileSize - start;
            if (count > maximum)
                count = 0x80000;
            currentDevices()->setReadSize(id, count);
            int clientSize = size;
            if (clientSize > (int)count)
                clientSize = count;
            currentDevices()->setClientSize(id, clientSize);
            if (!m_fileSystem->seek(request->m_handle, start, 0)) {
                trace.info(sSeekFailed, sPrefix, request->m_handle, start, 0, *errorNumber());
                currentDevices()->setDownloadError(id, 36);
                mmiControl()->notify(14, id, CSwdlString(sEmpty), 0);
                currentDevices()->setFileState(id, 0);
                return 1;
            }
            int readHandle = m_fileSystem->read(cache, 1, count, request->m_handle, id);
            m_fileModes.setClientHandle(readHandle, handle);
            m_fileModes.setMode(readHandle, id);
            currentDevices()->setMode(id, 4);
            currentDevices()->setFileState(id, 3);
        }
    }
    return 1;
}

