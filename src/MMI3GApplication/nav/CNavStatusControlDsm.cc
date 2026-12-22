/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN8CNavTextC1EPKcii=0x081b0848 _ZN8CNavTextD1Ev=0x081b086c _ZN20CNavStatusControlDsmC1EP24CSNCNavStatusControlImpl=0x081f3e1c _ZN20CNavStatusControlDsmD1Ev=0x081f3d80 _ZN20CNavStatusControlDsmD0Ev=0x081f3cf4 _ZTV20CNavStatusControlDsm=0x09416530 _ZN18CNavStatusReceiverC2Ev=0x081f3df8 _ZN18CNavStatusReceiverD2Ev=0x081f3cc8 _ZN23CNavStatusTimerListenerC2Ev=0x0808581c _ZN23CNavStatusTimerListenerD2Ev=0x080857fc _ZN15CNavStatusTimerC1EP23CNavStatusTimerListener=0x08094968 _ZN15CNavStatusTimerD1Ev=0x08094ab4 _ZN15CNavOrderVectorC1Ei=0x08e469f4 _ZN15CNavOrderVectorD1Ev=0x08e46964 _ZdlPv=0x0807e414 _ZN17SNavMdbUpdateInfoC1Ev=0x081cbefe _ZN17SNavMdbUpdateInfoD1Ev=0x081cbf40 */
#include "CSNCNavStatusControlImpl.h"

extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76a6c");
extern const CHBTraceInfo traceFindDatabaseResource __asm__("d_09a76a78");
extern const char textVectorError[] __asm__("s_094165a8");
extern const char textUpdateInfoResult[] __asm__("s_094165cc");
extern const char textFindResult[] __asm__("s_094165f4");
extern const char textMdbError[] __asm__("s_09416624");
extern const char textUnknown[] __asm__("s_09416640");
extern const char textFindError[] __asm__("s_09416694");
extern const char textFindStored[] __asm__("s_094166c4");
extern unsigned short dsmThreadId __asm__("d_09a3299c");

int hbThreadId() __asm__("FUN_08083014");

enum {
    ACR_ERROR = -1,
    ACR_MDBUPDATEINFO_RESULT = 5500,
    ACR_MDBFINDDATABASERESOURCE = 5501,
    ACR_MDBFINDDATABASERESOURCE_RESULT = 5502
};

enum {
    MAX_ORDERS = 2,
    MAX_MESSAGES = 8,
    MAX_RESOURCES = 7,
    MAX_RESOURCE_DATA = 512,
    CHECK_INTERVAL = 5000,
    NO_THREAD = 32767
};

inline void writeResourceState(CNavDataBuffer &data, unsigned short flags, bool isValid, unsigned char state)
{
    data.writeShort(flags);
    data.writeByte(isValid);
    data.writeByte(state);
}

CNavStatusControlDsm::CNavStatusControlDsm(CSNCNavStatusControlImpl *impl)
    : m_auftragVector(MAX_ORDERS), m_impl(impl), m_timer(this)
{
    traceEnter();
    m_timer.start(CHECK_INTERVAL, -1);
    dsmThreadId = hbThreadId();
    startNotification();
    SNavMdbUpdateInfo info;
    m_impl->setMdbUpdateInfo(info);
}

CNavStatusControlDsm::~CNavStatusControlDsm()
{
    dsmThreadId = NO_THREAD;
    traceLeave();
    m_timer.stop();
}

void CNavStatusControlDsm::onTimer(const CNavTimerEvent &event)
{
    if (*event.m_timer == m_timer && statusRingSpeicherDsm.isReadOk()) {
        startNotification();
        readRing();
    }
}

void CNavStatusControlDsm::readMdbUpdateInfo(const SNavCoreMessage *message)
{
    const SMdbUpdateInfoResult *result = (const SMdbUpdateInfoResult *)message;
    SNavMdbUpdateInfo info;
    info.m_state = result->m_state;
    info.m_isActive = result->m_isActive != 0;
    info.m_progress = result->m_progress;
    m_impl->setMdbUpdateInfo(info);
}

void CNavStatusControlDsm::readMdbFindDatabaseResource(const SNavCoreMessage *message, const CHBMessageAddress &client)
{
    const SMdbFindResult *result = (const SMdbFindResult *)message;
    int count = result->m_count;
    if (count > MAX_RESOURCES)
        count = MAX_RESOURCES;
    CNavDataBuffer data(MAX_RESOURCE_DATA);
    data.writeCount(count);
    for (int i = 0; i < count; ++i) {
        const SMdbResource &resource = result->m_resources[i];
        data.writeByte(resource.m_kind);
        CNavText name(resource.m_name);
        data.writeText(name);
        CNavText path(resource.m_path);
        data.writeText(path);
        data.writeLong(resource.m_sizeHigh, resource.m_sizeLow);
        data.writeLong(resource.m_timeHigh, resource.m_timeLow);
        writeResourceState(data, resource.m_flags, resource.m_isValid != 0, resource.m_state);
    }
    m_impl->mdbFindDatabaseResourceResult(client, data);
}

void CNavStatusControlDsm::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int count = MAX_MESSAGES;
    while (statusRingSpeicherDsm.isReadOk() && count-- > 0) {
        int size = 0;
        const SNavCoreMessage *message = statusRingSpeicherDsm.peekData(&size, 0);
        if (message) {
            int auftragsnummer = message->m_auftragsnummer;
            int auftragstyp = message->m_auftragstyp;
            CHBMessageAddress client;
            if (auftragsnummer && !m_auftragVector.take(client, auftragsnummer))
                trace.info(textVectorError, auftragsnummer);
            switch (auftragstyp) {
            case ACR_MDBUPDATEINFO_RESULT:
                trace.info(textUpdateInfoResult);
                readMdbUpdateInfo(message);
                break;
            case ACR_MDBFINDDATABASERESOURCE_RESULT:
                trace.info(textFindResult);
                readMdbFindDatabaseResource(message, client);
                break;
            case ACR_ERROR:
                trace.info(textMdbError);
                readMdbError(message, client);
                break;
            default:
                trace.info(textUnknown, auftragstyp);
                break;
            }
            statusRingSpeicherDsm.readDone();
        }
    }
}

void CNavStatusControlDsm::requestMdbFindDatabaseResource(const CHBMessageAddress &client, const CHBString &pattern)
{
    CHBTrace trace(&traceFindDatabaseResource);
    SMdbRequest message;
    int auftragsnummer = statusRingSpeicherDsm.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_MDBFINDDATABASERESOURCE;
    copyNavText(message.m_find.m_pattern, pattern, sizeof(message.m_find.m_pattern));
    unsigned size = messageSize(&message, message.m_find);
    if (statusRingSpeicherDsm.storeData(&message, size)) {
        trace.info(textFindError);
    } else {
        trace.info(textFindStored, pattern.c_str());
        SNavOrder order(auftragsnummer, client);
        m_auftragVector.append(order);
    }
}
