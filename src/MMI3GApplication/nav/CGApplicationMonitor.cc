/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZTV20CGApplicationMonitor=0x098575f0 _ZN20CGApplicationMonitorC1EP15CGDeviceScannerP24CHBNetworkMasterDiagStubP25CHBMOSTServiceAddressListP20CHBNetServiceWrapper=0x08de1c44 _ZN17CGAppMonSlaveListC1Ei=0x08de1c1c */
#include "CGApplicationMonitor.h"

extern const CHBTraceInfo traceErrorStorage __asm__("d_09d0fef0");
extern const CHBTraceInfo traceTrigger __asm__("d_09d0fefc");
extern const CHBTraceInfo traceRestart __asm__("d_09d0ff08");
extern const CHBTraceInfo traceInicMessage __asm__("d_09d0ff14");
extern const CHBTraceInfo traceRequest __asm__("d_09d0ff20");
extern const CHBTraceInfo traceTimer __asm__("d_09d0ff2c");
extern const char s_gotAnswer[] __asm__("s_09857604");
extern const char s_alreadyStored[] __asm__("s_09857640");
extern const char s_file[] __asm__("s_098576a4");
extern const char s_monitorNode[] __asm__("s_098576c0");
extern const char s_errorCandidate[] __asm__("s_09857718");
extern const char s_noDiagAddress[] __asm__("s_098577a0");
extern const char s_noDevice[] __asm__("s_09857824");
extern const char s_nextNode[] __asm__("s_09857894");
extern const char s_toWaitForProperty[] __asm__("s_098578d4");
extern const char s_toMonitoring2[] __asm__("s_0985792c");
extern const char s_toMonitoring1[] __asm__("s_09857984");
extern const char s_noMoreNodes[] __asm__("s_098579dc");
extern const char s_toIdle[] __asm__("s_09857a2c");
extern const char s_startDelay[] __asm__("s_09857a74");
extern const char s_waitTimeout[] __asm__("s_09857ab8");
extern const char s_propertyTimeout[] __asm__("s_09857af8");
extern const char s_cycleTime[] __asm__("s_09857b38");
extern const char s_toStartDelay[] __asm__("s_09857b78");
extern const char s_stillWaiting[] __asm__("s_09857bdc");
extern const char s_restartLater[] __asm__("s_09857c40");

enum {
    FBLOCK_NET_BLOCK = 0,
    FBLOCK_DIAGNOSTICS = 6,
    FUNCTION_NODE_ADDRESS = 0x300,
    OP_GET = 1,
    OP_STATUS = 12,
    OP_ERROR = 15,
    ERROR_FUNCTION_ID = 2,
    MAX_REQUESTS = 2,
    INVALID_DEVICE_ID = 0xffff,
    INVALID_DIAG_ADDRESS = 0xff,
    START_DELAY = 10000,
    CYCLE_TIME = 10000,
    WAIT_TIME = 1000,
    PROPERTY_TIMEOUT = 250
};

int CGAppMonSlaveOrder::compare(const CGAppMonSlave &a, const CGAppMonSlave &b) const
{
    return a.nodeAddress() > b.nodeAddress() ? -1 : a.nodeAddress() < b.nodeAddress();
}

CGApplicationMonitor::CGApplicationMonitor(CGDeviceScanner *scanner, CHBNetworkMasterDiagStub *diagnostics,
                                           CHBMOSTServiceAddressList *services,
                                           CHBNetServiceWrapper *const netService)
    : m_diagnostics(diagnostics), m_state(STATE_OFF), m_isEnabled(1), m_node(0), m_scanner(scanner),
      m_services(services), m_netService(netService), m_startDelay(this), m_wait(this), m_propertyTimeout(this),
      m_cycle(this), m_slaves(0)
{
}

static inline int hasSlaves(int count)
{
    if (count)
        return 1;
    return 0;
}

void CGApplicationMonitor::onInicMsg(const CHBMostChipMessage &message)
{
    CHBTrace trace(&traceInicMessage);
    if (message.fblockId == FBLOCK_NET_BLOCK && message.functionId() == FUNCTION_NODE_ADDRESS) {
        int count = m_slaves.count();
        int i = 0;
        if (hasSlaves(count)) {
        }
        int first = 0;
        if (first < count) {
            for (; i < count; i++) {
                if (m_slaves.at(i).nodeAddress() == m_scanner->positionAddress(message.deviceId())) {
                    CGAppMonSlave &slave = m_slaves.at(i);
                    if (slave.errorState() != CGAppMonSlave::ERROR_STORED) {
                        if (message.opType == OP_ERROR ||
                            (message.opType == OP_STATUS && message.data.m_size == 1 &&
                             *streamBytes(&message.data) == ERROR_FUNCTION_ID)) {
                            slave.setAnswered();
                            trace.info(s_gotAnswer, slave.nodeAddress());
                        }
                    } else {
                        trace.error(s_alreadyStored, slave.nodeAddress());
                    }
                    break;
                }
            }
        }
    }
}

int CGApplicationMonitor::nextNode()
{
    int result = -1;
    int first = m_node;
    int node = first;
    if (first < 0) {
        hbAssertFailed(302, s_file);
    } else if (m_slaves.count() > 0) {
        do {
            if (m_slaves.at(node).isAnswered() == 0 && m_slaves.at(node).requests() < MAX_REQUESTS) {
                result = node;
                break;
            }
            node++;
            if (node >= m_slaves.count())
                node = 0;
        } while (node != first);
    }
    return result;
}

void CGApplicationMonitor::sendApplicationMonitorRequest(int node)
{
    CHBTrace trace(&traceRequest);
    const unsigned short &nodeAddress = m_slaves.at(node).nodeAddress();
    trace.info(s_monitorNode, nodeAddress);
    m_netService->sendMessage(nodeAddress, FBLOCK_NET_BLOCK, nodeAddress, FUNCTION_NODE_ADDRESS, OP_GET, 0, 0);
}

void CGApplicationMonitor::resetAnsweredNodes()
{
    for (int i = 0; i < m_slaves.count(); i++) {
        CGAppMonSlave &slave = m_slaves.at(i);
        if (slave.isAnswered() == 1)
            slave.reset();
    }
    m_node = 0;
}

unsigned char CGApplicationMonitor::diagAddress(int position)
{
    unsigned char result = INVALID_DIAG_ADDRESS;
    for (int i = 0; i < m_services->count(); i++) {
        const CHBMOSTServiceAddress &address = m_services->at(i);
        if (address.deviceId() == position && address.fblock() == FBLOCK_DIAGNOSTICS) {
            result = address.instance();
            break;
        }
    }
    return result;
}

void CGApplicationMonitor::checkForErrorStorage()
{
    CHBTrace trace(&traceErrorStorage);
    for (int i = 0; i < m_slaves.count(); i++) {
        CGAppMonSlave &slave = m_slaves.at(i);
        if (slave.isAnswered() == 0 && slave.errorState() == CGAppMonSlave::ERROR_NONE) {
            int position = m_scanner->deviceId(slave.nodeAddress());
            if (position != INVALID_DEVICE_ID) {
                unsigned char address = diagAddress(position);
                if (address != INVALID_DIAG_ADDRESS) {
                    trace.info(s_errorCandidate, slave.nodeAddress(), address);
                    slave.startErrorStorage(address);
                } else {
                    trace.info(s_noDiagAddress, slave.nodeAddress());
                }
            } else {
                trace.info(s_noDevice, slave.nodeAddress());
            }
        }
    }
}

void CGApplicationMonitor::triggerMonitoring()
{
    CHBTrace trace(&traceTrigger);
    int node = nextNode();
    if (node != -1) {
        trace.info(s_nextNode, node);
        m_node = node;
        if (m_state != STATE_WAIT_FOR_PROPERTY) {
            sendApplicationMonitorRequest(node);
            m_slaves.at(m_node).countRequest();
            m_state = STATE_WAIT_FOR_PROPERTY;
            trace.info(s_toWaitForProperty);
            m_propertyTimeout.start(PROPERTY_TIMEOUT, 1);
        } else {
            if (m_slaves.at(node).requests() == 1) {
                m_state = STATE_WAIT_FOR_MONITORING2;
                trace.info(s_toMonitoring2);
                m_wait.start(WAIT_TIME, 1);
            } else {
                m_state = STATE_WAIT_FOR_MONITORING1;
                trace.info(s_toMonitoring1);
                m_wait.start(WAIT_TIME, 1);
            }
        }
    } else {
        trace.info(s_noMoreNodes);
        checkForErrorStorage();
        m_cycle.start(CYCLE_TIME, 1);
        resetAnsweredNodes();
        m_state = STATE_IDLE;
        trace.info(s_toIdle);
    }
}

void CGApplicationMonitor::processEvent(CHBTimerEvent &event)
{
    CHBTrace trace(&traceTimer);
    int timerId = event.m_timerId;
    if (m_startDelay.matches(timerId)) {
        trace.info(s_startDelay);
        triggerMonitoring();
    } else if (m_wait.matches(timerId)) {
        trace.info(s_waitTimeout);
        triggerMonitoring();
    } else if (m_propertyTimeout.matches(timerId)) {
        trace.info(s_propertyTimeout);
        triggerMonitoring();
    } else if (m_cycle.matches(timerId)) {
        trace.info(s_cycleTime);
        triggerMonitoring();
    }
}

void CGApplicationMonitor::restart(const CHBContextIdList &devices)
{
    CHBTrace trace(&traceRestart);
    m_slaves.reset();
    update(devices);
    m_node = 0;
    if (m_state == STATE_OFF) {
        m_startDelay.start(START_DELAY, 1);
        m_state = STATE_START_DELAY;
        trace.info(s_toStartDelay);
    } else if (m_state == STATE_START_DELAY) {
        trace.info(s_stillWaiting);
    } else {
        trace.info(s_restartLater);
    }
}
