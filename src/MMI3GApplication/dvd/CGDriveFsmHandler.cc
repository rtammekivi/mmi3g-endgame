/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGDriveImpl.h"

extern const CHBTraceInfo traceDebug __asm__("d_09cd9e9c");
extern const char s_slots[] __asm__("s_094f6700");
extern const char s_idle[] __asm__("s_094f66e0");
extern const char s_processing[] __asm__("s_094f66e8");
extern const char s_last[] __asm__("s_094f6750");
extern const char s_true[] __asm__("s_094f6740");
extern const char s_false[] __asm__("s_094f6748");

void CGDriveFsmHandler::checkFinished()
{
    switch (m_request) {
    case Insert:
        if (m_drive->m_mechanicalStatus == 3 || m_drive->m_discStatus == 3 || m_drive->m_discStatus == 4
            || m_drive->m_discStatus == 1)
            m_finished = 1;
        break;
    case Load:
        if (m_drive->m_mechanicalStatus == 3 || m_drive->m_discStatus == 3)
            m_finished = 1;
        break;
    case Eject:
        if (m_drive->m_mechanicalStatus == 2 || m_drive->m_discStatus == 2 || m_drive->m_discStatus == 6)
            m_finished = 1;
        break;
    case Select:
        if (m_drive->m_loaderInfo.slot() == m_slot)
            m_finished = 1;
        break;
    case Retract:
        if (m_drive->m_mechanicalStatus == 6 || m_drive->m_doorStatus == 2)
            m_finished = 1;
        break;
    default:
        m_finished = 1;
        break;
    }
}

void CGDriveFsmHandler::load(int finish)
{
    if (m_finished && m_drive->m_loadToPickup && m_drive->m_mechanicalStatus == 5) {
        m_drive->m_proxy.load();
        m_slot = m_drive->m_loaderInfo.slot();
        m_request = Load;
        m_finished = 0;
        if (finish)
            m_drive->m_commandState = 0;
    }
}

void CGDriveFsmHandler::insert(int finish)
{
    if (m_finished && m_drive->m_mechanicalStatus != 4 && m_drive->m_mechanicalStatus != 3) {
        m_drive->m_proxy.insert();
        m_slot = m_drive->m_loaderInfo.slot();
        m_request = Insert;
        m_finished = 0;
        if (finish)
            m_drive->m_commandState = 0;
    }
}

void CGDriveFsmHandler::select(unsigned char slot, int finish)
{
    if (m_finished && (m_drive->m_mechanicalStatus != 3 || m_request == Load)
        && (m_drive->m_mechanicalStatus != 6 || slot == m_drive->m_loaderInfo.slot())) {
        m_drive->m_proxy.select(slot);
        m_slot = slot;
        m_finished = 0;
        m_request = Select;
        if (finish)
            m_drive->m_commandState = 0;
    }
}

void CGDriveFsmHandler::eject(int finish)
{
    if (m_finished && m_drive->m_mechanicalStatus != 4 && m_drive->m_mechanicalStatus != 2) {
        m_drive->m_proxy.eject();
        m_slot = m_drive->m_loaderInfo.slot();
        m_request = Eject;
        m_finished = 0;
        if (finish)
            m_drive->m_commandState = 0;
    }
}

int CGDriveFsmHandler::canRetract(short slot)
{
    if (slot >= 0 && slot < m_drive->m_numberOfSlots && m_drive->m_loaderInfo.slots()[slot] != 1
        && m_drive->m_doorStatus == 1)
        return 1;
    return 0;
}

int CGDriveFsmHandler::canInsert(short slot)
{
    if (slot >= 0 && slot < m_drive->m_numberOfSlots && m_drive->m_loaderInfo.slots()[slot] == 1
        && ((isEqual(m_drive->m_discStatus, 2) | isEqual(m_drive->m_discStatus, 6))
            || m_drive->m_mechanicalStatus == 2))
        return 1;
    return 0;
}

void CGDriveFsmHandler::changeSlot()
{
    int requested = m_drive->m_requestedSlot;
    short current = m_drive->m_loaderInfo.slot();
    if (canInsert(current))
        insert(0);
    else if (canRetract(current))
        retract(0);
    else if (m_drive->m_loaderInfo.slots()[requested] == 2
             && (isEqual(m_drive->m_command, CGDriveImpl::Select)
                 | isEqual(m_drive->m_command, CGDriveImpl::Insert)))
        select(requested, 1);
    else
        select(requested, 0);
}

void CGDriveFsmHandler::processCommand()
{
    CHBTrace trace(&traceDebug);
    int current = m_drive->m_loaderInfo.slot();
    int requested = m_drive->m_requestedSlot;
    trace.info(s_slots, current, requested, driveCommandName(m_drive->m_command),
               !m_drive->m_commandState ? s_idle : s_processing);
    if (!m_drive->isLoaderInfoReceived())
        return;
    if (m_drive->m_commandState == 1) {
        m_drive->m_commandState = 2;
        m_finished = 1;
    } else {
        checkFinished();
    }
    trace.info(s_last, m_request, m_slot, m_finished ? s_true : s_false);
    if (!m_drive->m_commandState) {
        if (m_drive->m_loaderInfo.slots()[current] == 1 && m_drive->m_discStatus == 4)
            load(0);
        m_finished = 1;
        return;
    }
    if (current != requested) {
        changeSlot();
    } else {
        switch (m_drive->m_command) {
        case CGDriveImpl::Insert:
            if (canInsert(requested))
                insert(1);
            else if (m_drive->m_loaderInfo.slots()[requested] == 2 && m_drive->m_doorStatus == 1)
                m_drive->m_commandState = 0;
            else
                select(requested, 1);
            break;
        case CGDriveImpl::Eject:
            eject(1);
            break;
        case CGDriveImpl::Select:
            if (requested < 0 || requested >= m_drive->m_numberOfSlots)
                return;
            if (m_drive->m_loaderInfo.slots()[requested] == 1) {
                if (canInsert(requested))
                    insert(0);
                else if (!m_drive->m_loadToPickup)
                    m_drive->m_commandState = 0;
                else
                    load(1);
            } else if (!m_drive->m_allowInsert
                       || (m_drive->m_loaderInfo.slots()[requested] == 2 && m_drive->m_doorStatus == 1)) {
                m_drive->m_commandState = 0;
            } else {
                select(requested, 1);
            }
            break;
        }
    }
}
