/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcmp=0x0804b44c _ZdaPv=0x0807e79c _ZTV10CHBIpcBase=0x0994cb60 _ZN10CHBIpcBaseD0Ev=0x08fa54b8 _ZN10CHBIpcBaseD1Ev=0x08fa5538 _ZN17CHBIpcEventClientD2Ev=0x08fa5498 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBIpcMessageC1ERKS_=0x08fa6788 _ZN13CHBIpcMessageD1Ev=0x08fa67a0 */
#include "CHBIpcBase.h"
#include "CHBSWDLDebugLog.h"
#include "CHBTrace.h"

int ipcWrite(int handle, const void *message, unsigned char size) __asm__("FUN_093bd30c");
unsigned short startIpcWorker(int *handle, int *available, const CHBString &channel, const unsigned char &headerLength,
    const char *name) __asm__("FUN_08fa5714");

extern "C" int memcmp(const void *a, const void *b, unsigned size);

extern const CHBTraceInfo traceParser __asm__("d_09d77fb0");
extern const CHBTraceInfo traceWriteData __asm__("d_09d77fa4");
extern const CHBTraceInfo traceSendKWPString __asm__("d_09d77fbc");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d77fd4");
extern const char fileName[] __asm__("s_0994cb9c");
extern const char msgWriteFailed[] __asm__("s_0994cbe4");
extern const char msgWriteNotPossible[] __asm__("s_0994cc14");
extern const char msgChannelClosed[] __asm__("s_0994cc58");

enum { NoContext = 0x7fff, NoHandle = -1, ErrorNotAvailable = 0x2200 };

CHBIpcBase::~CHBIpcBase()
{
    stopWorker();
    delete[] m_buffer;
    unregister();
}

void CHBIpcBase::processEvent(CGSwdlIpcWorkerNotificationEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    CHBIpcMessage message = event->message();
    handleMessage(message);
}

void CHBIpcBase::writeData()
{
    CHBTrace trace(&traceWriteData);
    if (ipcHandle != NoHandle && ipcAvailable == 1) {
        int written = ipcWrite(ipcHandle, &m_message, m_message.m_length);
        if (m_message.m_length != written) {
            hbAssertFailed(224, fileName);
            trace.info(msgWriteFailed, written);
            swdlDebugLog(msgWriteFailed, written);
        }
    } else {
        trace.info(msgWriteNotPossible, ipcHandle, ipcAvailable);
        swdlDebugLog(msgWriteNotPossible, ipcHandle, ipcAvailable);
        handleError(ErrorNotAvailable);
    }
}

void CHBIpcBase::sendKWPString(int command)
{
    CHBTrace trace(&traceSendKWPString);
    if (ipcHandle != NoHandle) {
        const char *data = ipcCommands[command].m_data;
        m_message.m_length = *data + 1;
        m_message.set(data + 1, *data, 1);
        writeData();
    } else {
        trace.info(msgChannelClosed);
        swdlDebugLog(msgChannelClosed);
    }
}

void CHBIpcBase::openChannel()
{
    if (ipcContextId == NoContext) {
        ipcContextId = startIpcWorker(&ipcHandle, &ipcAvailable, m_channel, headerLength(), contextName().c_str());
        if (ipcContextId == NoContext)
            hbAssertFailed(322, fileName);
    }
}

unsigned char CHBIpcBase::diagParser(const CHBIpcCommand *commands, const void *message, unsigned char *code)
{
    unsigned char result = 0;
    CHBTrace trace(&traceParser);
    *code = 0;
    if (!commands)
        return 0;
    while (commands->m_data) {
        const unsigned char *data = (const unsigned char *)commands->m_data;
        if (memcmp(data + 1, message, *data) == 0) {
            result = commands->m_result;
            *code = commands->m_code;
            break;
        }
        commands++;
    }
    return result;
}
