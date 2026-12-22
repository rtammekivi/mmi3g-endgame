/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV8CHBJobDU=0x09948b4c _ZN10CHBIpcBaseC2ERK9CHBString=0x08fa564c _ZN10CHBIpcBaseD2Ev=0x08fa55b0 _ZN14CHBSWDLJobBaseC2EP17CHBSWDLDataObject=0x08f9e148 _ZN14CHBSWDLJobBaseD2Ev=0x08f9e1b8 _ZN14CTimerListenerC2Ev=0x0808581c _ZN14CTimerListenerD2Ev=0x080857fc _ZN8CHBTimerC1EP14CTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN8CHBMutexC1Eii=0x080847d8 _ZN8CHBMutexD1Ev=0x080847ec _ZN12CHBMutexLockC1EP8CHBMutex=0x086eb0e4 _ZN12CHBMutexLockD1Ev=0x086eb108 _ZN8CHBJobDUC1EP17CHBSWDLDataObjectt=0x08f9fc58 _ZN8CHBJobDUD0Ev=0x08f9fb40 _ZN8CHBJobDUD1Ev=0x08f9fbe0 _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBJobDU.h"
#include "CHBSWDLDebugLog.h"
#include "CHBTrace.h"

void *hbMemset(void *destination, int value, unsigned size) __asm__("FUN_0804b7cc");
extern "C" void *memcpy(void *destination, const void *source, unsigned size);

extern const CHBTraceInfo tracePauseJob __asm__("d_09d778b4");
extern const CHBTraceInfo traceContinueJob __asm__("d_09d778c0");
extern const CHBTraceInfo traceExecute __asm__("d_09d778cc");
extern const CHBTraceInfo traceSendTransferExit __asm__("d_09d77998");
extern const CHBTraceInfo traceSendTransferData __asm__("d_09d779a4");
extern const CHBTraceInfo traceSendRequestDownload __asm__("d_09d779bc");
extern const CHBTraceInfo traceInit __asm__("d_09d77a40");
extern const char msgInit[] __asm__("s_09948bb4");
extern const char msgWorkerFailed[] __asm__("s_09948bf4");
extern const char msgPause[] __asm__("s_09948c70");
extern const char msgSendRequestLine[] __asm__("s_09948c7c");
extern const char msgSendRequest[] __asm__("s_09948cb4");
extern const char msgErase[] __asm__("s_09948cf0");
extern const char fileName[] __asm__("s_09948d24");
extern const char msgSendDataLine[] __asm__("s_09948d34");
extern const char msgSendData[] __asm__("s_09948da4");
extern const char msgContinue[] __asm__("s_09948e18");
extern const char channelName[] __asm__("s_09949200");

void startIpcWorker(CHBJobDU *job) __asm__("FUN_08f9eb0c");

enum {
    CommandRequestDownload = 9,
    CommandTransferData = 10,
    CommandTransferExit = 1,
    NoContext = 0x7fff,
    ErrorNotAvailable = 0x2200,
    ErrorReadFailed = 0x3001,
    HeaderSize = 15
};

CHBJobDU::CHBJobDU(CHBSWDLDataObject *dataObject, unsigned short blockId)
    : CHBIpcBase(CHBString(channelName))
    , CHBSWDLJobBase(dataObject)
    , m_360(0)
    , m_362(0)
    , m_364(0)
    , m_maxBlockSize(0)
    , m_blockCounter(0)
    , m_blockId(blockId)
    , m_paused(0)
    , m_transferPending(0)
    , m_392(0)
    , m_timer(this)
    , m_mutex(1, 0)
{
    setInitialProgress(dataObject->length());
    hbMemset(m_368, 0, sizeof(m_368));
    hbMemset(m_373, 0, sizeof(m_373));
}

CHBJobDU::~CHBJobDU()
{
}

void CHBJobDU::init()
{
    CHBTrace trace(&traceInit);
    CHBMutexLock lock(&m_mutex);
    if (m_dataObject && m_dataObject->open()) {
        openChannel();
        trace.info(msgInit, ipcHandle, ipcAvailable, ipcContextId);
        swdlDebugLog(msgInit, ipcHandle, ipcAvailable, ipcContextId);
        startIpcWorker(this);
        if (ipcContextId == NoContext) {
            trace.info(msgWorkerFailed);
            swdlDebugLog(msgWorkerFailed);
            finishJob(ErrorNotAvailable, 0);
        }
    } else {
        m_state = 1;
        finishJob(ErrorReadFailed, 0);
    }
}

void CHBJobDU::pauseJob()
{
    CHBTrace trace(&tracePauseJob);
    CHBMutexLock lock(&m_mutex);
    trace.info(msgPause);
    swdlDebugLog(msgPause);
    m_paused = 1;
    m_transferPending = 0;
}

void CHBJobDU::continueJob()
{
    CHBTrace trace(&traceContinueJob);
    CHBMutexLock lock(&m_mutex);
    trace.info(msgContinue, m_transferPending);
    swdlDebugLog(msgContinue, m_transferPending);
    m_paused = 0;
    if (m_transferPending) {
        m_transferPending = 0;
        sendTransferData(1);
    }
}

void CHBJobDU::sendTransferExit()
{
    CHBTrace trace(&traceSendTransferExit);
    CHBMutexLock lock(&m_mutex);
    m_message.m_length = 19;
    const char *command = ipcCommands[CommandTransferExit].m_data;
    if (command)
        m_message.set(command + 1, *command, 1);
    char data[17];
    data[0] = m_blockId;
    data[1] = 0;
    if (m_dataObject->readData(data + 2, HeaderSize) < HeaderSize) {
        handleError(ErrorReadFailed);
        return;
    }
    m_message.set(data, sizeof(data), 2);
    writeData();
}

void CHBJobDU::sendRequestDownload()
{
    CHBTrace trace(&traceSendRequestDownload);
    CHBMutexLock lock(&m_mutex);
    m_message.m_length = 4;
    const char *command = ipcCommands[CommandRequestDownload].m_data;
    if (command)
        m_message.set(command + 1, *command, 1);
    char data[8];
    data[0] = m_blockId;
    data[1] = 0;
    m_message.set(data, 2, 2);
    unsigned char message[3];
    memcpy(message, m_message.m_data, 3);
    hbPrintf(msgSendRequestLine, message[0], message[1]);
    trace.info(msgSendRequest, message[0], message[1]);
    swdlDebugLog(msgSendRequest, message[0], message[1]);
    writeData();
    m_timer.start(200, 1);
}

void CHBJobDU::execute()
{
    CHBTrace trace(&traceExecute);
    CHBMutexLock lock(&m_mutex);
    trace.info(msgErase, m_dataObject->name().c_str());
    swdlDebugLog(msgErase, m_dataObject->name().c_str());
    init();
    if (ipcConnected) {
        m_retries = 0;
        sendRequestDownload();
        progress(1);
    }
}

void CHBJobDU::sendTransferData(int next)
{
    CHBTrace trace(&traceSendTransferData);
    CHBMutexLock lock(&m_mutex);
    if (next) {
        m_blockSize = m_maxBlockSize;
        delete[] m_buffer;
        m_buffer = new unsigned char[m_blockSize + 2];
        m_blockSize = m_blockSize > m_dataObject->length() - m_position - HeaderSize
            ? m_dataObject->length() - m_position - HeaderSize
            : m_blockSize;
        if (m_dataObject->readData((char *)m_buffer + 2, m_blockSize) < m_blockSize) {
            handleError(ErrorReadFailed);
            return;
        }
        m_buffer[0] = m_blockCounter;
        m_buffer[1] = m_blockCounter >> 8;
    }
    m_message.m_length = m_blockSize + 4;
    const char *command = ipcCommands[CommandTransferData].m_data;
    if (command)
        m_message.set(command + 1, *command, 1);
    m_message.set(m_buffer, m_blockSize + 2, 2);
    if (m_blockSize <= 10)
        hbAssertFailed(600, fileName);
    hbPrintf(msgSendDataLine, m_buffer[0], m_buffer[1], m_buffer[2], m_buffer[3], m_buffer[4], m_buffer[5],
        m_buffer[6], m_buffer[7], m_buffer[8], m_buffer[9], m_buffer[10], m_buffer[11]);
    trace.info(msgSendData, m_buffer[0], m_buffer[1], m_buffer[2], m_buffer[3], m_buffer[4], m_buffer[5],
        m_buffer[6], m_buffer[7], m_buffer[8], m_buffer[9], m_buffer[10], m_buffer[11]);
    swdlDebugLog(msgSendData, m_buffer[0], m_buffer[1], m_buffer[2], m_buffer[3], m_buffer[4], m_buffer[5],
        m_buffer[6], m_buffer[7], m_buffer[8], m_buffer[9], m_buffer[10], m_buffer[11]);
    writeData();
}
