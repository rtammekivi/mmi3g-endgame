/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN18CSGOnOffClientBaseC2EPv=0x08769b10 _ZN19CRBLogMessageClientC2Ev=0x08182f60 _ZN26CSGMostSubsystemClientBaseC2EPv=0x08dd3444 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringD1Ev=0x08609ae0 _ZN20CASWDLEventProcessorD2Ev=0x086c76c4 _ZN20CASWDLEventProcessorC2Ev=0x086c76ac _ZN19CRBLogMessageClientD2Ev=0x08182f1c _ZN32CHBNetBlockInformationClientBaseC2EPv=0x08de923c _ZN32CHBNetBlockInformationClientBaseD2Ev=0x08de92a8 _ZN18CSGOnOffClientBaseD2Ev=0x08769b7c _ZN26CSGMostSubsystemClientBaseD2Ev=0x08dd34b0 _ZTV23CASWDLProcessRBLogEvent=0x095c1090 _ZN23CASWDLProcessRBLogEventC1EjP20CASWDLRequestHandlerP19CASWDLRequestReader=0x086a5028 _ZN23CASWDLProcessRBLogEventD1Ev=0x086a4f90 _ZN23CASWDLProcessRBLogEventD0Ev=0x086a4e9c _ZN23CASWDLProcessRBLogEventC1EjP19CASWDLRequestReaderP20CASWDLRequestHandler=0x086a5028 _ZN11CSWDataListC1Eii=0x0865ae90 _ZN11CSWDataListD1Ev=0x0865ae40 */
#include "CASWDLProcessRBLogEvent.h"
#include "CSWString.h"

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

extern int g_ignoreNetBlock __asm__("d_09a38484");
extern const char s_defaultVersion[] __asm__("s_095c1240");
extern const char s_decimal[] __asm__("s_095c1244");
extern const char s_most[] __asm__("s_095c1290");
extern const char s_onOff[] __asm__("s_095c12a0");

class CSWDataList {
public:
    CSWDataList(int capacity, int grow);
    ~CSWDataList();

private:
    char m_0[20];
};

class CSWNotification {
public:
    char m_0[20];
    unsigned m_kind;
    short m_24;
    unsigned short m_attribute;
    char m_28[8];
    int m_request;
};

class CRBLogAttribute {
public:
    void addClient(CRBLogMessageClient *client) __asm__("FUN_08099e90");

private:
    int m_0;
};

template <int size>
class CRBLogAttributeOf : public CRBLogAttribute {
private:
    char m_4[size - 4];
};

class CRBLogFblock {
public:
    char m_0[632];
    CRBLogAttributeOf<448> m_block;
    CRBLogAttributeOf<616> m_file;
    CRBLogAttributeOf<356> m_text;
    CRBLogAttributeOf<476> m_data;
    CRBLogAttributeOf<452> m_device;
    CRBLogAttributeOf<428> m_module;
    CRBLogAttributeOf<380> m_application;
    CRBLogAttributeOf<428> m_result;
    CRBLogAttributeOf<544> m_attribute34;
    CRBLogAttributeOf<520> m_attribute35;
    CRBLogAttributeOf<404> m_attribute36;
    CRBLogAttributeOf<1232> m_attribute48;
    CRBLogAttributeOf<620> m_attribute49;
    CRBLogAttributeOf<596> m_attribute50;
    CRBLogAttributeOf<404> m_attribute256;
    CRBLogAttributeOf<476> m_attribute272;
    CRBLogAttribute m_attribute512;
};

CRBLogFblock *getRBLogFblock(unsigned instance, CRBLogMessageClient *client, int reserved) __asm__("FUN_0869a73c");

CASWDLProcessRBLogEvent::CASWDLProcessRBLogEvent(unsigned instance, CASWDLRequestReader *reader, CASWDLRequestHandler *handler)
    : CHBNetBlockInformationClientBase(const_cast<char *>(s_most)), CSGOnOffClientBase(const_cast<char *>(s_onOff)),
      CSGMostSubsystemClientBase(const_cast<char *>(s_most)), m_handler(handler), m_reader(reader),
      m_fblock(getRBLogFblock(instance, this, 0)), m_connected(0), m_onOffReady(0), m_subsystemReady(1)
{
    m_fblock->m_block.addClient(this);
    m_fblock->m_file.addClient(this);
    m_fblock->m_text.addClient(this);
    m_fblock->m_data.addClient(this);
    m_fblock->m_device.addClient(this);
    m_fblock->m_module.addClient(this);
    m_fblock->m_application.addClient(this);
    m_fblock->m_result.addClient(this);
    m_fblock->m_attribute34.addClient(this);
    m_fblock->m_attribute35.addClient(this);
    m_fblock->m_attribute36.addClient(this);
    m_fblock->m_attribute48.addClient(this);
    m_fblock->m_attribute49.addClient(this);
    m_fblock->m_attribute50.addClient(this);
    m_fblock->m_attribute256.addClient(this);
    m_fblock->m_attribute272.addClient(this);
    m_fblock->m_attribute512.addClient(this);
    CHBNetBlockInformationClientBase::request(0xc0000001, true);
    CSGOnOffClientBase::request(0xc0000008, true);
    CSGMostSubsystemClientBase::request(0xc0000000, true);
}

CASWDLProcessRBLogEvent::~CASWDLProcessRBLogEvent()
{
}

void CASWDLProcessRBLogEvent::processDevice(CSWNotification *event)
{
    int request = event->m_request;
    m_handler->begin(request);
    CSWString name;
    int device;
    int number;
    m_reader->readDevice(name, device, number, request);
    m_handler->onDevice(name, device, number, request);
}

void CASWDLProcessRBLogEvent::processModule(CSWNotification *event)
{
    CSWString name;
    CSWString device;
    CSWString version;
    CSWString state;
    int number;
    int request = event->m_request;
    m_handler->begin(request);
    m_reader->readModule(name, device, number, version, state, request);
    m_handler->onModule(name, device, number, version, state, request);
}

void CASWDLProcessRBLogEvent::processApplication(CSWNotification *event)
{
    int request = event->m_request;
    CSWString name;
    CSWString device;
    CSWString version;
    int number;
    m_handler->begin(request);
    m_reader->readApplication(name, device, number, version, request);
    m_handler->onApplication(name, device, number, version, request);
}

void CASWDLProcessRBLogEvent::processResult(CSWNotification *event)
{
    int request = event->m_request;
    CSWString name;
    CSWString device;
    int number;
    int result;
    m_handler->begin(request);
    m_reader->readResult(name, device, number, result, request);
    m_handler->onResult(name, device, number, result, request);
}

void CASWDLProcessRBLogEvent::processVersion(CSWNotification *event)
{
    int request = event->m_request;
    m_handler->begin(request);
    CSWString text(s_defaultVersion);
    int version = 0;
    scanText(text.from(1).c_str(), s_decimal, &version);
    m_handler->onVersion(version, request);
}

int CASWDLProcessRBLogEvent::onNetBlock(const int &block, const int &state)
{
    if (state == 2) {
        if (block == 0) {
            if ((!m_onOffReady || !m_subsystemReady) && !g_ignoreNetBlock) {
                m_connected = 0;
                m_handler->onDisconnected();
            }
        } else if (block == 1) {
            m_connected = 1;
            m_handler->onConnected();
        }
    }
}

void CASWDLProcessRBLogEvent::processBlock(CSWNotification *event)
{
    int request = event->m_request;
    m_handler->begin(request);
    CSWString name;
    CSWDataList data(60, 10);
    int device;
    int number;
    int size;
    int offset;
    int flags;
    m_reader->readBlock(name, device, number, size, offset, flags, data, request);
    m_handler->onBlock(name, device, number, size, offset, flags, data, request);
}

void CASWDLProcessRBLogEvent::dispatch(CSWNotification *event)
{
    switch (event->m_attribute) {
    case 2: onBlockEvent(event); break;
    case 4: onFileEvent(event); break;
    case 5: onDeviceEvent(event); break;
    case 16: onModuleEvent(event); break;
    case 32: onApplicationEvent(event); break;
    case 33: onResultEvent(event); break;
    case 34: onEvent34(event); break;
    case 35: onEvent35(event); break;
    case 36: onEvent36(event); break;
    case 48: onEvent48(event); break;
    case 49: onEvent49(event); break;
    case 50: onVersionEvent(event); break;
    case 256: onEvent256(event); break;
    case 272: onEvent272(event); break;
    case 512: onEvent512(event); break;
    case 3327: onEvent3327(event); break;
    }
}

void CASWDLProcessRBLogEvent::onNotification(CSWNotification *event)
{
    switch (event->m_kind) {
    case 0:
    case 1:
    case 2:
    case 6:
    case 8:
    case 16:
        dispatch(event);
        break;
    }
}
