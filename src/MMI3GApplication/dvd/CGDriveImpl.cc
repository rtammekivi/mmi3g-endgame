/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CGDriveImplC1Ei=0x083c96f8 _ZN12CGMappingKeyC1Ev=0x083ccfe4 _ZN13CGDriveDevFSMC1EP17CGDriveFsmHandler=0x083cb458 _ZN14CGMappingTableC1Ev=0x083cd7b0 _ZN15CDriveStateInfoC1Ev=0x08f6f8b4 _ZN15CDriveStateInfoD1Ev=0x08f6f8d8 _ZN16CDriveLoaderInfoC1Ev=0x08f6fa48 _ZN16CDriveLoaderInfoD1Ev=0x08f6fa14 _ZN17CGDriveFsmHandlerC1EP11CGDriveImpl=0x083cc458 _ZN19CGDriveControlProxyC1EP11CGDriveImplRK9CHBString=0x083cd880 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CGDriveIfC1EP11CGDriveImpl=0x083ca904 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV11CGDriveImpl=0x094f5b50 */
#include "CGDriveImpl.h"

extern const char s_name[] __asm__("s_094f5b74");
extern const char s_outOfRange[] __asm__("s_094f5b88");
extern const char s_slotForCommand[] __asm__("s_094f5bd0");
extern const char s_mapping[] __asm__("s_094f5bec");
extern const char s_newMapping[] __asm__("s_094f5c34");
extern const char s_usedMapping[] __asm__("s_094f5c54");

extern const CHBTraceInfo traceSlot __asm__("d_09cd9e30");
extern const CHBTraceInfo traceCommand __asm__("d_09cd9e3c");
extern const CHBTraceInfo traceMapping __asm__("d_09cd9e48");
extern const CHBTraceInfo traceLoader __asm__("d_09cd9e54");

extern const int noSlot __asm__("d_094f5b60");

CGDriveImpl::CGDriveImpl(int id)
    : m_id(id), m_interface(this), m_proxy(this, CHBString(s_name)), m_handler(this), m_fsm(&m_handler),
      m_pickupState(0), m_command(0), m_requestedSlot(CurrentSlot), m_loadToPickup(1), m_allowInsert(1),
      m_discStatus(0), m_numberOfSlots(0), m_request(0), m_error(2), m_loaderInfoReceived(0), m_mechanicalStatus(0),
      m_mappingState(0), m_commandState(0), m_retries(3), m_doorStatus(0), m_doorOpened(0)
{
    m_fsm.initialize();
}

void CGDriveImpl::reset()
{
    m_pickupState = 0;
    m_command = 0;
    m_requestedSlot = CurrentSlot;
    m_loadToPickup = 1;
    m_allowInsert = 1;
    CDriveLoaderInfo info;
    m_loaderInfo = info;
    m_discStatus = 0;
    m_numberOfSlots = 0;
    m_request = 0;
    m_error = 2;
    m_loaderInfoReceived = 0;
    m_mechanicalStatus = 0;
    m_mappingState = 0;
    m_commandState = 0;
    m_retries = 3;
    m_doorStatus = 0;
    m_doorOpened = 0;
}

int CGDriveImpl::filterMappingState(int current, int next)
{
    if (isEqual(current, 4) & isEqual(next, 6))
        return current;
    if (isEqual(current, 8) & isEqual(next, 6))
        return current;
    if (next == 8 && m_interface.m_pickupSlot == m_loaderInfo.m_slot)
        return current;
    if (isEqual(current, 6) & isEqual(next, 5))
        return current;
    if (!next)
        return current;
    return next;
}

int CGDriveImpl::isSlotValid(int slot)
{
    CHBTrace trace(&traceSlot);
    CDriveStateInfo state;
    const CDriveSlotList &slots = m_loaderInfo.slots();
    state = m_interface.driveState();
    if (slot >= slots.count() || slot < 0) {
        if (slot == -1) {
            if (state.m_state != 2) {
                m_fsm.rcvdReinitialization();
                if (m_commandState)
                    m_fsm.driveCmd(m_requestedSlot);
            } else {
                updateSlotInformation(slots);
            }
        } else {
            trace.warning(s_outOfRange, slot, m_numberOfSlots, slots.count());
        }
        return 0;
    }
    m_fsm.validSlot();
    return 1;
}

void CGDriveImpl::dispatchDiagnosticInfo(const int &temperatureStatus, int temperature, const int &errorCode)
{
    CDriveStateInfo info;
    info.m_state = 0;
    if (errorCode) {
        switch (errorCode) {
        case 1:
            info.m_state = 10;
            break;
        case 2:
            info.m_state = 11;
            break;
        case 3:
            info.m_state = 12;
            break;
        case 4:
            info.m_state = 7;
            break;
        case 5:
            info.m_state = 8;
            break;
        case 6:
            info.m_state = 3;
            break;
        case 7:
            info.m_state = 4;
            break;
        }
    } else {
        switch (temperatureStatus) {
        case 0:
        case 1:
            info.m_state = 1;
            break;
        case 2:
            info.m_state = 4;
            break;
        case 3:
            info.m_state = 5;
            break;
        case 4:
            info.m_state = 6;
            break;
        }
    }
    info.m_temperature = temperature;
    m_interface.updateDriveState(info);
    m_fsm.diagnosticInfo(temperatureStatus, errorCode);
}

void CGDriveImpl::dispatchDriveCmd(const int &command, const int &reason, const int &slot, const int &loadToPickup,
                                   const int &allowInsert)
{
    CHBTrace trace(&traceCommand);
    m_command = command;
    m_commandState = 1;
    if (slot == CurrentSlot) {
        if (m_loaderInfoReceived)
            m_requestedSlot = m_loaderInfo.slot();
        else
            m_requestedSlot = CurrentSlot;
    } else {
        m_requestedSlot = slot;
    }
    int valid = m_requestedSlot >= 0 && m_requestedSlot < m_numberOfSlots;
    trace.info(s_slotForCommand, m_requestedSlot);
    switch (m_command) {
    case Abort:
        m_commandState = 0;
        if (m_error == 2) {
            m_error = 0;
            m_interface.notifyAbort(m_error);
            m_fsm.reset();
            break;
        }
        switch (m_pickupState) {
        case 1:
        case 9:
            m_error = 4;
            m_interface.notifyAbort(m_error);
            break;
        case 6:
            m_error = 0;
            m_interface.notifyAbort(m_error);
            m_allowInsert = 0;
            m_handler.retract(0);
            break;
        case 3:
        case 8:
            m_error = 0;
            m_interface.notifyAbort(m_error);
            m_command = Insert;
            m_loadToPickup = 0;
            m_commandState = 1;
            m_fsm.driveCmd(m_requestedSlot);
            break;
        case 5:
            m_error = 0;
            m_interface.notifyAbort(m_error);
            break;
        default:
            m_error = 4;
            m_interface.notifyAbort(m_error);
            break;
        }
        break;
    case Insert:
        m_loadToPickup = loadToPickup;
        m_allowInsert = 1;
        if (m_error == 2) {
            if (reason)
                m_interface.notifyInsert(m_error);
            break;
        }
        if (!valid)
            m_error = 8;
        else if (m_loaderInfo.slots()[m_requestedSlot] == 1 && (isDifferent(m_pickupState, 3) & isDifferent(m_pickupState, 8))
                 && m_pickupState != 10)
            m_error = 7;
        else if (!m_loaderInfoReceived)
            m_error = 4;
        else
            m_error = 0;
        if (reason)
            m_interface.notifyInsert(m_error);
        m_fsm.driveCmd(m_requestedSlot);
        break;
    case Eject:
        m_loadToPickup = loadToPickup;
        m_allowInsert = allowInsert;
        if (m_error == 2) {
            if (reason)
                m_interface.notifyEject(m_error);
            break;
        }
        if (!valid)
            m_error = 8;
        else if (m_loaderInfo.slots()[m_requestedSlot] == 2)
            m_error = 6;
        else if (!m_loaderInfoReceived)
            m_error = 4;
        else
            m_error = 0;
        if (reason)
            m_interface.notifyEject(m_error);
        m_fsm.driveCmd(m_requestedSlot);
        break;
    case Select:
        m_loadToPickup = 1;
        m_allowInsert = 1;
        if (m_error == 2) {
            if (reason)
                m_interface.notifySelect(m_error);
            break;
        }
        if (!valid)
            m_error = 8;
        else if (m_loaderInfo.slots()[m_requestedSlot] == 2)
            m_error = 6;
        else if (!m_loaderInfoReceived)
            m_error = 4;
        else
            m_error = 0;
        if (reason)
            m_interface.notifySelect(m_error);
        m_fsm.driveCmd(m_requestedSlot);
        break;
    }
}

void CGDriveImpl::processMappingState(const int &state, const CDriveSlotList &slots, int slot)
{
    CHBTrace trace(&traceMapping);
    trace.info(s_mapping, m_requestedSlot, slot, driveCommandName(m_command));
    switch (state) {
    case 0:
        m_pickupState = 0;
        break;
    case 3:
        m_doorOpened = 0;
        m_pickupState = 1;
        updateSlotInformation(slots);
        updateLoader(0, noSlot);
        updatePickup(m_pickupState, slot);
        break;
    case 1:
        updateSlotInformation(slots);
        updateLoader(0, noSlot);
        if (m_doorOpened && m_loaderInfo.slots()[slot] == 2) {
            m_doorOpened = 0;
            m_pickupState = 7;
            updatePickup(m_pickupState, slot);
        }
        m_pickupState = 1;
        updatePickup(m_pickupState, slot);
        break;
    case 2:
        m_doorOpened = 0;
        m_pickupState = 1;
        updateSlotInformation(slots);
        updatePickup(m_pickupState, slot);
        break;
    case 4:
        m_pickupState = 2;
        updatePickup(m_pickupState, slot);
        break;
    case 5:
        m_pickupState = 8;
        updatePickup(m_pickupState, slot);
        break;
    case 6:
        m_pickupState = 4;
        updatePickup(m_pickupState, slot);
        break;
    case 7:
        m_pickupState = 6;
        updateSlotInformation(slots);
        updateLoader(0, noSlot);
        updatePickup(m_pickupState, slot);
        if (!m_allowInsert)
            m_handler.retract(0);
        break;
    case 8:
        m_pickupState = 5;
        updateLoader(0, noSlot);
        updatePickup(m_pickupState, slot);
        break;
    case 9:
        m_pickupState = 3;
        updateLoader(0, noSlot);
        updatePickup(m_pickupState, slot);
        break;
    case 10:
        m_doorOpened = 0;
        m_pickupState = 9;
        updateSlotInformation(slots);
        updatePickup(m_pickupState, slot);
        break;
    case 11:
        m_commandState = 0;
        m_pickupState = 10;
        updatePickup(m_pickupState, slot);
        break;
    }
}

void CGDriveImpl::retryLoaderInfo()
{
    if (!m_interface.driveState().state())
        return;
    int ready = 1;
    if (m_interface.slotInformationStatus() != 2) {
        const CDriveSlotList &slots = m_loaderInfo.slots();
        for (int i = 0; i < slots.count(); i++) {
            if (!slots[i]) {
                ready = 0;
                break;
            }
        }
        if (ready)
            updateSlotInformation(m_loaderInfo.slots());
    }
    if (m_interface.pickupStatus() == 2) {
        if (ready)
            return;
    }
    if (m_retries) {
        m_retries--;
        m_proxy.requestLoaderInfo();
    }
}

void CGDriveImpl::dispatchLoaderInfo(const int &mechanicalStatus, const int &discStatus, const int &doorStatus,
                                     const CDriveLoaderInfo &info)
{
    CHBTrace trace(&traceLoader);
    m_loaderInfoReceived = 1;
    m_mechanicalStatus = mechanicalStatus;
    m_discStatus = discStatus;
    m_loaderInfo = info;
    m_doorStatus = doorStatus;
    m_doorOpened = m_doorStatus == 1 || m_doorOpened;
    int slot = m_loaderInfo.slot();
    if (m_requestedSlot == CurrentSlot)
        m_requestedSlot = slot;
    if (!isSlotValid(slot))
        return;
    const CDriveSlotList &slots = m_loaderInfo.slots();
    int slotState = slots[slot];
    CGMappingKey key;
    key.setRequest(m_request);
    key.setCommand(m_command);
    key.setPickupState(m_pickupState);
    key.setDiscStatus(m_discStatus);
    key.setDoorStatus(doorStatus);
    key.setMechanicalStatus(mechanicalStatus);
    key.setSlotState(slotState);
    if (m_interface.driveEnabledStatus() == 2)
        key.setDriveEnabled(m_interface.driveEnabled());
    int state = m_mappingTable.lookup(key);
    trace.info(s_newMapping, mappingStateName(state));
    int changed = 0;
    int current = m_mappingState;
    int used = filterMappingState(current, state);
    if (current != used) {
        changed = 1;
        m_mappingState = used;
    }
    trace.info(s_usedMapping, mappingStateName(m_mappingState));
    bool slotChanged = m_interface.pickupSlot() != slot;
    if (changed || slotChanged)
        processMappingState(m_mappingState, slots, slot);
    m_fsm.driveCmd(m_requestedSlot);
    retryLoaderInfo();
}
