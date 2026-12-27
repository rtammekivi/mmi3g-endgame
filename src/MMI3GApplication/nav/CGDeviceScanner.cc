/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN20CHBMostEventListenerC2Ev=0x08dd5990 _ZN15CGDeviceScannerC1EP18CHBMOSTInformationP24CHBNetworkMasterDiagStubP20CHBNetServiceWrapperP25CHBMOSTServiceBrokerProxy=0x08dde074 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN7CHBListI16CHBScannedDeviceEC1Ei=0x08ddbe20 _ZN7CHBListItEC1Ei=0x0806b5d4 _ZN20CGApplicationMonitorC1EP15CGDeviceScannerP24CHBNetworkMasterDiagStubP25CHBMOSTServiceAddressListP20CHBNetServiceWrapper=0x08de1c44 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN20CHBMostEventListenerD2Ev=0x08dd5160 _ZN15CGDeviceScannerD0Ev=0x08ddbcb4 _ZN15CGDeviceScannerD1Ev=0x08ddbd74 _ZTV15CGDeviceScanner=0x09854d44 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN7CHBListItEC1Ev=0x0806244c _ZN7CHBListItED1Ev=0x080624a4 _ZN7CHBListI16CHBScannedDeviceED1Ev=0x08ddbc80 _ZN18CHBMOSTServiceListC1Ei=0x080631a4 _ZN18CHBMOSTServiceListD1Ev=0x08063174 _ZN21CHBMOSTServiceAddressC1Eiiii=0x08063ac0 _ZN21CHBMOSTServiceAddressD1Ev=0x08063ade _ZN16CHBContextIdListC1Ei=0x08dd8d30 _ZN16CHBContextIdListD1Ev=0x08dd8d54 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 memset=0x0804b7cc */
#include "CGApplicationMonitor.h"

int hbThreadId() __asm__("FUN_08083014");
int hbMostInstanceId() __asm__("FUN_092176e8");
int hbMostRole() __asm__("FUN_092176d8");
CHBString &toString(const CHBMessageStream &stream, CHBString &text) __asm__("FUN_0807d6fc");

extern const unsigned short anyContext __asm__("d_09854d70");
extern const CHBTraceInfo traceCommand __asm__("d_09d0fda0");
extern const CHBTraceInfo traceInvalid __asm__("d_09d0fdac");
extern const CHBTraceInfo traceRegister __asm__("d_09d0fdc4");
extern const CHBTraceInfo traceScanFinished __asm__("d_09d0fdd0");
extern const CHBTraceInfo traceConflict __asm__("d_09d0fdf4");
extern const CHBTraceInfo traceScanner __asm__("d_09d0fe00");
extern const CHBTraceInfo traceStartScan __asm__("d_09d0fe0c");
extern const CHBTraceInfo traceStatus __asm__("d_09d0fddc");
extern const char s_file[] __asm__("s_09854d74");
extern const char s_rescanTimeout[] __asm__("s_09854eb4");
extern const char s_registryChanged[] __asm__("s_09854f18");
extern const char s_allocLength[] __asm__("s_09854f34");
extern const char s_allocError[] __asm__("s_09854f60");
extern const char s_allocChanged[] __asm__("s_09854fe0");
extern const char s_deviceRemoved[] __asm__("s_09855010");
extern const char s_validationTimeout[] __asm__("s_09855044");
extern const char s_startScan[] __asm__("s_09855098");
extern const char s_ignoredAnswer[] __asm__("s_098550b8");
extern const char s_exclude[] __asm__("s_098550d8");
extern const char s_startRescan[] __asm__("s_0985512c");
extern const char s_ownConflict[] __asm__("s_09855160");
extern const char s_monitorRestart[] __asm__("s_09855204");
extern const char s_conflictDelay[] __asm__("s_09855248");
extern const char s_conflictDifferent[] __asm__("s_09855274");
extern const char s_conflict[] __asm__("s_098552b0");
extern const char s_triggerNotOk[] __asm__("s_098552ec");
extern const char s_invalidCommand[] __asm__("s_0985532c");
extern const char s_invalidLength[] __asm__("s_09855364");
extern const char s_invalidOpType[] __asm__("s_09855398");
extern const char s_mprChanged[] __asm__("s_098553cc");
extern const char s_leaveFakeMode[] __asm__("s_098553e0");
extern const char s_waitAfterNce[] __asm__("s_09855404");
extern const char s_unexpectedMpr[] __asm__("s_09855440");
extern const char s_netOn[] __asm__("s_098554cc");
extern const char s_boundary[] __asm__("s_098554dc");
extern const char s_stateOn[] __asm__("s_098554fc");
extern const char s_restartMonitoring[] __asm__("s_09855514");
extern const char s_updateMonitoring[] __asm__("s_0985553c");
extern const char s_deferredResolved[] __asm__("s_09855570");
extern const char s_registerDevice[] __asm__("s_098555bc");
extern const char s_statusIgnored[] __asm__("s_09855620");
extern const char s_fblockIdStatus[] __asm__("s_0985567c");
extern const char s_keyIgnored[] __asm__("s_098556b0");
extern const char s_instanceIgnored[] __asm__("s_098556e0");
extern const char s_deviceIgnored[] __asm__("s_09855728");
extern const char s_unhandledOpType[] __asm__("s_09855788");
extern const char s_messageIgnored[] __asm__("s_09855808");

enum {
    FBLOCK_NET_BLOCK = 1,
    OP_GET = 1,
    OP_STATUS = 12,
    OWN_DEVICE_ID = 0x100,
    POSITION_BASE = 0x400,
    FIRST_FBLOCK_KEY = 0x300,
    INVALID_DEVICE_ID = 0xffff,
    ALLOCATION_FREE = 'p'
};

enum { EVENT_SERVICE_BROKER = 0x202 };

enum {
    STATUS_DEFERRED_RESOLVED = 0x80000002,
    STATUS_INSTANCE_CHANGED = 0xc0000001,
    STATUS_REGISTRY_CHANGED = 0xc0000003
};

enum {
    EVENT_NET_NOT_READY = 1,
    EVENT_NET_ON = 4,
    EVENT_NET_OFF = 5,
    EVENT_MPR = 9,
    EVENT_ALLOCATION = 17
};

enum {
    CONFIG_NOT_OK,
    CONFIG_OK,
    CONFIG_INVALID,
    CONFIG_NEW
};

enum {
    RESCAN_INTERVAL = 650,
    RESCAN_INTERVAL_SLOW = 10500,
    CONFLICT_DELAY = 150,
    SCAN_DELAY_FIRST = 100,
    SCAN_DELAY = 200
};

void CGDeviceScanner::startTimers(int isRequested)
{
    switch (m_state) {
    case STATE_VALIDATING:
    case STATE_COMPLETE:
        if (isRequested == 1) {
            m_rescans++;
            if (m_rescans + 1 >= MAX_RESCANS)
                m_rescanInterval = RESCAN_INTERVAL_SLOW;
            m_rescanTimer.start(m_rescanInterval, 1);
        }
        break;
    }
    if (m_isScanStarted == 1) {
        m_isScanStarted = 0;
        m_validationTimer.start(m_information->transceiver()->scanTimeout(), 1);
    }
}

void CGDeviceScanner::setConfigurationOk()
{
    m_isConfigurationOk = 1;
    m_broker->changeCommunicationState(anyContext, 1);
    if (m_nodeCount != 1)
        m_netService->setRegistryValid(1);
}

CGDeviceScanner::~CGDeviceScanner()
{
    delete m_monitor;
}

void CGDeviceScanner::resetDevices(int isAll)
{
    for (int i = 0; i < MAX_POSITIONS; i++) {
        m_devices[i].requests = 0;
        if (isAll == 1) {
            m_devices[i].conflicts = 0;
            m_devices[i].deviceId = 0;
        } else if (m_devices[i].conflicts < MAX_CONFLICTS) {
            m_devices[i].deviceId = 0;
        }
        if (i == 0)
            m_devices[0].deviceId = OWN_DEVICE_ID;
    }
}

void CGDeviceScanner::requestDevices()
{
    int isRequested = 0;
    for (int i = 1; i < m_nodeCount; i++) {
        if (m_devices[i].deviceId == 0 || (m_devices[i].requests == 0 && m_devices[i].conflicts < MAX_CONFLICTS)) {
            m_netService->sendMessage(POSITION_BASE + i, FBLOCK_NET_BLOCK, i, 0, OP_GET, 0, 0);
            m_devices[i].requests++;
            isRequested = 1;
        }
    }
    startTimers(isRequested);
}

void CGDeviceScanner::onRescanTimeout()
{
    CHBTrace trace(&traceScanner);
    switch (m_state) {
    case STATE_VALIDATING:
    case STATE_COMPLETE:
        trace.info(s_rescanTimeout);
        m_diagnostics->updateRescan();
        requestDevices();
        break;
    }
}

unsigned short CGDeviceScanner::deviceId(int index) const
{
    unsigned char position = index;
    unsigned short deviceId = INVALID_DEVICE_ID;
    if (position >= m_devices.count())
        hbAssertFailed(1465, s_file);
    else
        deviceId = m_devices[position].deviceId;
    return deviceId;
}

unsigned short CGDeviceScanner::positionAddress(unsigned short deviceId) const
{
    unsigned short address = INVALID_DEVICE_ID;
    for (int i = 0; i < m_devices.count(); i++) {
        if (m_devices[i].deviceId == deviceId)
            address = POSITION_BASE + i;
    }
    return address;
}

void CGDeviceScanner::registryChanged(int isValid, const CHBMOSTServiceAddressList &added,
                                      const CHBMOSTServiceAddressList &removed)
{
    CHBTrace trace(&traceScanner);
    if (isValid == 0)
        trace.info(s_registryChanged, 0);
        CHBMOSTServiceAddress address(0x7fff, static_cast<unsigned short>(hbMostInstanceId() | 0x200), 0, 1);
    if (m_isConfigurationOk == 0) {
        if (isValid == 1) {
            m_isRegistryValid = 1;
            if (hbMostRole() == 1 && m_state == STATE_COMPLETE)
                allocateChannels();
            if (m_isAllocationPending == 0) {
                sendConfiguration(CONFIG_OK, added);
                m_isRegistryValid = 0;
            }
        }
    } else {
        if (removed.count() > 0)
            sendConfiguration(CONFIG_INVALID, removed);
        if (added.count() > 0)
            sendConfiguration(CONFIG_NEW, added);
        if (removed.count() == 0 && added.count() == 0) {
            int isEmptyRegistry = m_isRegistryEmpty == 1 && isValid == 1;
            if (isEmptyRegistry)
                sendConfiguration(CONFIG_NEW, added);
        }
    }
}

void CGDeviceScanner::onAllocTableResult(const CHBMessageStream &data)
{
    CHBTrace trace(&traceScanner);
    if (m_isAllocationPending == 1) {
        m_isAllocationPending = 0;
        const unsigned char *bytes = streamBytes(&data);
        trace.info(s_allocLength, bytes[1]);
        unsigned char i = 2;
        int isFree = 1;
        while (i < static_cast<unsigned>(data.m_size)) {
            if (bytes[i] != ALLOCATION_FREE) {
                isFree = 0;
                break;
            }
            i++;
        }
        if (!isFree) {
            trace.error(s_allocError, i - 2);
            m_netService->reportInternalError(1);
        } else {
            CHBMOSTServiceList services(0);
            if (m_isRegistryValid == 1)
                sendConfiguration(CONFIG_OK, services);
            else
                trace.info(s_allocChanged);
        }
    }
}

void CGDeviceScanner::deviceScanFinished()
{
    unsigned short i = 0;
    CHBTrace trace(&traceScanFinished);
    for (; i < m_deviceIds.count(); i++) {
        unsigned char position = 1;
        while (position < m_nodeCount) {
            if (m_deviceIds[i] == m_devices[position].deviceId)
                break;
            position++;
        }
        if (position == m_nodeCount) {
            trace.info(s_deviceRemoved, m_deviceIds[i]);
            CHBList<unsigned short> fblockKeys;
            const unsigned short &deviceId = m_deviceIds[i];
            m_broker->replaceServices(fblockKeys, hbThreadId(), deviceId, 0);
            m_deviceIds.remove(i, i);
            i--;
        }
    }
    m_isInvalid = 0;
    m_broker->requestAddressMap(m_information->addresses());
}

void CGDeviceScanner::onValidationTimeout()
{
    CHBTrace trace(&traceScanner);
    if (m_state == STATE_ON) {
        trace.info(s_validationTimeout);
        m_state = STATE_VALIDATING;
        m_isTimerPending = 1;
        deviceScanFinished();
    }
}

void CGDeviceScanner::startScan()
{
    CHBTrace trace(&traceStartScan);
    trace.info(s_startScan, m_nodeCount);
    m_isScanStarted = 1;
    if (m_nodeCount > 1) {
        requestDevices();
        m_scanDelay = SCAN_DELAY;
    } else {
        startValidation();
    }
}

static inline int isExcluded(unsigned short type, unsigned short id)
{
    return type == 15 || id == 0 || (id >= 0xffd && id <= 0xfff) || (id >= 0x300 && id <= 0x4ff);
}

void CGDeviceScanner::onAnswerFromIgnoredDevice(const CHBMostChipMessage &message)
{
    CHBTrace trace(&traceScanner);
    trace.info(s_ignoredAnswer);
    if (isRescanPossible()) {
        int deviceId = message.deviceId();
        if (deviceId != OWN_DEVICE_ID && message.instance() != 0) {
            if (deviceId != m_devices[message.instance()].deviceId) {
                unsigned conflicts = m_devices[message.instance()].conflicts;
                unsigned short id = message.deviceId() & 0xfff;
                unsigned short type = (message.deviceId() & 0xf000) >> 12;
                resetDevices(1);
                if (isExcluded(type, id)) {
                    trace.info(s_exclude, message.deviceId());
                    m_devices[message.instance()].deviceId = message.deviceId();
                    m_devices[message.instance()].conflicts = conflicts;
                }
                trace.info(s_startRescan);
                m_state = STATE_ON;
                startScan();
            }
        } else {
            trace.info(s_ownConflict);
        }
    }
}

void CGDeviceScanner::setDeviceConfigurationInvalid()
{
    CHBTrace trace(&traceInvalid);
    m_isInvalid = 1;
    m_isConfigurationOk = 0;
    m_isRegistryValid = 0;
    m_deviceIds.resize(0, 0);
    m_netService->setRegistryValid(0);
    m_broker->changeCommunicationState(anyContext, 0);
    m_broker->deregisterAll(anyContext);
    m_information->dispatcher()->removeAll();
    if (m_monitor != 0) {
        m_monitor->stop();
        if (m_nodeCount > 1) {
            trace.info(s_monitorRestart);
            m_isMonitorRestart = 1;
        }
    }
}

void CGDeviceScanner::onConflictDelayTimeout()
{
    CHBTrace trace(&traceConflict);
    CHBMOSTServiceList services(0);
    if (m_state == STATE_WAITFORCONFLICT) {
        trace.info(s_conflictDelay);
        m_state = STATE_CONFLICT;
        m_conflictTimer.start(CONFLICT_DELAY, 1);
        sendConfiguration(CONFIG_NOT_OK, services);
        resetDevices(0);
        setDeviceConfigurationInvalid();
    }
}

void CGDeviceScanner::onConflict(int conflict)
{
    CHBTrace trace(&traceConflict);
    CHBMOSTServiceList services(0);
    if (isConflictPossible()) {
        stopTimers();
        if (conflict == CONFLICT_DIFFERENT) {
            trace.info(s_conflictDifferent);
            m_state = STATE_WAITFORCONFLICT;
            m_conflictDelayTimer.start(CONFLICT_DELAY, 1);
        } else {
            trace.info(s_conflict);
            m_state = STATE_CONFLICT;
            m_conflictTimer.start(CONFLICT_DELAY, 1);
            sendConfiguration(CONFIG_NOT_OK, services);
            resetDevices(0);
            setDeviceConfigurationInvalid();
        }
    }
}

void CGDeviceScanner::processInternalMostCommand(const CHBMostChipMessage &message)
{
    CHBTrace trace(&traceCommand);
    const unsigned char *bytes = streamBytes(&message.data);
    if (message.opType == 0) {
        if (message.dataLength() == 2) {
            if ((bytes[1] | bytes[0] << 8) == 1) {
                trace.warning(s_triggerNotOk);
                triggerConfigurationNotOk();
            } else {
                trace.info(s_invalidCommand);
            }
        } else {
            trace.info(s_invalidLength);
        }
    } else {
        trace.info(s_invalidOpType);
    }
}

void CGDeviceScanner::onMprChanged(unsigned char count, unsigned char)
{
    CHBTrace trace(&traceScanner);
    trace.info(s_mprChanged, count);
    if (m_state != STATE_OFF) {
        m_rescans = 0;
        m_rescanInterval = RESCAN_INTERVAL;
        stopTimers();
        m_isMonitorRestart = 0;
        int isLeavingFakeMode = m_nodeCount <= 1 && count > 1;
        if (isLeavingFakeMode) {
            trace.info(s_leaveFakeMode);
            if (m_mode == 1)
                m_mode = 0;
            setDeviceConfigurationInvalid();
        }
        m_nodeCount = count;
        if (count > 1)
            m_isMonitorRestart = 1;
        resetDevices(1);
        m_isAllocationChanged = 1;
        m_state = STATE_WAIT_AFTER_NCE;
        trace.info(s_waitAfterNce, m_scanDelay);
        m_scanTimer.start(m_scanDelay, 1);
    } else {
        trace.warning(s_unexpectedMpr);
    }
}

void CGDeviceScanner::onNetOn(const unsigned char *data)
{
    CHBTrace trace(&traceScanner);
    trace.info(s_netOn);
    if (data == 0) {
        hbAssertFailed(936, s_file);
    } else {
        m_boundary = data[2];
        trace.info(s_boundary, m_boundary);
    }
    if (m_state == STATE_OFF) {
        trace.info(s_stateOn);
        m_state = STATE_ON;
        resetDevices(1);
        setDeviceConfigurationInvalid();
    }
}

void CGDeviceScanner::processEvent(const CHBMostChipEvent &event)
{
    const unsigned char *data = streamBytes(&event.data);
    switch (event.type) {
    case EVENT_NET_ON:
        onNetOn(data);
        break;
    case EVENT_NET_NOT_READY:
    case EVENT_NET_OFF:
        onNetworkNotReady();
        break;
    case EVENT_MPR:
        onMprChanged(data[0], data[1]);
        break;
    case EVENT_ALLOCATION:
        onAllocTableResult(event.data);
        break;
    }
}

void CGDeviceScanner::collectDevices(CHBContextIdList &devices)
{
    CHBMOSTServiceAddressList &services = m_broker->pending();
    CHBContextIdList deviceIds(0);
    int i;
    for (i = 0; i < services.count(); i++) {
        unsigned short deviceId = services.at(i).deviceId();
        if (deviceId != 0)
            deviceIds.insert(deviceId);
    }
    for (i = 0; i < deviceIds.count(); i++) {
        for (int j = 0; j < m_devices.count(); j++) {
            unsigned deviceId = deviceIds.idAt(i);
            if (deviceId == m_devices[j].deviceId)
                devices.insert(POSITION_BASE + j);
        }
    }
}

void CGDeviceScanner::processEvent(const CHBServiceStatusEvent &event)
{
    CHBTrace trace(&traceStatus);
    const int &status = event.status;
    if (event.type == EVENT_SERVICE_BROKER) {
        if (status == STATUS_REGISTRY_CHANGED) {
            const CHBRegistryChange &change = m_broker->registryChange();
            registryChanged(change.isValid, change.added, change.removed);
            if (m_monitor && m_information->isMonitored() == 1) {
                CHBContextIdList devices(0);
                if (m_isMonitorRestart == 1) {
                    trace.info(s_restartMonitoring);
                    collectDevices(devices);
                    m_monitor->restart(devices);
                    m_isMonitorRestart = 0;
                } else {
                    trace.info(s_updateMonitoring);
                    collectDevices(devices);
                    m_monitor->update(devices);
                }
            }
        } else if (status == STATUS_INSTANCE_CHANGED) {
            const CHBInstanceChange &change = m_broker->instanceChange();
            if (hbThreadId() == change.address.contextId())
                m_netService->changeFBlockRequest(change.address, change.instanceId);
        }
    }
    if (status == STATUS_DEFERRED_RESOLVED && m_state == STATE_VALIDATING) {
        trace.info(s_deferredResolved);
        m_state = STATE_COMPLETE;
    }
}

void CGDeviceScanner::registerDevice(unsigned short deviceId, unsigned char instanceId,
                                     const CHBList<unsigned short> &fblockKeys, unsigned short error)
{
    int isComplete = 1;
    CHBTrace trace(&traceRegister);
    if (indexOf(m_deviceIds, deviceId) == -1)
        m_deviceIds.append(deviceId);
    for (unsigned i = 1; i < m_nodeCount; i++) {
        if ((m_devices[i].deviceId == 0 && m_devices[i].conflicts < MAX_CONFLICTS) || m_devices[i].requests == 0) {
            isComplete = 0;
            break;
        }
    }
    if (error == 0) {
        trace.info(s_registerDevice, deviceId, instanceId);
        m_broker->replaceServices(fblockKeys, hbThreadId(), deviceId, m_isInvalid);
    }
    if (isComplete == 1)
        startValidation();
}

void CGDeviceScanner::onFBlockIDStatus(const CHBMostChipMessage &message, const CHBMessageStream &data)
{
    CHBTrace trace(&traceScanner);
    if (m_devices[message.instanceId].requests == 0 && m_isConfigurationOk == 0) {
        trace.warning(s_statusIgnored, message.deviceId(), message.instanceId);
    } else {
        const unsigned char *bytes = streamBytes(&data);
        unsigned i = 0;
        CHBString text;
        toString(data, text);
        trace.info(s_fblockIdStatus, message.deviceId(), message.instanceId, text.c_str());
        CHBList<unsigned short> fblockKeys;
        for (; i < message.dataLength(); i += 2) {
            unsigned short key = bytes[i] << 8 | bytes[i + 1];
            if (key >= FIRST_FBLOCK_KEY)
                fblockKeys.append(key);
            else
                trace.warning(s_keyIgnored, key);
        }
        registerDevice(message.deviceId(), message.instanceId, fblockKeys, 0);
    }
}

void CGDeviceScanner::onNetBlockMsg(const CHBMostChipMessage &message)
{
    CHBTrace trace(&traceScanner);
    const CHBMessageStream &data = message.data;
    if (isNetworkOn()) {
        if (message.functionId() == 0 && message.opType == OP_STATUS) {
            if (m_devices[message.instanceId].conflicts < MAX_CONFLICTS) {
                int conflict = checkForConflict(message);
                m_devices[message.instanceId].deviceId = message.deviceId();
                if (conflict != CONFLICT_NONE)
                    onConflict(conflict);
                else if (message.instanceId != 0 && m_nodeCount > message.instanceId)
                    onFBlockIDStatus(message, data);
                else
                    trace.info(s_instanceIgnored, message.deviceId(), message.instanceId, m_nodeCount);
            } else {
                trace.info(s_deviceIgnored, message.deviceId(), message.instanceId);
                onAnswerFromIgnoredDevice(message);
            }
        } else {
            trace.info(s_unhandledOpType, message.deviceId(), message.instanceId, message.opType);
        }
    } else {
        trace.info(s_messageIgnored, message.deviceId(), message.instanceId, message.opType);
    }
}

void CGDeviceScanner::createDevices()
{
    for (int i = 0; i < MAX_POSITIONS; i++)
        m_devices.append(CHBScannedDevice());
}

extern const char s_created[] __asm__("s_09855864");
extern const CHBTraceInfo traceCreate __asm__("d_09d0fe18");
void registerListener(CHBMostEventListener *listener) __asm__("FUN_08dd495c");

CGDeviceScanner::CGDeviceScanner(CHBMOSTInformation *information, CHBNetworkMasterDiagStub *diagnostics,
                                 CHBNetServiceWrapper *const netService, CHBMOSTServiceBrokerProxy *broker)
    : m_broker(broker), m_rescanInterval(RESCAN_INTERVAL), m_isTimerPending(0),
      m_scanDelay(information->transceiver()->scanDelay()), m_rescans(0), m_isScanStarted(0),
      m_mode(information->transceiver()->mode()), m_isConfigurationOk(0), m_isInvalid(1), m_68(0),
      m_isAllocationPending(0), m_nodeCount(1), m_information(information),
      m_diagnostics(diagnostics), m_netService(netService), m_rescanTimer(this), m_validationTimer(this),
      m_conflictTimer(this), m_conflictDelayTimer(this), m_scanTimer(this), m_devices(MAX_POSITIONS), m_deviceIds(64),
      m_isRegistryValid(0), m_isRegistryEmpty(0), m_boundary(0), m_monitor(0), m_isMonitorRestart(0),
      m_isAllocationChanged(0)
{
    CHBTrace trace(&traceCreate);
    createDevices();
    resetDevices(1);
    trace.info(s_created);
    m_state = STATE_OFF;
    registerListener(static_cast<CHBMostEventListener *>(this));
    if (m_information->transceiver()->isMonitoringEnabled() == 1)
        m_monitor = new CGApplicationMonitor(this, m_diagnostics, &m_broker->pending(), netService);
}
