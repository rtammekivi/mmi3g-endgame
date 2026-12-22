/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZTV14CTVHI01Manager=0x0994da64 _ZN18CTVHI01ManagerBaseC2EP15CTVHI01StubBaseP11CTVProperty=0x093a51cc _ZN18CTVHI01ManagerBaseD2Ev=0x093a521c _ZN16CMostEventClientC2Ev=0x080b44a4 _ZN16CMostEventClientD1Ev=0x080b43a4 _ZN16CMostEventClientD2Ev=0x080b43a4 _ZN14CTVHI01ManagerC1EP15CTVHI01StubBaseP11CTVProperty=0x08fa6ed4 _ZN14CTVHI01ManagerD0Ev=0x08fa6c60 _ZN14CTVHI01ManagerD1Ev=0x08fa6da4 _ZN13CTVHI01LogDevC1EiP16CMostEventClient=0x0902709c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CTuneAdapterC1EP15CTVHI01StubBaseP15CTVTuneToMethodP15CTVTuneUpMethodP17CTVTuneDownMethod=0x08fab1a8 _ZN19CProgramListAdapterC1EP15CTVHI01StubBaseP22CTVProgramListPropertyP17CTVStreamProperty=0x08faa828 _ZN15CFixModeAdapterC1EP15CTVHI01StubBaseP15CTVFlagProperty=0x08faa2c8 _ZN15CChannelAdapterC1EP15CTVHI01StubBaseP11CTVPropertyP23CTVTunedProgramProperty=0x08fa9c9c _ZN18CTVNormAreaAdapterC1EP15CTVHI01StubBaseP15CTVBytePropertyP17CTVStreamPropertyS5_=0x08fa97c0 _ZN14CSourceAdapterC1EP15CTVHI01StubBaseP21CTVSwitchSourceMethodP15CTVBytePropertyS5_S5_=0x08fa90d0 _ZN16CTerminalAdapterC1EP15CTVHI01StubBaseP23CTVTerminalModePropertyP15CTVBytePropertyP19CTVKeyPressPropertyP18CTVDDATurnPropertyS5_=0x08fa865c _ZN11CEpgAdapterC1EP15CTVHI01StubBaseP18CTVEpgModePropertyP15CTVBytePropertyP18CTVEpgListPropertyP21CTVEpgDetailsProperty=0x08fa7620 _ZN18CMemorylistAdapterC1EP15CTVHI01StubBaseP18CTVAutostoreMethod=0x08fa71ec _ZN17CTunerInfoAdapterC1EP15CTVHI01StubBaset=0x08fa703c */
#include "CTVHI01Manager.h"

extern const CHBTraceInfo traceInit __asm__("d_09d78008");
extern const CHBTraceInfo traceToDev __asm__("d_09d78110");
extern const CHBTraceInfo traceFromDev __asm__("d_09d7811c");
extern const char msgInitAdapters[] __asm__("s_0994dad4");
extern const char msgInitAdaptersNoLogDev[] __asm__("s_0994daf4");
extern const char msgGetFBlockID[] __asm__("s_0994db58");
extern const char msgGetFBlockIDNoLogDev[] __asm__("s_0994db78");
extern const char msgGetInstID[] __asm__("s_0994dbd8");
extern const char msgGetInstIDNoLogDev[] __asm__("s_0994dbf8");
extern const char fileName[] __asm__("s_0994dc54");
extern const char msgDestructor[] __asm__("s_0994dc68");
extern const char msgConstructor[] __asm__("s_0994dc88");
extern const char msgStaticNotifications[] __asm__("s_0995083c");
extern const char msgStaticNotificationsNoLogDev[] __asm__("s_09950878");
extern const char msgStaticNotificationsFailed[] __asm__("s_099508d0");
extern const char msgEpgNotifications[] __asm__("s_09950928");
extern const char msgEpgSetting[] __asm__("s_09950974");
extern const char msgEpgClearing[] __asm__("s_099509c0");
extern const char msgEpgNoLogDev[] __asm__("s_09950a10");
extern const char msgEpgModeOff[] __asm__("s_09950a68");
extern const char msgEpgModeInvalid[] __asm__("s_09950ac0");
extern const char msgEpgNoStub[] __asm__("s_09950b18");
extern const char msgEpgNoAdapter[] __asm__("s_09950b78");
extern const char msgProcessEvent[] __asm__("s_09950c94");
extern const char msgConnected[] __asm__("s_09950cd4");
extern const char msgDisconnected[] __asm__("s_09950d10");
extern const char msgProcessEventByFuncID[] __asm__("s_09950d40");
extern const char msgUnhandledEvent[] __asm__("s_09950d78");

enum {
    LogDevDigital = 0xca01,
    LogDevAnalog = 0x4201,
    NoFunction = 0xfff
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CTVLogDevRegistry {
public:
    static CTVLogDevRegistry *instance() __asm__("FUN_08182a38");
    void add(unsigned key, CTVHI01LogDev *logDev) __asm__("FUN_08066e68");
};

CTVHI01LogDev *createLogDev(int key, CMostEventClient *client, int unused) __asm__("FUN_08fa6bdc");

CTVHI01LogDev *createLogDev(int key, CMostEventClient *client, int unused)
{
    if (unused)
        hbAssertFailed(747, fileName);
    CTVLogDevRegistry *registry = CTVLogDevRegistry::instance();
    CTVHI01LogDev *logDev = new CTVHI01LogDev(key, client);
    registry->add(key, logDev);
    return logDev;
}

CTVHI01Manager::CTVHI01Manager(CTVHI01StubBase *stub, CTVProperty *tuner)
    : CTVHI01ManagerBase(stub, tuner)
    , m_digitalLogDev(createLogDev(LogDevDigital, this, 0))
    , m_analogLogDev(createLogDev(LogDevAnalog, this, 0))
    , m_logDev(0)
    , m_tune(0)
    , m_programList(0)
    , m_fixMode(0)
    , m_channel(0)
    , m_normArea(0)
    , m_source(0)
    , m_terminal(0)
    , m_epg(0)
    , m_memorylist(0)
    , m_tunerInfo(0)
{
    CHBTrace trace(&traceInit);
    trace.info(msgConstructor);
    m_digitalLogDev->connect();
    m_digitalLogDev->addListener(this);
    m_analogLogDev->connect();
    m_analogLogDev->addListener(this);
}

CTVHI01Manager::~CTVHI01Manager()
{
    CHBTrace trace(&traceInit);
    trace.info(msgDestructor);
    m_digitalLogDev->unregister(this);
    m_digitalLogDev->removeListener(this);
    m_analogLogDev->unregister(this);
    m_analogLogDev->removeListener(this);
    m_logDev = 0;
    delete m_tune;
    delete m_programList;
    delete m_fixMode;
    delete m_channel;
    delete m_normArea;
    delete m_source;
    delete m_terminal;
    delete m_epg;
    delete m_memorylist;
    delete m_tunerInfo;
}

void CTVHI01Manager::initAdapters()
{
    CHBTrace trace(&traceInit);
    trace.info(msgInitAdapters);
    if (m_logDev) {
        m_tune = new CTuneAdapter(m_stub, m_logDev->tuneTo(), m_logDev->tuneUp(), m_logDev->tuneDown());
        m_programList = new CProgramListAdapter(m_stub, m_logDev->programList(), m_logDev->ewsList());
        m_fixMode = new CFixModeAdapter(m_stub, m_logDev->fixMode());
        m_channel = new CChannelAdapter(m_stub, m_tuner, m_logDev->tunedProgram());
        m_normArea = new CTVNormAreaAdapter(m_stub, m_logDev->normArea(), m_logDev->normAreaSubList(), m_logDev->normList());
        m_source = new CSourceAdapter(m_stub, m_logDev->switchSource(), m_logDev->source(), m_logDev->audioFormat(), m_logDev->avNorm());
        m_terminal = new CTerminalAdapter(m_stub, m_logDev->terminalMode(), m_logDev->keyPanelStatus(), m_logDev->keyPress(), m_logDev->ddaTurn(), m_logDev->presetKeyPanel());
        m_epg = new CEpgAdapter(m_stub, m_logDev->epgMode(), m_logDev->epgProgress(), m_logDev->epgList(), m_logDev->epgDetails());
        m_memorylist = new CMemorylistAdapter(m_stub, m_logDev->autostore());
        m_tunerInfo = new CTunerInfoAdapter(m_stub, m_logDev->address());
    } else {
        trace.error(msgInitAdaptersNoLogDev);
    }
}

int CTVHI01Manager::getFBlockID()
{
    CHBTrace trace(&traceInit);
    unsigned char id = 0xff;
    trace.info(msgGetFBlockID);
    if (m_logDev)
        id = m_logDev->fblockId();
    else
        trace.error(msgGetFBlockIDNoLogDev);
    return id;
}

int CTVHI01Manager::getInstID()
{
    CHBTrace trace(&traceInit);
    unsigned char id = 1;
    trace.info(msgGetInstID);
    if (m_logDev)
        id = m_logDev->instanceId();
    else
        trace.error(msgGetInstIDNoLogDev);
    return id;
}

int CTVHI01Manager::doStaticNotifications(int setNotification)
{
    int result = 1;
    CHBTrace trace(&traceToDev);
    trace.info(msgStaticNotifications, setNotification);
    if (m_normArea)
        m_normArea->vf10();
    if (m_logDev) {
        if (setNotification) {
        int first = m_logDev->setNotifications(3078, 3076, 522, 3072);
        int second = m_logDev->setNotifications(3073, NoFunction, NoFunction, NoFunction);
        int third = m_logDev->setNotifications(3362, 3074, NoFunction, NoFunction);
        int fourth = m_logDev->setNotifications(3079, 3080, NoFunction, NoFunction);
        int fifth = m_logDev->setNotifications(3082, 3075, NoFunction, NoFunction);
        int sixth = m_logDev->setNotifications(3382, NoFunction, NoFunction, NoFunction);
        result = 0;
        if (first)
            if (second)
                if (third)
                    if (fourth)
                        if (fifth)
                            if (sixth)
                                result = 1;
        } else {
        result = m_logDev->clearAllNotifications();
        }
    } else {
        trace.error(msgStaticNotificationsNoLogDev);
    }
    if (!result)
        trace.info(msgStaticNotificationsFailed, setNotification);
    return result;
}

int CTVHI01Manager::handleDynamicNotificationsEpgAdapter(int setNotification)
{
    CHBTrace trace(&traceToDev);
    trace.info(msgEpgNotifications, setNotification);
    int result = 1;
    if (m_epg) {
        if (m_stub) {
            if (m_stub->epgModeStatus() == CTVHI01StubBase::AttributeValid) {
                if (m_stub->epgMode()) {
                    if (m_logDev) {
                        if (setNotification) {
                            trace.info(msgEpgSetting);
                            result = m_logDev->setNotifications(3083, 3084, NoFunction, NoFunction);
                        } else {
                            trace.info(msgEpgClearing);
                            result = m_logDev->clearNotifications(3083, 3084, NoFunction, NoFunction);
                        }
                    } else {
                        trace.error(msgEpgNoLogDev);
                        result = 0;
                    }
                } else {
                    trace.info(msgEpgModeOff);
                }
            } else {
                trace.error(msgEpgModeInvalid);
                result = 0;
            }
        } else {
            trace.error(msgEpgNoStub);
            result = 0;
        }
    } else {
        trace.error(msgEpgNoAdapter);
        result = 0;
    }
    return result;
}

void CTVHI01Manager::processEvent(CTVFuncEvent *event)
{
    CHBTrace trace(&traceFromDev);
    trace.info(msgProcessEvent, event->m_info.m_device, event->m_info.m_reason);
    switch (event->m_info.m_reason) {
    case CTVFuncEvent::Connected:
        trace.info(msgConnected, event->m_info.m_device);
        if (event->m_info.m_device >> 8 == LogDevDigital >> 8) {
            if (!m_logDev) {
                m_logDev = m_digitalLogDev;
                initAdapters();
            }
        } else if (event->m_info.m_device >> 8 == LogDevAnalog >> 8) {
            if (!m_logDev) {
                m_logDev = m_analogLogDev;
                initAdapters();
            }
        }
        deviceConnected();
        break;
    case CTVFuncEvent::Disconnected:
        trace.info(msgDisconnected);
        deviceDisconnected();
        break;
    default:
        processEventByFuncID(event);
        break;
    }
}

void CTVHI01Manager::processEventByFuncID(CTVFuncEvent *event)
{
    CHBTrace trace(&traceFromDev);
    trace.info(msgProcessEventByFuncID, event->m_info.m_functionId);
    switch (event->m_info.m_functionId) {
    case 514:
        if (m_tune)
            m_tune->processEventTuneUp(event);
        break;
    case 515:
        if (m_tune)
            m_tune->processEventTuneDown(event);
        break;
    case 522:
        if (m_source)
            m_source->processEventSource(event);
        break;
    case 523:
        if (m_source)
            m_source->processEventSwitchSource(event);
        break;
    case 3072:
        if (m_source)
            m_source->processEventAudioFormatTV(event);
        break;
    case 3073:
        if (m_fixMode)
            m_fixMode->processEventFixMode(event);
        break;
    case 3074:
        if (m_source)
            m_source->processEventAVNorm(event);
        break;
    case 3075:
        if (m_normArea)
            m_normArea->processEventTVNormAreaSubList(event);
        break;
    case 3076:
        if (m_programList)
            m_programList->processEventBrowserListHybridTV(event);
        break;
    case 3382:
        if (m_programList)
            m_programList->processEventEWSList(event);
        break;
    case 3077:
        if (m_tune)
            m_tune->processEventTuneTo(event);
        break;
    case 3078:
        if (m_channel)
            m_channel->processEventTunedProgramHybridTV(event);
        break;
    case 3079:
        if (m_terminal)
            m_terminal->processEventTVTerminalMode(event);
        break;
    case 3080:
        if (m_terminal)
            m_terminal->processEventTVKeyPanelStatus(event);
        break;
    case 3381:
        if (m_terminal)
            m_terminal->processEventTVPresetKeyPanelFBlock(event);
        break;
    case 3362:
        if (m_normArea)
            m_normArea->processEventTVNormArea(event);
        break;
    case 3363:
        if (m_normArea)
            m_normArea->processEventTVNormList(event);
        break;
    case 3082:
        if (m_epg)
            m_epg->processEventTVEpgMode(event);
        break;
    case 3083:
        if (m_epg)
            m_epg->processEventTVEpgProgress(event);
        break;
    case 3084:
        if (m_epg)
            m_epg->processEventTVEpgDataList(event);
        break;
    case 3085:
        if (m_epg)
            m_epg->processEventTVEpgDetailData(event);
        break;
    case 3081:
        if (m_memorylist)
            m_memorylist->processEventAutostore(event);
        break;
    case 3376:
        if (m_terminal)
            m_terminal->processEventTVKeyPress(event);
        break;
    case 3378:
        if (m_terminal)
            m_terminal->processEventTVDDATurn(event);
        break;
    default: {
        const CTVFuncInfo &info = event->m_info;
        int arrayPosition = info.m_arrayPosition;
        int recordPosition = info.m_recordPosition;
        trace.warning(msgUnhandledEvent, event->m_info.m_reason, event->m_info.m_functionId, arrayPosition, recordPosition);
        break;
    }
    }
}
