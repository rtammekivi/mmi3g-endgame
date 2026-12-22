/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV8CHBJobDU=0x09948b4c _ZN10CHBIpcBaseC2ERK9CHBString=0x08fa564c _ZN10CHBIpcBaseD2Ev=0x08fa55b0 _ZN14CHBSWDLJobBaseC2EP17CHBSWDLDataObject=0x08f9e148 _ZN14CHBSWDLJobBaseD2Ev=0x08f9e1b8 _ZN14CTimerListenerC2Ev=0x0808581c _ZN14CTimerListenerD2Ev=0x080857fc _ZN8CHBTimerC1EP14CTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN8CHBMutexC1Eii=0x080847d8 _ZN8CHBMutexD1Ev=0x080847ec _ZN12CHBMutexLockC1EP8CHBMutex=0x086eb0e4 _ZN12CHBMutexLockD1Ev=0x086eb108 _ZN8CHBJobDUC1EP17CHBSWDLDataObjectt=0x08f9fc58 _ZN8CHBJobDUD0Ev=0x08f9fb40 _ZN8CHBJobDUD1Ev=0x08f9fbe0 _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBJobDU.h"
#include "CHBSWDLDebugLog.h"
#include "CHBTrace.h"

void *hbMemset(void *destination, int value, unsigned size) __asm__("FUN_0804b7cc");
extern "C" void *memcpy(void *destination, const void *source, unsigned size);

extern const CHBTraceInfo traceHandleMessage __asm__("d_09d77a28");
extern const char msgReceiverReady[] __asm__("s_09948e38");
extern const char msgStartDiagnosisSession[] __asm__("s_09948e4c");
extern const char msgDownloadOk[] __asm__("s_09948e78");
extern const char msgPaused[] __asm__("s_09948eb8");
extern const char msgDownloadFailed[] __asm__("s_09948ecc");
extern const char msgTransferOk[] __asm__("s_09948f14");
extern const char msgPaused2[] __asm__("s_09948f50");
extern const char msgTransferFailed[] __asm__("s_09948f68");
extern const char msgTransferExit[] __asm__("s_09948fac");
extern const char msgTransferExitOk[] __asm__("s_09948fd4");
extern const char msgTransferExitFailed[] __asm__("s_0994900c");
extern const char msgDeviceName[] __asm__("s_09949054");
extern const char msgHardwareIdentifier[] __asm__("s_09949084");
extern const char msgSignatureOk[] __asm__("s_099490a0");
extern const char msgChecksumOk[] __asm__("s_099490b4");
extern const char msgModuleActivated[] __asm__("s_099490c0");
extern const char msgSignatureFailed[] __asm__("s_099490d8");
extern const char msgChecksumFailed[] __asm__("s_099490f0");
extern const char msgECUReset[] __asm__("s_09949104");
extern const char msgUnknownRoutine[] __asm__("s_09949124");
extern const char msgTransferRejected[] __asm__("s_09949154");
extern const char msgNegativeResponse[] __asm__("s_09949174");
extern const char msgRejected[] __asm__("s_099491b4");
extern const char msgUnknownCommand[] __asm__("s_099491c8");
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

enum {
    MaximumRetries = 20,
    ErrorErase = 0x2201,
    ErrorProgram = 0x2202,
    ErrorRejected = 0x2300,
    ErrorVerify = 0x2302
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

static inline int isEqual(const unsigned short &expected, int value)
{
    return expected == value;
}

void CHBJobDU::handleMessage(CHBIpcMessage &message)
{
    CHBTrace trace(&traceHandleMessage);
    CHBMutexLock lock(&m_mutex);
    unsigned char code = 0;
    const unsigned char *data = message.m_data;
    if (diagParser(ipcCommands, data, &code)) {
        switch (code) {
        case ReceiverReady:
            trace.info(msgReceiverReady);
            swdlDebugLog(msgReceiverReady);
            if (!ipcConnected) {
                ipcConnected = 1;
                execute();
            }
            break;
        case StartDiagnosisSession:
            trace.info(msgStartDiagnosisSession);
            swdlDebugLog(msgStartDiagnosisSession);
            break;
        case RequestDownload:
            if (!data[3]) {
                m_360 = readShort(data + 8);
                m_blockCounter = m_360;
                m_362 = readShort(data + 10);
                m_364 = readShort(data + 6);
                m_maxBlockSize = readShort(data + 4);
                memcpy(m_368, data + 12, 4);
                trace.info(msgDownloadOk, m_360, m_362, m_364, m_maxBlockSize, m_368);
                swdlDebugLog(msgDownloadOk, m_360, m_362, m_364, m_maxBlockSize, m_368);
                m_retries = 0;
                m_size = m_dataObject->length();
                if (!m_paused) {
                    sendTransferData(1);
                } else {
                    trace.info(msgPaused);
                    swdlDebugLog(msgPaused);
                    m_transferPending = 1;
                }
            } else {
                trace.info(msgDownloadFailed, data[0], data[1], data[2], data[3]);
                swdlDebugLog(msgDownloadFailed, data[0], data[1], data[2], data[3]);
                if (m_retries < MaximumRetries) {
                    if (m_timer.isRunning()) {
                        m_392 = 1;
                    } else {
                        m_retries++;
                        sendRequestDownload();
                    }
                } else {
                    handleError(ErrorErase);
                }
            }
            break;
        case TransferData:
            if (!data[3]) {
                if (!isEqual(m_blockCounter, readShort(data + 1)))
                    hbAssertFailed(225, fileName);
                m_position += m_blockSize;
                trace.info(msgTransferOk, m_blockSize, m_position, m_size);
                swdlDebugLog(msgTransferOk, m_blockSize, m_position, m_size);
                m_retries = 0;
                progress(m_blockSize);
                if ((int)m_position >= (int)m_size - HeaderSize) {
                    sendTransferExit();
                } else {
                    m_blockCounter++;
                    if (!m_paused) {
                        sendTransferData(1);
                    } else {
                        trace.info(msgPaused2);
                        swdlDebugLog(msgPaused2);
                        m_transferPending = 1;
                    }
                }
            } else {
                trace.info(msgTransferFailed, data[0], data[1], data[2], data[3]);
                swdlDebugLog(msgTransferFailed, data[0], data[1], data[2], data[3]);
                if (m_retries < MaximumRetries) {
                    m_retries++;
                    sendTransferData(0);
                } else {
                    handleError(ErrorProgram);
                }
            }
            break;
        case TransferExit:
            trace.info(msgTransferExit);
            swdlDebugLog(msgTransferExit);
            if (__builtin_expect(!data[3], 1)) {
                if (!isEqual(m_blockId, readShort(data + 1)))
                    hbAssertFailed(274, fileName);
                memcpy(m_373, data + 4, 4);
                trace.info(msgTransferExitOk, m_373);
                swdlDebugLog(msgTransferExitOk, m_373);
                finishJob(0, 0);
            } else {
                trace.info(msgTransferExitFailed, data[0], data[1], data[2], data[3]);
                swdlDebugLog(msgTransferExitFailed, data[0], data[1], data[2], data[3]);
                handleError(ErrorVerify);
                return;
            }
            break;
        case DeviceName: {
            char name[250];
            memcpy(name, data + 2, message.m_length - 2);
            name[message.m_length - 2] = 0;
            trace.info(msgDeviceName, name);
            swdlDebugLog(msgDeviceName, name);
            m_300 = name;
            trace.info(msgHardwareIdentifier, m_300.c_str());
            swdlDebugLog(msgHardwareIdentifier, m_300.c_str());
            finishJob(0, 0);
            return;
        }
        case SignatureOk:
            trace.info(msgSignatureOk);
            swdlDebugLog(msgSignatureOk);
            finishJob(0, 0);
            break;
        case ChecksumOk:
            trace.info(msgChecksumOk);
            swdlDebugLog(msgChecksumOk);
            finishJob(0, 0);
            break;
        case ModuleActivated:
            trace.info(msgModuleActivated);
            swdlDebugLog(msgModuleActivated);
            finishJob(0, 0);
            break;
        case SignatureFailed:
            trace.error(msgSignatureFailed);
            handleError(ErrorVerify);
            break;
        case ChecksumFailed:
            trace.error(msgChecksumFailed);
            handleError(ErrorVerify);
            return;
        case ECUReset:
            trace.info(msgECUReset);
            swdlDebugLog(msgECUReset);
            break;
        case UnknownRoutine:
            trace.warning(msgUnknownRoutine);
            break;
        case TransferDataRejected:
            trace.info(msgTransferRejected);
            swdlDebugLog(msgTransferRejected);
            trace.error(msgNegativeResponse, data[0], data[1], data[2]);
            if (m_retries < MaximumRetries) {
                m_retries++;
                sendTransferData(0);
                return;
            } else {
                handleError(ErrorProgram);
            }
            return;
        case Rejected:
            trace.info(msgRejected);
            swdlDebugLog(msgRejected);
            trace.error(msgNegativeResponse, data[0], data[1], data[2]);
            handleError(ErrorRejected);
            return;
        default:
            trace.info(msgUnknownCommand, data[0]);
            swdlDebugLog(msgUnknownCommand, data[0]);
            break;
        }
    } else {
        trace.info(msgUnknownCommand, data[0]);
        swdlDebugLog(msgUnknownCommand, data[0]);
    }
}
