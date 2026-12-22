/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 */
#include "CHBJobIOCBase.h"
#include "CHBSWDLDebugLog.h"
#include "CHBTrace.h"

extern "C" void *memcpy(void *destination, const void *source, unsigned size);

extern unsigned short maxTransferSize __asm__("d_0994da60");
extern const CHBTraceInfo traceHandleMessage __asm__("d_09d77e3c");
extern const char msgReceiverReady[] __asm__("s_0994bdf4");
extern const char msgStartDiagnosisSession[] __asm__("s_0994be08");
extern const char msgEraseOk[] __asm__("s_0994be34");
extern const char msgEraseFailed[] __asm__("s_0994be4c");
extern const char msgTransferOk[] __asm__("s_0994be88");
extern const char msgTransferFailed[] __asm__("s_0994bec4");
extern const char msgTransferExit[] __asm__("s_0994bf08");
extern const char msgDeviceName[] __asm__("s_0994bf30");
extern const char msgHardwareIdentifier[] __asm__("s_0994bf60");
extern const char msgSignatureOk[] __asm__("s_0994bf7c");
extern const char msgChecksumOk[] __asm__("s_0994bf90");
extern const char msgModuleActivated[] __asm__("s_0994bf9c");
extern const char msgSignatureFailed[] __asm__("s_0994bfb4");
extern const char msgChecksumFailed[] __asm__("s_0994bfcc");
extern const char msgECUReset[] __asm__("s_0994bfe0");
extern const char msgUnknownRoutine[] __asm__("s_0994c000");
extern const char msgTransferRejected[] __asm__("s_0994c030");
extern const char msgNegativeResponse[] __asm__("s_0994c050");
extern const char msgChecksumRejected[] __asm__("s_0994c090");
extern const char msgRejected[] __asm__("s_0994c0ac");
extern const char msgUnknownCommand[] __asm__("s_0994c0c0");
extern const CHBTraceInfo traceMemoryType __asm__("d_09d77ce0");
extern const CHBTraceInfo traceSendActivateModule __asm__("d_09d77d88");
extern const CHBTraceInfo traceSendTransferData __asm__("d_09d77db8");
extern const CHBTraceInfo traceStartErase __asm__("d_09d77dc4");
extern const CHBTraceInfo traceSendRequestDownload __asm__("d_09d77dd0");
extern const CHBTraceInfo traceInit __asm__("d_09d77e54");
extern const char msgInit[] __asm__("s_0994bd30");
extern const char msgWorkerFailed[] __asm__("s_0994bd74");
extern const char msgSendRequestLine[] __asm__("s_0994c0e0");
extern const char msgSendRequest[] __asm__("s_0994c174");
extern const char msgReadFailed[] __asm__("s_0994c208");
extern const char namePrefix[] __asm__("s_0994c244");
extern const char nameBolo[] __asm__("s_0994c24c");
extern const char nameRoutingTable[] __asm__("s_0994c254");
extern const char namePhysical[] __asm__("s_0994c264");
extern const char nameMainApplication[] __asm__("s_0994c270");
extern const char namePWC[] __asm__("s_0994c27c");
extern const char nameUnknown[] __asm__("s_0994c280");
extern const char msgStartEraseLine[] __asm__("s_0994c284");
extern const char msgStartErase[] __asm__("s_0994c2bc");
extern const char msgTargetTag[] __asm__("s_0994c2f4");
extern const char tagIOC[] __asm__("s_0994c31c");
extern const char tagGRT[] __asm__("s_0994c320");
extern const CHBTraceInfo traceVerify __asm__("d_09d77c70");
extern const CHBTraceInfo traceProgram __asm__("d_09d77c94");
extern const CHBTraceInfo traceErase __asm__("d_09d77cb8");
extern const char msgVerify[] __asm__("s_0994b928");
extern const char msgProgram[] __asm__("s_0994ba7c");
extern const char msgErase[] __asm__("s_0994bbd4");

enum {
    MaximumRetries = 100,
    ErrorErase = 0x2201,
    ErrorProgram = 0x2202,
    ErrorRejected = 0x2300,
    ErrorVerify = 0x2302
};

static inline void storeShort(unsigned char *data, const unsigned short &value)
{
    data[0] = value >> 8;
    data[1] = value;
}

static inline void storeAddress(unsigned char *data, unsigned value)
{
    data[0] = value >> 16;
    data[1] = value >> 8;
    data[2] = value;
}

void startIpcWorker(CHBIpcBase *job) __asm__("FUN_08f9eb0c");

enum {
    CommandRequestDownload = 9,
    CommandTransferData = 10,
    CommandActivateModule = 12,
    NoContext = 0x7fff,
    ErrorNotAvailable = 0x2200,
    ErrorReadFailed = 0x3001
};

void CHBJobIOCBase::init()
{
    CHBTrace trace(&traceInit);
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

void CHBJobIOCBase::sendRequestDownload()
{
    CHBTrace trace(&traceSendRequestDownload);
    m_retries = 0;
    m_message.m_length = 12;
    const char *command = ipcCommands[CommandRequestDownload].m_data;
    if (command)
        m_message.set(command + 1, *command, 1);
    unsigned char data[3];
    storeAddress(data, m_size);
    m_message.set(data, 3, 7);
    storeShort(data, maxTransferSize);
    m_message.set(data, 2, 10);
    storeAddress(data, m_address);
    m_message.set(data, 3, 2);
    unsigned char message[11];
    unsigned char type = m_memoryType;
    m_message.set(&type, 1, 5);
    memcpy(message, m_message.m_data, 11);
    hbPrintf(msgSendRequestLine, message[0], message[1], message[2], message[3], message[4], message[5], message[6],
        message[7], message[8], message[9], message[10]);
    trace.info(msgSendRequest, message[0], message[1], message[2], message[3], message[4], message[5], message[6],
        message[7], message[8], message[9], message[10]);
    swdlDebugLog(msgSendRequest, message[0], message[1], message[2], message[3], message[4], message[5], message[6],
        message[7], message[8], message[9], message[10]);
    writeData();
}

void CHBJobIOCBase::sendTransferData(int next)
{
    CHBTrace trace(&traceSendTransferData);
    if (next) {
        m_blockSize = maxTransferSize - 5;
        m_blockSize = m_blockSize > m_dataObject->length() - m_position ? m_dataObject->length() - m_position : m_blockSize;
        delete[] m_buffer;
        m_buffer = new unsigned char[m_blockSize];
        unsigned count = m_dataObject->readData((char *)m_buffer, m_blockSize);
        if (count < m_blockSize) {
            trace.error(msgReadFailed, m_blockSize, count);
            handleError(ErrorReadFailed);
            return;
        }
    }
    m_message.m_length = m_blockSize + 2;
    const char *command = ipcCommands[CommandTransferData].m_data;
    if (command)
        m_message.set(command + 1, *command, 1);
    m_message.set(m_buffer, m_blockSize, 2);
    writeData();
}

void CHBJobIOCBase::sendActivateModule()
{
    CHBTrace trace(&traceSendActivateModule);
    m_message.m_length = 6;
    const char *command = ipcCommands[CommandActivateModule].m_data;
    if (command)
        m_message.set(command + 1, *command, 1);
    writeData();
}

void CHBJobIOCBase::startErase(int type, unsigned address, unsigned size)
{
    CHBTrace trace(&traceStartErase);
    CHBString name(namePrefix);
    switch (type) {
    case MemoryBolo:
        name.append(nameBolo);
        break;
    case MemoryRoutingTable:
        name.append(nameRoutingTable);
        break;
    case MemoryPhysical:
        name.append(namePhysical);
        break;
    case MemoryMainApplication:
        name.append(nameMainApplication);
        break;
    case MemoryPWC:
        name = namePWC;
        break;
    default:
        name = nameUnknown;
        break;
    }
    hbPrintf(msgStartEraseLine, address, size, (unsigned char)type, name.c_str());
    trace.info(msgStartErase, address, size, (unsigned char)type, name.c_str());
    swdlDebugLog(msgStartErase, address, size, (unsigned char)type, name.c_str());
    m_address = address;
    m_memoryType = type;
    m_size = size;
    sendRequestDownload();
}

void CHBJobIOCBase::startProgram(int type)
{
    m_address = m_dataObject->address();
    m_memoryType = type;
    m_size = m_dataObject->length();
    m_position = 0;
    sendTransferData(1);
}

int CHBJobIOCBase::memoryType(CHBSWDLDataObject *dataObject)
{
    CHBTrace trace(&traceMemoryType);
    CHBString tag = dataObject->targetTag();
    trace.info(msgTargetTag, tag.c_str());
    swdlDebugLog(msgTargetTag, tag.c_str());
    int type;
    if (tag == CHBString(tagIOC))
        type = MemoryMainApplication;
    else if (tag == CHBString(tagGRT))
        type = MemoryRoutingTable;
    else if (tag == CHBString(namePWC))
        type = MemoryPWC;
    else if (tag == CHBString(nameBolo))
        type = MemoryBolo;
    else
        type = MemoryMainApplication;
    return type;
}

void CHBJobIOCVerify::execute()
{
    CHBTrace trace(&traceVerify);
    m_state = 1;
    init();
    trace.info(msgVerify, m_dataObject->name().c_str());
    swdlDebugLog(msgVerify, m_dataObject->name().c_str());
    if (ipcConnected) {
        startVerify(memoryType(m_dataObject), m_dataObject->address(), m_dataObject->length());
        progress(1);
    }
}

void CHBJobIOCProgram::execute()
{
    CHBTrace trace(&traceProgram);
    m_state = 1;
    init();
    trace.info(msgProgram, m_dataObject->name().c_str());
    swdlDebugLog(msgProgram, m_dataObject->name().c_str());
    if (ipcConnected)
        startProgram(memoryType(m_dataObject));
}

void CHBJobIOCErase::execute()
{
    CHBTrace trace(&traceErase);
    trace.info(msgErase, m_dataObject->name().c_str());
    swdlDebugLog(msgErase, m_dataObject->name().c_str());
    init();
    if (ipcConnected) {
        startErase(memoryType(m_dataObject), m_dataObject->address(), m_dataObject->length());
        progress(1);
    }
}

void CHBJobIOCBase::handleMessage(CHBIpcMessage &message)
{
    CHBTrace trace(&traceHandleMessage);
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
            if (data[3] == 1) {
                trace.info(msgEraseOk);
                swdlDebugLog(msgEraseOk);
                finishJob(0, 0);
            } else {
                trace.info(msgEraseFailed, data[0], data[1], data[2], data[3]);
                swdlDebugLog(msgEraseFailed, data[0], data[1], data[2], data[3]);
                handleError(ErrorErase);
                return;
            }
            break;
        case TransferData:
            if (data[3] == 1) {
                m_position += m_blockSize;
                trace.info(msgTransferOk, m_blockSize, m_position, m_size);
                swdlDebugLog(msgTransferOk, m_blockSize, m_position, m_size);
                progress(m_blockSize);
                if ((int)m_position >= (int)m_size)
                    finishJob(0, 0);
                else
                    sendTransferData(1);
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
            vf3c();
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
        case ChecksumRejected:
            trace.info(msgChecksumRejected);
            swdlDebugLog(msgChecksumRejected);
            trace.error(msgNegativeResponse, data[0], data[1], data[2]);
            if (m_retries < MaximumRetries) {
                m_retries++;
                vf3c();
                return;
            } else {
                handleError(ErrorVerify);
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
