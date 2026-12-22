/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceReadBlock __asm__("d_09ce42f8");
extern const CHBTraceInfo traceReadStream __asm__("d_09ce3e3c");
extern const CHBTraceInfo traceReadMetaInfo __asm__("d_09ce4700");
extern const char sReadDataFromStreamRepositionInStreamU[] __asm__("s_095b7ab4");
extern const char sPrefix[] __asm__("s_095b7af0");
extern const char sReadDataFromStreamRepositionInStreamStoppedUT[] __asm__("s_095b7b04");
extern const char sReadDataFromStreamFillClientBlockU[] __asm__("s_095b7b50");
extern const char sReadDataFromStreamZlibError[] __asm__("s_095b7c64");
extern const char sReadDataFromStreamCheckReadingFromFile[] __asm__("s_095b7b8c");
extern const char sReadDataFromStreamReadNextBlockOffset[] __asm__("s_095b7bc8");
extern const char sSeekFailed[] __asm__("s_095b7c00");
extern const char sEmpty[] __asm__("s_095b7830");
extern const char sCASWDownloadCtrlDataContainerCpp[] __asm__("s_095b7760");
extern const char sReadDataFromStreamSetFlagForContinueRepositioningFrom[] __asm__("s_095b7c1c");
extern const char sReadDataFromStreamSendGetBlockFinishedEventEND[] __asm__("s_095b7c8c");

int scanValue(const char *text, const char *format, unsigned *value) __asm__("FUN_0804b4d8");
void *copyMemory(void *to, const void *from, unsigned size) __asm__("FUN_08049910");
int *errorNumber() __asm__("FUN_0804acc0");
int startInflate(CSwdlInflateData *data, const char *version, int size) __asm__("FUN_08f4c908");
int inflate(CSwdlInflateData *data, int flush) __asm__("FUN_08f4c9e8");

void CASWDownloadCtrlDataContainer::readFromStream(unsigned id, int handle)
{
    CHBTrace trace(&traceReadStream);
    CSwdlLock lock(&containerMutex);
    int result = 0;
    unsigned size = currentDevices()->requestedSize(id);
    int block = currentDevices()->blockIndex(id);
    unsigned position = currentDevices()->readPosition(id);
    CSwdlInflateData &data = currentDevices()->inflateData(id, 1);
    if (data.m_totalOut < position) {
        trace.info(sReadDataFromStreamRepositionInStreamU, sPrefix, data.m_totalOut, position, data.m_availableIn);
        unsigned char *buffer = data.m_nextOut;
        long long start = mmiControl()->time();
        long long elapsed = 0;
        int cached = currentDevices()->cachedSize(id);
        while (data.m_totalOut < position && data.m_totalIn < (unsigned)(block * 0x80000 + cached) && (data.m_availableIn != 0 && elapsed < 70) != 0) {
            unsigned count = size;
            if (count > position - data.m_totalOut)
                count = position - data.m_totalOut;
            data.m_availableOut = count;
            data.m_nextOut = buffer;
            result = inflate(&data, 0);
            if (result == 1)
                break;
            if (result != 0) {
                notifyFile(4, handle);
                return;
            }
            elapsed = mmiControl()->time() - start;
        }
        trace.info(sReadDataFromStreamRepositionInStreamStoppedUT, sPrefix, data.m_totalOut, position, data.m_availableIn, elapsed);
        data.m_nextOut = buffer;
        data.m_availableOut = size;
    }
    if (data.m_totalOut >= position) {
        trace.info(sReadDataFromStreamFillClientBlockU, sPrefix, data.m_totalOut, position, data.m_availableIn, size);
        int cached = currentDevices()->cachedSize(id);
        while (data.m_totalOut - position < size && data.m_totalIn < (unsigned)(block * 0x80000 + cached) &&
               data.m_availableIn != 0) {
            result = inflate(&data, 0);
            if (data.m_totalOut >= position) {
                int count = data.m_totalOut - position;
                currentDevices()->setClientSize(id, count);
            }
            if (result == 1)
                break;
            if (result != 0) {
                trace.info(sReadDataFromStreamZlibError, sPrefix, result);
                notifyFile(4, handle);
                return;
            }
        }
    }
    int count = currentDevices()->clientSize(id);
    if ((count < (int)size && result != 1) != 0) {
        trace.info(sReadDataFromStreamCheckReadingFromFile, sPrefix, count, size, data.m_availableIn);
        if (data.m_availableIn == 0) {
            unsigned start = data.m_totalIn & 0xfff80000;
            unsigned length = currentDevices()->fileSize(id) - start;
            if (length > 0x80000)
                length = 0x80000;
            currentDevices()->setReadSize(id, length);
            CSwdlOpenRequest *request = currentDevices()->openRequest(id);
            trace.info(sReadDataFromStreamReadNextBlockOffset, sPrefix, start, length);
            if (!m_fileSystem->seek(request->m_handle, start, 0)) {
                trace.info(sSeekFailed, sPrefix, request->m_handle, start, 0, *errorNumber());
                currentDevices()->setDownloadError(id, 36);
                mmiControl()->notify(14, id, CSwdlString(sEmpty), 0);
                currentDevices()->setFileState(id, 0);
                currentDevices()->setRepositioning(id, 0);
                return;
            }
            char *cache = currentDevices()->cache(id);
            if (!cache)
                hbAssertFailed(5532, sCASWDownloadCtrlDataContainerCpp);
            int readHandle = m_fileSystem->read(cache, 1, length, request->m_handle, id);
            m_fileModes.setClientHandle(readHandle, handle);
            m_fileModes.setMode(readHandle, id);
            currentDevices()->setMode(id, 4);
            currentDevices()->setFileState(id, 3);
            currentDevices()->setRepositioning(id, 0);
        } else {
            trace.info(sReadDataFromStreamSetFlagForContinueRepositioningFrom, sPrefix);
            currentDevices()->setRepositioning(id, 1);
        }
    } else {
        trace.info(sReadDataFromStreamSendGetBlockFinishedEventEND, sPrefix, count, size, result);
        notifyFile(3, handle);
        currentDevices()->setRepositioning(id, 0);
    }
}

