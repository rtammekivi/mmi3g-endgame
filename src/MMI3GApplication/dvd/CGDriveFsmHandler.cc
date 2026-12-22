/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  */
#include "CGDriveImpl.h"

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
