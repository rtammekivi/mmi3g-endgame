/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 */
#include "CHBJobIOCBase.h"
#include "CHBSWDLDebugLog.h"
#include "CHBTrace.h"

extern "C" void *memcpy(void *destination, const void *source, unsigned size);

extern unsigned short maxTransferSize __asm__("d_0994da60");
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
