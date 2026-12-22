/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CSWDataBufferC1Eii=0x086e4058 _ZN13CSWDataBufferC1ERKS_=0x086e4084 _ZN13CSWDataBufferD1Ev=0x086e40b8 _ZN9CSWStringC1ERK9CHBString=0x08609b1c _ZN9CSWStringD1Ev=0x08609ae0 _ZN13CHBDataStreamC1Ev=0x0807dd08 _ZN13CHBDataStreamD1Ev=0x0807d524 */
/* asmtree-syms: */
#include "CRBLogDevSoftwareDownload.h"
#include "CSWString.h"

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
    const CSWDataBuffer &read(int &value) const __asm__("FUN_0805e9d8");

private:
    int m_0[6];
};

class CHBDataStream {
public:
    CHBDataStream();
    ~CHBDataStream();
    void append(const short &value) { m_buffer.append(value); }

private:
    class CBuffer {
    public:
        int append(const short &value) __asm__("FUN_0805e9ba");

    private:
        int m_0[5];
    };

    int m_0;
    CBuffer m_buffer;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int printText(const char *format, ...) __asm__("FUN_08048fc4");
extern const char s_file[] __asm__("s_095c9464");
extern const char s_ignored[] __asm__("s_095c9484");
extern const char s_unknown[] __asm__("s_095c94c4");

int CRBLogApplicationRequest::setDevice(const CHBString &device)
{
    int isSet = m_device.set(device);
    if (!m_changed.isSet(1) && isSet)
        m_changed.set(1);
    return isSet;
}

int CRBLogApplicationRequest::setVersion(const CHBString &version)
{
    int isSet = m_version.set(version);
    if (!m_changed.isSet(3) && isSet)
        m_changed.set(3);
    return isSet;
}

int CRBLogResultRequest::setDevice(const CHBString &device)
{
    int isSet = m_device.set(device);
    if (!m_changed.isSet(1) && isSet)
        m_changed.set(1);
    return isSet;
}

bool CRBLogDevSoftwareDownload::registerDevice()
{
    if (!m_fblock->m_registration.setState(1))
        return false;
    if (!m_fblock->m_registration.setInstance(m_instance))
        return false;
    CHBDataStream data;
    data.append(768);
    if (!m_fblock->m_registration.setData(data))
        return false;
    if (!m_fblock->m_registration.prepare())
        return false;
    if (!m_fblock->m_registration.send())
        return false;
    return true;
}

void CRBLogDevSoftwareDownload::readFile(CSWString &name, int &error, int &idle)
{
    name = CSWString(m_fblock->m_file.name());
    error = m_fblock->m_file.error();
    idle = m_fblock->m_file.idle();
}

bool CRBLogDevSoftwareDownload::sendText(const CSWString &name, int result)
{
    if (!m_fblock->m_text.setName(name.str()))
        return false;
    if (!m_fblock->m_text.setResult(result))
        return false;
    if (!m_fblock->m_text.prepare())
        return false;
    if (!m_fblock->m_text.send())
        return false;
    return true;
}

bool CRBLogDevSoftwareDownload::sendState(const CSWString &name, int number, int state)
{
    if (!m_fblock->m_state.setName(name.str()))
        return false;
    if (!m_fblock->m_state.setNumber(number))
        return false;
    if (!m_fblock->m_state.setState(state))
        return false;
    if (!m_fblock->m_state.send())
        return false;
    return true;
}

bool CRBLogDevSoftwareDownload::sendModule(const CSWString &name, const CSWString &device, int number,
                                           const CSWString &version, const CSWString &state)
{
    if (!m_fblock->m_module.setName(name.str()))
        return false;
    if (!m_fblock->m_module.setDevice(device.str()))
        return false;
    if (!m_fblock->m_module.setNumber(number))
        return false;
    if (!m_fblock->m_module.setVersion(version.str()))
        return false;
    if (!m_fblock->m_module.setState(state.str()))
        return false;
    if (!m_fblock->m_module.send())
        return false;
    return true;
}

bool CRBLogDevSoftwareDownload::sendApplication(const CSWString &name, const CSWString &device, int number,
                                                const CSWString &version)
{
    if (!m_fblock->m_application.setName(name.str()))
        return false;
    if (!m_fblock->m_application.setDevice(device.str()))
        return false;
    if (!m_fblock->m_application.setNumber(number))
        return false;
    if (!m_fblock->m_application.setVersion(version.str()))
        return false;
    if (!m_fblock->m_application.prepare())
        return false;
    if (!m_fblock->m_application.send())
        return false;
    return true;
}

bool CRBLogDevSoftwareDownload::sendResult(const CSWString &name, const CSWString &device, int number, int result)
{
    if (!m_fblock->m_result.setName(name.str()))
        return false;
    if (!m_fblock->m_result.setDevice(device.str()))
        return false;
    if (!m_fblock->m_result.setNumber(number))
        return false;
    if (!m_fblock->m_result.setResult(result))
        return false;
    if (!m_fblock->m_result.prepare())
        return false;
    if (!m_fblock->m_result.send())
        return false;
    return true;
}

bool CRBLogDevSoftwareDownload::requestData(int handle, int size)
{
    if (!m_fblock->m_data.setHandle(handle))
        return false;
    if (!m_fblock->m_data.setSize(size))
        return false;
    if (!m_fblock->m_data.prepare())
        return false;
    if (!m_fblock->m_data.send())
        return false;
    return true;
}

void CRBLogDevSoftwareDownload::readData(int &error, CSWDataList &data)
{
    error = m_fblock->m_data.error();
    CSWDataBuffer buffer(m_fblock->m_data.data());
    buffer.copyTo(data);
}

bool CRBLogDevSoftwareDownload::requestBlock(int handle, int size)
{
    if (!m_fblock->m_blockStatus.setHandle(handle))
        return false;
    if (!m_fblock->m_blockStatus.setSize(size))
        return false;
    if (!m_fblock->m_blockStatus.prepare())
        return false;
    if (!m_fblock->m_blockStatus.send())
        return false;
    return true;
}

void CRBLogDevSoftwareDownload::readBlock(unsigned char &kind, int &offset, CSWDataList &data)
{
    kind = m_fblock->m_blockStatus.kind();
    offset = m_fblock->m_blockStatus.offset();
    CSWDataBuffer buffer(m_fblock->m_blockStatus.data());
    buffer.copyTo(data);
}

bool CRBLogDevSoftwareDownload::sendTrain(int receiver, const CSWString &name)
{
    if (!m_fblock->m_train.setReceiver(receiver))
        return false;
    if (!m_fblock->m_train.setName(name.str()))
        return false;
    if (!m_fblock->m_train.send())
        return false;
    return true;
}

static inline int isUnexpected(unsigned short code)
{
    return code != 35 && code != 36 && code != 32;
}

void CRBLogDevSoftwareDownload::processStatus(CRBLogDevEvent *event)
{
    int code = event->m_data.code();
    if (code == 2) {
        onModeStatus();
    } else if (code == 3) {
        onPhaseStatus();
    } else if (code == 4) {
        onProgressStatus();
    } else if (code == 16) {
        onFileStatus();
    } else if (code == 50) {
        onDeviceStatus();
    }
}

void CRBLogDevSoftwareDownload::processAcknowledge(CRBLogDevEvent *event)
{
    unsigned short code = event->m_data.code();
    if (isUnexpected(code) && code != 33)
        hbAssertFailed(888, s_file);
    m_handler->onAcknowledge();
}

void CRBLogDevSoftwareDownload::processResult(CRBLogDevEvent *event)
{
    int code = event->m_data.code();
    if (code == 32) {
        onTextResult();
    } else if (code == 33) {
        onStateResult();
    } else if (code == 34) {
        onDataResult();
    } else if (code == 35) {
        onBlockResult();
    } else if (code == 36) {
        onModuleResult();
    } else if (code == 272) {
        onTrainResult();
    }
}

void CRBLogDevSoftwareDownload::subscribe()
{
    if (!m_isSubscribed) {
        m_fblock->version()->addListener(this);
        m_fblock->mode()->addListener(this);
        m_fblock->phase()->addListener(this);
        m_fblock->module()->addListener(this);
        m_fblock->application()->addListener(this);
        m_fblock->progress()->addListener(this);
        m_fblock->device()->addListener(this);
        m_fblock->dataStatus()->addListener(this);
        m_fblock->blockStatus()->addListener(this);
        m_fblock->status()->addListener(this);
    }
}

void CRBLogDevSoftwareDownload::processEvent(CRBLogDevEvent *event)
{
    switch (event->m_data.m_kind) {
    case 11:
        m_isRunning = 1;
        subscribe();
        m_handler->onStart();
        break;
    case 12:
        if (!m_isSubsystemReady || !m_isOnOffReady) {
            m_isRunning = 0;
            m_handler->onStop();
        }
        break;
    case 1:
        processStatus(event);
        break;
    case 6:
        processAcknowledge(event);
        break;
    case 7:
        processResult(event);
        break;
    case 4:
        processError(event);
        break;
    case 8:
    case 9:
    case 10:
        printText(s_ignored, event->m_data.m_kind, event->m_data.m_code);
        break;
    default:
        printText(s_unknown, event->m_data.m_kind, event->m_data.m_code);
        break;
    }
}

void CRBLogDevSoftwareDownload::reportMode()
{
    CRBLogModeAttribute *attribute = m_fblock->mode();
    int mode = attribute->m_mode.value();
    if (mode == 0) {
        m_handler->onModeCleared();
    } else if (mode == 3) {
        m_handler->onModeDenied();
    } else if (attribute->receiver() == 4095) {
        if (mode == 1)
            m_handler->onFinished();
        else if (mode == 7)
            m_handler->onStarted();
    } else if (mode == 2) {
        m_handler->onStoppedByUser();
    }
}

void CRBLogDevSoftwareDownload::reportPhase()
{
    int phase = m_fblock->phase()->m_phase.value();
    if (phase == 1) {
        m_handler->onPrepare();
    } else if (phase == 3) {
        m_handler->onDownload();
    } else if (phase == 6) {
        m_handler->onVerify();
    } else if (phase == 7) {
        m_handler->onActivate();
    } else if (phase == 5) {
        m_handler->onCheck();
    } else if (phase == 0) {
        m_handler->onIdle();
    } else if (phase == 2) {
        m_handler->onStopped();
    }
}

void CRBLogDevSoftwareDownload::reportProgress()
{
    CRBLogProgressAttribute *attribute = m_fblock->progress();
    unsigned char kind = attribute->m_kind.value();
    int progress = attribute->m_progress.value();
    m_handler->onProgress(kind, progress);
}

void CRBLogDevSoftwareDownload::reportDataStatus()
{
    const CSWDataBuffer &data = m_fblock->dataStatus()->m_stream.value();
    int handle = 0;
    data.read(handle);
    int error = 0;
    data.read(error);
    m_handler->onDataStatus(handle, error);
}

void CRBLogDevSoftwareDownload::reportBlockStatus()
{
    CRBLogStreamAttribute *attribute = m_fblock->blockStatus();
    const CSWDataBuffer &data = attribute->m_stream.value();
    int handle = 0;
    data.read(handle);
    int error = 0;
    data.read(error);
    int size = attribute->m_size.value();
    m_handler->onBlockStatus(handle, error, size);
}

bool CRBLogDevSoftwareDownload::sendBlock(const CSWString &name, int number, int offset, int size, int id, int flags,
                                          const CSWDataList &data)
{
    if (!m_fblock->m_block.setName(name.str()))
        return false;
    if (!m_fblock->m_block.setNumber(number))
        return false;
    if (!m_fblock->m_block.setOffset(offset))
        return false;
    if (!m_fblock->m_block.setSize(size))
        return false;
    if (!m_fblock->m_block.setId(id))
        return false;
    if (!m_fblock->m_block.setFlags(flags))
        return false;
    CSWDataBuffer buffer(0, data.count());
    if (!buffer.assign(data))
        return false;
    if (!m_fblock->m_block.setData(buffer))
        return false;
    if (!m_fblock->m_block.send())
        return false;
    return true;
}
