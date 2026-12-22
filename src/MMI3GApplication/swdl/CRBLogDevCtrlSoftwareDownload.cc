/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1ERK9CHBString=0x08609b1c _ZN9CSWStringD1Ev=0x08609ae0 _Znwj=0x0807e738 _ZN9CHBStringC1EPKc=0x08078040 _ZN13CSWDataBufferC1Eii=0x086e4058 _ZN13CSWDataBufferC1ERKS_=0x086e4084 _ZN13CSWDataBufferD1Ev=0x086e40b8 _ZN17CMostRegistryLockD1Ev=0x08075598 _ZN12CRBLogFblockC1EhjPvS0_=0x0876734c _ZN18CSGOnOffClientBaseC2EPv=0x08769b10 _ZN26CSGMostSubsystemClientBaseC2EPv=0x08dd3444 _ZN19CRBLogMessageClientC2Ev=0x08182f60 _ZN22CRBLogSoftwareDownloadC2Ev=0x086c7848 _ZN18CHBClient_093d6fb8C2Ev=0x0808adb8 _ZTV29CRBLogDevCtrlSoftwareDownload=0x095be500 _ZN29CRBLogDevCtrlSoftwareDownloadC1EP21CRBLogDownloadHandlerj=0x0869aa48 _ZN12CRBLogFblockC1ERKhjPvS2_=0x0876734c */
#include "CRBLogDevCtrlSoftwareDownload.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CMostFblockRegistry.h"

class CSWDataList {
public:
    int count() const __asm__("FUN_0866c7fc");
};

class CSWDataBuffer {
public:
    CSWDataBuffer(int size, int capacity);
    CSWDataBuffer(const CSWDataBuffer &other);
    ~CSWDataBuffer();
    bool assign(const CSWDataList &data) __asm__("FUN_086e438c");
    bool copyTo(CSWDataList &data) const __asm__("FUN_086e43f0");

private:
    int m_0[6];
};

class CSWNotificationData {
public:
    int request() const { return m_request; }

    int m_id;
    char m_4[12];
    int m_request;
};

class CSWNotification {
public:
    char m_0[20];
    CSWNotificationData m_data;
};

class CRBLogReply {
public:
    void setReceiver(int receiver) __asm__("FUN_08099c64");
    void setRequest(int request) __asm__("FUN_08099cbe");
    int send() __asm__("FUN_08099b1a");

private:
    int m_0;
};

class CRBLogBlockAttribute {
public:
    const CHBString &name() const __asm__("FUN_0875ddf4");
    int device() const __asm__("FUN_0875de10");
    int number() const __asm__("FUN_0875de2c");
    int size() const __asm__("FUN_0875de48");
    int offset() const __asm__("FUN_0875de64");
    int flags() const __asm__("FUN_0875de80");
    const CSWDataBuffer &data() const __asm__("FUN_0875de9c");

private:
    char m_0[972];
};

class CRBLogFileReply : public CRBLogReply {
public:
    bool setName(const CHBString &name) __asm__("FUN_0875e380");
    bool setError(unsigned short error) __asm__("FUN_0875e3d8");
    int setIdle(int idle) __asm__("FUN_0875e430");

private:
    char m_4[1732];
};

class CRBLogTextReply : public CRBLogReply {
public:
    bool setError(unsigned short error) __asm__("FUN_0875ee64");

private:
    char m_4[424];
};

class CRBLogDataReply : public CRBLogReply {
public:
    bool setError(unsigned short error) __asm__("FUN_0875f24c");
    bool setData(const CSWDataBuffer &data) __asm__("FUN_0875f2a4");

private:
    char m_4[540];
};

class CRBLogBlockReply : public CRBLogReply {
public:
    bool setKind(unsigned char kind) __asm__("FUN_0875f658");
    bool setOffset(int offset) __asm__("FUN_0875f6b0");
    bool setData(const CSWDataBuffer &data) __asm__("FUN_0875f708");

private:
    char m_4[920];
};

class CRBLogModuleAttribute {
public:
    const CHBString &name() const __asm__("FUN_0875fd14");
    const CHBString &device() const __asm__("FUN_0875fd30");
    int number() const __asm__("FUN_0875fd4c");
    const CHBString &version() const __asm__("FUN_0875fd68");
    const CHBString &state() const __asm__("FUN_0875fd84");

private:
    char m_0[1232];
};

class CRBLogApplicationAttribute {
public:
    const CHBString &name() const __asm__("FUN_087604d8");
    const CHBString &device() const __asm__("FUN_087604f4");
    int number() const __asm__("FUN_08760510");
    const CHBString &version() const __asm__("FUN_0876052c");

private:
    char m_0[620];
};

class CRBLogResultAttribute {
public:
    const CHBString &name() const __asm__("FUN_087609e4");
    const CHBString &device() const __asm__("FUN_08760a00");
    int number() const __asm__("FUN_08760a1c");
    int result() const __asm__("FUN_08760a38");

private:
    char m_0[1928];
};

class CRBLogFblock : public CMostFblock {
public:
    CRBLogFblock(const unsigned char &id, unsigned instance, void *device, void *client);

    char m_0[1080];
    CRBLogBlockAttribute m_block;
    CRBLogFileReply m_file;
    CRBLogTextReply m_text;
    CRBLogDataReply m_data;
    CRBLogBlockReply m_blockReply;
    CRBLogModuleAttribute m_module;
    CRBLogApplicationAttribute m_application;
    CRBLogResultAttribute m_result;
};

CRBLogFblock *getRBLogFblock(unsigned instance, void *device, int reserved) __asm__("FUN_0869a73c");

extern const CHBTraceInfo s_trace __asm__("d_09ce483c");
extern const char s_replying[] __asm__("s_095be81c");
extern const char s_broadcast[] __asm__("s_095be838");
extern const char s_file[] __asm__("s_095be844");
extern const char s_onOff[] __asm__("s_095be868");
extern const char s_most[] __asm__("s_095be878");

void CRBLogDevCtrlSoftwareDownload::readBlock(CSWString &name, int &device, int &number, int &size, int &offset,
                                              int &flags, CSWDataList &data)
{
    name = CSWString(m_fblock->m_block.name());
    device = m_fblock->m_block.device();
    number = m_fblock->m_block.number();
    size = m_fblock->m_block.size();
    offset = m_fblock->m_block.offset();
    flags = m_fblock->m_block.flags();
    CSWDataBuffer buffer(m_fblock->m_block.data());
    buffer.copyTo(data);
}

bool CRBLogDevCtrlSoftwareDownload::replyFile(const CSWString &name, int error, int idle, int request)
{
    int invalid = m_fblock->m_file.setName(CHBString(name.c_str())) ^ 1;
    if (invalid)
        return false;
    if (!m_fblock->m_file.setError(error))
        return false;
    if (!m_fblock->m_file.setIdle(idle))
        return false;
    return true;
}

void CRBLogDevCtrlSoftwareDownload::readModule(CSWString &name, CSWString &device, int &number, CSWString &version,
                                               CSWString &state)
{
    name = CSWString(m_fblock->m_module.name());
    device = CSWString(m_fblock->m_module.device());
    number = m_fblock->m_module.number();
    version = CSWString(m_fblock->m_module.version());
    state = CSWString(m_fblock->m_module.state());
}

void CRBLogDevCtrlSoftwareDownload::readApplication(CSWString &name, CSWString &device, int &number,
                                                    CSWString &version)
{
    name = CSWString(m_fblock->m_application.name());
    device = CSWString(m_fblock->m_application.device());
    number = m_fblock->m_application.number();
    version = CSWString(m_fblock->m_application.version());
}

void CRBLogDevCtrlSoftwareDownload::readResult(CSWString &name, CSWString &device, int &number, int &result)
{
    name = CSWString(m_fblock->m_result.name());
    device = CSWString(m_fblock->m_result.device());
    number = m_fblock->m_result.number();
    result = m_fblock->m_result.result();
}

bool CRBLogDevCtrlSoftwareDownload::replyReceiver(int receiver, int error)
{
    if (!m_fblock->m_text.setError(error))
        return false;
    m_fblock->m_text.setReceiver(receiver);
    m_fblock->m_text.send();
    return true;
}

bool CRBLogDevCtrlSoftwareDownload::sendBlock(int receiver, int kind, int offset,
                                              const CSWDataList &data, int request)
{
    if (!m_fblock->m_blockReply.setKind(kind))
        return false;
    if (!m_fblock->m_blockReply.setOffset(offset))
        return false;
    int count = data.count();
    CSWDataBuffer buffer(count, data.count());
    buffer.assign(data);
    if (!m_fblock->m_blockReply.setData(buffer))
        return false;
    m_fblock->m_blockReply.setReceiver(receiver);
    m_fblock->m_blockReply.setRequest(request);
    m_fblock->m_blockReply.send();
    return true;
}

bool CRBLogDevCtrlSoftwareDownload::sendData(int receiver, int error, const CSWDataList &data,
                                             int request)
{
    if (!m_fblock->m_data.setError(error))
        return false;
    int count = data.count();
    CSWDataBuffer buffer(count, data.count());
    buffer.assign(data);
    if (!m_fblock->m_data.setData(buffer))
        return false;
    m_fblock->m_data.setReceiver(receiver);
    m_fblock->m_data.setRequest(request);
    m_fblock->m_data.send();
    return true;
}

void CRBLogDevCtrlSoftwareDownload::replyBroadcast(CSWNotification *message)
{
    CHBTrace trace(&s_trace);
    if (trace.isEnabled(64))
        trace.debug(s_replying, message->m_data.m_request);
    const CSWNotificationData &data = message->m_data;
    replyFile(CSWString(s_broadcast), 4095, !swdlContainer()->isLogging(), data.request());
    sendFile(data.m_request);
}

void CRBLogDevCtrlSoftwareDownload::onNotification(CSWNotification *message)
{
    switch (message->m_data.m_id) {
    case 12:
        m_running = 1;
        m_handler->start();
        break;
    case 13:
        if (!m_subsystemReady || !m_onOffReady) {
            m_running = 0;
            m_handler->stop();
        }
        break;
    case 17:
        replyBroadcast(message);
        break;
    }
}

CRBLogFblock *getRBLogFblock(unsigned instance, void *device, int reserved)
{
    if (reserved)
        hbAssertFailed(763, s_file);
    unsigned char id = configuredFblockId(mostConfiguration(), 194);
    unsigned address = id << 8 | instance;
    CMostFblockRegistry *registry = fblockRegistry();
    CRBLogFblock *fblock = static_cast<CRBLogFblock *>(registry->find(address));
    if (!fblock) {
        CMostRegistryLock lock;
        void *client = mostControlClient();
        fblock = new CRBLogFblock(id, instance, device, client);
        registry->add(address, fblock);
    } else {
        fblock->addDevice(device);
    }
    return fblock;
}

CRBLogDevCtrlSoftwareDownload::CRBLogDevCtrlSoftwareDownload(CRBLogDownloadHandler *handler, unsigned instance)
    : CSGOnOffClientBase(const_cast<char *>(s_onOff)), CSGMostSubsystemClientBase(const_cast<char *>(s_most)),
      m_fblock(getRBLogFblock(instance, this, 0)), m_96(0), m_running(0), m_subsystemReady(0), m_onOffReady(1)
{
    m_handler = handler;
    subscribe();
    CSGOnOffClientBase::request(0xc0000008, true);
    CSGMostSubsystemClientBase::request(0xc0000000, true);
}
