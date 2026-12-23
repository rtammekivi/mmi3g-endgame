/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CISPos.h"

extern const char s_restart[] __asm__("s_0991731c");

int absolute(int value) __asm__("FUN_0804cdac");
void updateFalt(void *observation, CISPosFalt *falt) __asm__("FUN_08eed808");

void CISPosKernel::updateFalts()
{
    if (m_falts->m_amount) {
        for (CISPosFalt *falt = m_falts->m_used; falt; falt = falt->m_next)
            updateFalt(m_observation, falt);
    }
}

void CISPosKernel::resetIfLost()
{
    if (!m_falts->m_amount)
        return;
    CISPosFalt *falt = m_falts->m_used;
    while (falt) {
        if (falt->getState() == CISPosFalt::State_52 || falt->getState() == CISPosFalt::State_53 || falt->getState() == CISPosFalt::State_62
            || falt->getState() == CISPosFalt::State_56 || falt->getState() == CISPosFalt::State_54)
            break;
        falt = falt->m_next;
    }
    if (!falt)
        m_falts->reset();
}

void CISPosKernel::updateRoadState()
{
    int state;
    if (m_falts->m_amount && m_falts->m_order.m_falts[0])
        state = m_falts->m_order.m_falts[0]->m_state == CISPosFalt::State_64;
    else
        state = Road_Unknown;
    if (state != m_roadState) {
        m_roadState = state;
        if (state == Road_Unknown)
            getPosition()->m_flash.reset();
    }
}

void CISPosKernel::match()
{
    CISPosMainObj *position = getPosition();
    int isFirst = 1;
    m_falts->m_age += m_falts->m_amount;
    while (true) {
        updateRoadState();
        position->m_history.update();
        resetIfLost();
        updateRoadState();
        if (!isFirst)
            break;
        isFirst = 0;
        CISPosFalt *best = m_falts->best();
        int isForced = 1;
        if ((m_way < 200 && getPosition()->m_car.isTurning()) || (best && best->getPath()->getAttributes()->getState()) || m_carparkMode || hasTunnel())
            isForced = 0;
        if (m_roadState == Road_Unknown) {
            if (position->m_flash.search(isForced, 0, 0) > 0) {
                position->m_flash.reset();
                continue;
            }
            break;
        }
        if (m_carparkMode) {
            if (best && best->m_state == CISPosFalt::State_56 && (m_lostWay > 20 || getVehicle()->m_carSpeed > 25.0f)) {
                position->m_flash.search(isForced, 0, 0);
                break;
            }
        }
        if (!m_carparkMode) {
            int isReady = (m_falts->m_active == 1) & (best != 0);
            if (isReady && best->m_match.getMatchValue() > 75 && m_falts->m_serpentine <= 0 && m_falts->m_state != 61) {
                if (position->m_flash.search(isForced, best->getPath()->getAttributes()->getState() == 0, best) > 0)
                    getPosition()->m_car.setFound(1);
                else
                    getPosition()->m_car.setFound(0);
            }
        }
        break;
    }
    CISPosFalt *best = m_falts->best();
    m_isReliable = 0;
    if (best && (best->m_distance.m_heading <= 15 || best->m_distance.m_heading <= getVehicle()->m_accuracy))
        m_isReliable = 1;
}

void CISPosKernel::update()
{
    if (getPosition()->m_car.isRestarting() && !m_restartState)
        m_restartState = 1;
    else if (!getPosition()->m_car.isRestarting() && m_restartState == 1)
        m_restartState = 2;
    if (m_restartState == 2) {
        m_restartState = 0;
        navTrace(&posNoticeTrace, s_restart);
        CISPosFalt *best = m_falts->best();
        getPosition()->m_flash.search(1, 0, best);
    }
    short speed = absolute(getVehicle()->m_speed);
    addWay(speed);
    checkStop(speed);
    if (speed || getVehicle()->m_way != 0.0f || m_isChanged) {
        m_isChanged = 0;
        prepare();
        updateFalts();
        match();
        finish();
        publish();
    }
    trace();
    if (m_roadState == Road_Unknown || m_carparkMode)
        getPosition()->m_car.setOffRoad(1);
    else
        getPosition()->m_car.setOffRoad(0);
}
