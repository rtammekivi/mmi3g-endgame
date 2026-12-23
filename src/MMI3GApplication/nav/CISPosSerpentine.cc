/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
#include "CISPos.h"

extern const char s_offRoad[] __asm__("s_09917998");
extern const char s_deadEnd[] __asm__("s_099179b4");
extern const char s_turning[] __asm__("s_099179d0");
extern const char s_serpentineOn[] __asm__("s_099179ec");
extern const char s_serpentineOff[] __asm__("s_09917a00");

extern "C" int abs(int value) __asm__("FUN_0804cdac");

void CISPosFaltMan::updateSerpentine()
{
    CISPosFalt *falt = best();
    if (m_serpentine) {
        if (!falt) {
            navTrace(&posNoticeTrace, s_offRoad);
            stopSerpentine();
            getPosition()->m_flash.reset();
            return;
        }
        if (falt->isDeadEnd()) {
            navTrace(&posNoticeTrace, s_deadEnd);
            falt->m_distance.m_isMarked = 0;
            stopSerpentine();
            getPosition()->m_flash.reset();
            return;
        }
        if (getPosition()->m_car.getSteering()) {
            navTrace(&posNoticeTrace, s_turning);
            falt->m_distance.m_isMarked = 0;
            clearFlags();
            delaySerpentine(100);
            return;
        }
    }
    if (m_delay > 0) {
        if (getPosition()->m_car.getSteering()) {
            m_delay = 100;
            return;
        }
        m_delay -= abs(getVehicle()->m_speed);
        if (m_delay <= 0) {
            m_delay = 0;
        } else {
            stopSerpentine();
            return;
        }
    }
    falt = best();
    if (!falt)
        return;
    switch (m_serpentine) {
    case Serpentine_Off:
        if (falt->m_distance.m_isMarked)
            m_serpentine = Serpentine_Starting;
        break;
    case Serpentine_Starting:
        if (falt->m_distance.m_isMarked) {
            if (m_active == 1) {
                navTrace(&posNoticeTrace, s_serpentineOn, falt->getIndex());
                m_serpentine = Serpentine_On;
            }
        } else {
            m_serpentine = Serpentine_Leaving;
        }
        break;
    case Serpentine_On:
        m_marks = 4;
        if (!falt->m_distance.m_isMarked)
            m_serpentine = Serpentine_Leaving;
        break;
    case Serpentine_Leaving:
        if (falt->m_distance.m_isMarked) {
            m_serpentine = Serpentine_On;
        } else {
            int isHeld = (m_flags >> 7) & 1;
            if (!isHeld && !m_marks) {
                m_serpentine = Serpentine_Off;
                navTrace(&posNoticeTrace, s_serpentineOff, falt->getIndex());
            }
        }
        break;
    }
}
