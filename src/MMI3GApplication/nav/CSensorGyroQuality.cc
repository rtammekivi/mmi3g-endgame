/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CSensorPhalanx.h"

enum {
    BLOCK_DIRECTION = 400,
    BLOCK_CHANGE_COUNT = 405
};

int CSensorGyroQuality::load(CSensorDataReader &reader)
{
    if (reader.identifier() == BLOCK_DIRECTION) {
        m_direction = reader.readShort();
        return 1;
    }
    if (reader.identifier() == BLOCK_CHANGE_COUNT) {
        m_changeCount = reader.readInteger();
        return 1;
    }
    return 0;
}

void CSensorGyroQuality::detect(int isReverse)
{
    m_wasReverse = m_isReverse;
    if (sensorPhalanx()->speed() > 20 && quality() == 100) {
        if (m_counter > 0) {
            m_counter = SettledCount;
            m_isReverse = 1;
        }
        if (m_counter < 0) {
            m_counter = -SettledCount;
            m_isReverse = 0;
        }
    }
    if (isReverse) {
        if (m_counter <= 1) {
            if (++m_counter == SettledCount)
                m_isReverse = 1;
        }
    } else {
        if (m_counter > -SettledCount) {
            if (--m_counter == -SettledCount)
                m_isReverse = 0;
        }
    }
    if (!m_isChanged && m_isReverse != m_wasReverse) {
        m_isChanged = 1;
        m_changeCount++;
    }
}

int CSensorGyroQuality::isInverted() const
{
    if (m_direction == 0)
        return 0;
    if (m_direction < 0 && m_isReverse == 1)
        return 1;
    if (m_direction > 0 && m_isReverse == 0)
        return 1;
    return 0;
}

void CSensorGyroQuality::report(const CSensorWheelMotion &motion)
{
    int isChanged = m_wasReverse != m_isReverse;
    if (isChanged || m_reportedGear == 0) {
        int gear = isInverted() ? -1 : 1;
        if (m_reportedGear != gear) {
            m_reportedGear = gear;
            sensorPhalanx()->onDirection(m_reportedGear, 0);
        }
    } else if (motion.m_distance < -0.1f) {
        if (m_reportedDirection != -1) {
            m_reportedDirection = -1;
            sensorPhalanx()->onDirection(0, m_reportedDirection);
        }
    } else if (motion.m_distance > 0.1f) {
        if (m_reportedDirection != 1) {
            m_reportedDirection = 1;
            sensorPhalanx()->onDirection(0, m_reportedDirection);
        }
    }
}
