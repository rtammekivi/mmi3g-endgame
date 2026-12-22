/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fcheck-new */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN15CRecorderReaderC1Ev=0x084e0210 _Znwj=0x0807e738 */
#include "CInfotainmentRecorderDevImpl.h"

extern const char devicePath[] __asm__("s_095408a4");
extern const char msgOpenFailed[] __asm__("s_095408b0");
extern const char msgOpened[] __asm__("s_095408e8");
extern const char msgTalkToRM[] __asm__("s_09540a04");
extern const char msgWriteFailed[] __asm__("s_09540a3c");
extern const char msgSendEntry[] __asm__("s_09540a5c");
extern const char msgReceived[] __asm__("s_095415dc");
extern const char msgIncomplete[] __asm__("s_09541600");
extern const char msgReadError[] __asm__("s_09541638");

extern CHBTrace readerTrace __asm__("d_09cdeb30");
int openDevice(const char *path, int mode, ...) __asm__("FUN_0804cc5c");
int closeDevice(int fd) __asm__("FUN_0804d12c");
int readDevice(int fd, void *data, unsigned size) __asm__("FUN_0804af98");
int writeDevice(int fd, const void *data, unsigned size) __asm__("FUN_0804a72c");
void *clearMemory(void *data, int value, unsigned size) __asm__("FUN_0804b7cc");

struct CRecorderEntry {
    CRecorderMessage m_header;
    unsigned short m_10;
    unsigned char m_data[2044];
};

struct CRecorderBlock {
    unsigned short m_total;
    unsigned char m_data[2062];
    unsigned short size() const { return *(const unsigned short *)m_data; }
};

void dispatchBlock(CRecorderBlock *block) __asm__("FUN_084e036c");

int CInfotainmentRecorderDevImpl::openConnection()
{
    if (recorderFd == -1) {
        recorderFd = openDevice(devicePath, 2);
        if (recorderFd == -1) {
            recorderTrace.info(msgOpenFailed, *errnoLocation());
        } else {
            recorderTrace.info(msgOpened, recorderFd);
            m_jobs.start(new CRecorderReader);
        }
    }
    return recorderFd != -1;
}

void CInfotainmentRecorderDevImpl::initVersions()
{
    m_fblock->m_getVersion.setMajor(1);
    m_fblock->m_getVersion.setMinor(0);
    m_fblock->m_getVersion.setRevision(1);
    m_fblock->m_getVersion.send();
    m_fblock->m_version.setMajor(1);
    m_fblock->m_version.setMinor(0);
    m_fblock->m_version.setRevision(1);
    m_fblock->m_version.send();
}

void CInfotainmentRecorderDevImpl::talkToRM(CRecorderMessage *message)
{
    if (recorderFd != -1) {
        message->m_transaction = ++m_transaction;
        recorderTrace.info(msgTalkToRM, message->m_command, message->m_functionId, message->m_parameter);
        if (writeDevice(recorderFd, message, message->m_size + 2) < message->m_size + 2u)
            recorderTrace.info(msgWriteFailed);
    }
}

void CInfotainmentRecorderDevImpl::sendEntry(unsigned short functionId, CMostPayload *payload)
{
    CRecorderEntry entry;
    entry.m_header.m_command = 8;
    entry.m_header.m_functionId = functionId;
    CMostPayloadBase &source = *payload;
    int size = source.read(entry.m_data, 400);
    recorderTrace.info(msgSendEntry, size + 4);
    entry.m_header.m_size = size + 10;
    talkToRM(&entry.m_header);
}

int CRecorderReader::run()
{
    CRecorderBlock block;
    clearMemory(block.m_data, 0, sizeof(block.m_data));
    while (recorderFd != -1) {
        int received = 0;
        int count;
        do {
            count = readDevice(recorderFd, block.m_data + received, sizeof(block.m_data) - received);
            received += count;
        } while (count > 0 && received < block.size() + 2u);
        unsigned total = block.size() + 2;
        if (received == total) {
            readerTrace.info(msgReceived, total);
            block.m_total = total;
            dispatchBlock(&block);
        } else {
            readerTrace.error(msgIncomplete, received, total, *errnoLocation());
        }
        if (count < 0) {
            closeDevice(recorderFd);
            recorderFd = -1;
            readerTrace.error(msgReadError, *errnoLocation());
        }
    }
    return stopped() || recorderFd == -1;
}
