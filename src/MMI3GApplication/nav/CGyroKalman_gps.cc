/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 abs=0x0804cdac squareRoot=0x08049788 absolute=0x08049f68 _ZN7CKalmanILi6EE7correctEiff=0x0937d1e4 */
#include "CSensorPhalanx.h"

extern "C" float squareRoot(float value);
extern "C" float absolute(float value);
extern "C" int magnitude(int value) __asm__("abs");

extern unsigned short isStepwise __asm__("d_09a5f9e6");
extern unsigned short isRestartMarked __asm__("d_09a5fa16");
extern const char textIncreaseTrust[] __asm__("s_09a1be9c");
extern const char textRequestedReset[] __asm__("s_09a1bee0");

static inline void raise(float &value, float minimum)
{
    if (value < minimum)
        value = minimum;
}

void CGyroKalman::addGps(CSensorGps *gps)
{
    if (sensorPhalanx()->isGpsIgnored() || !gps)
        return;
    float gpsDistance = m_gpsDistance;
    m_gpsDistance = 0;
    if (!gps->hasFix())
        return;
    m_696 += gps->speed() * 0.27777f;
    if (hasHeading()) {
        if ((gps->fix() & 3) > 1) {
            unsigned short gap = gps->clock() - m_1150;
            if (gap > 1200)
                m_1144 = 1;
            m_1148 += gap;
            m_1150 = gps->clock();
        }
    } else {
        m_1144 = 0;
    }
    if (m_state == 2) {
        if (gps->residual() > 24 && (gps->temperature() < 400 || gps->temperature() > 413)) {
            float variance = gps->residual() / 5;
            if (variance > m_1092) {
                if (variance > 25.0f)
                    variance = 25.0f;
                m_1092 = variance;
            }
            if (m_travelled > 500.0f) {
                gps->discard();
                return;
            }
            if (gps->residual() > 125) {
                gps->discard();
                return;
            }
        }
        if ((gps->fix() & 3) <= 2) {
            if (sensorMode) {
                if (!gps->hasHeightJump())
                    raise(m_1092, 10.0f);
            } else {
                raise(m_1092, 25.0f);
            }
        }
        if (gps->fix() == 2) {
            if (!gps->hasHeightJump())
                return;
            if (!sensorMode && sensorPhalanx()->m_3248 != 1)
                return;
        }
    }
    if (m_1176 && (unsigned)(sensorPhalanx()->mileage() - m_1176) > 100 && sensorPhalanx()->m_gps.residual() < 50
        && m_1168 < 75.0f) {
        if (m_1168 == 0.0f)
            sensorPhalanx()->trace(2, textIncreaseTrust, squareRoot(gpsDistance));
        m_1172 = 1;
        m_1168 += 250.0f;
    }
    if (m_1172)
        m_1092 = m_1092 * 0.5f + 0.5f;
    else
        m_1092 = m_1092 * 0.95f + 0.05f;
    m_684 += gps->clock() - m_686;
    m_686 = gps->clock();
    checkOffset();
    float x;
    float y;
    checkPosition(gps, &x, &y);
    if (m_state == 2 && !m_flags) {
        updateInitialValues();
        if (m_count690 && m_696 < 10.0f)
            return;
    }
    if (m_isStandstill) {
        if (gps->metresPerSecond() > 2) {
            setPosition(gps->longitude(), gps->latitude(), (int)gps->heading());
            sensorPhalanx()->report(1);
        }
        return;
    }
    if (m_state <= 1 || m_flags) {
        m_1008 = gps->longitude();
        m_1012 = gps->latitude();
        if (gps->heading() < 0.0f)
            return;
        if (gps->metresPerSecond() > 2) {
            if (sensorPhalanx()->m_quality.isInverted()) {
                m_headingDegrees = (int)(gps->heading() + 180.0f);
                if (m_headingDegrees >= 360)
                    m_headingDegrees -= 360;
            } else {
                m_headingDegrees = (int)gps->heading();
            }
        }
        if (gps->metresPerSecond() > 14 || (m_flags && gps->metresPerSecond() > 7)) {
            short difference = m_1796 - (int)(gps->heading() + 0.5f);
            if (difference > 180)
                difference -= 360;
            else if (difference < -180)
                difference += 360;
            m_1796 = (int)(gps->heading() + 0.5f);
            if (((m_initial.count() > 2 && magnitude(difference) <= 5) || difference == 0)
                && sensorPhalanx()->m_gps.residual() < 50) {
                setPosition(m_1008, m_1012, m_headingDegrees);
                if (m_flags) {
                    sensorPhalanx()->trace(3, textRequestedReset, m_flags);
                    if (m_flags & 15) {
                        int isInitial = 0;
                        float gyroScale = m_gyroScale;
                        float gyroOffset = m_gyroOffset;
                        if (m_initial.count() > 2) {
                            if (m_flags & 1)
                                gyroScale = m_initial.gyroScale();
                            if (m_flags >> 1 & 1) {
                                gyroOffset = m_initial.gyroOffset();
                                if (m_bias.isValid()) {
                                    isInitial = 1;
                                    gyroOffset = m_bias.bias();
                                }
                            }
                            if (m_flags >> 2 & 1) {
                                m_wheelScale = m_initial.wheelScale();
                                initializeNoise();
                            }
                        }
                        if ((m_flags & 7) && !(m_flags >> 3 & 1)) {
                            if (m_initial.release())
                                m_bias.reset();
                        }
                        if (m_initial.count())
                            setScales(gyroScale, gyroOffset, isInitial);
                        else
                            clear(0);
                    }
                    m_flags = 0;
                }
            }
        }
        return;
    }
    if (gps->metresPerSecond() > 4 && !m_672) {
        int count = ++m_688;
        if (!isStepwise ? count <= 0 : count <= 3) {
            m_684 = 0;
            return;
        }
        if (!m_isStanding)
            return;
        float xVariance = m_1040 * gps->positionError() * 0.1f * m_1092;
        float yVariance = m_1044 * gps->positionError() * 0.1f * m_1092;
        if (m_1172) {
            xVariance *= 0.25f;
            yVariance *= 0.25f;
        }
        if (isStepwise) {
            xVariance *= 0.25f;
            yVariance *= 0.25f;
        }
        m_1060 = m_1060 * 0.9f + xVariance * 0.1f * xVariance;
        m_1056 = m_1056 * 0.9f + yVariance * 0.1f * yVariance;
        predictPending();
        if (m_travelled > 500.0f && m_1068 == 1 && !(m_1168 > 0.0f) && !isRestartMarked
            && absolute(m_angleNoise) < 5.0f) {
            correct(4, y, m_1060);
            if (!addPosition(m_1076, m_1072))
                correct(5, x, m_1056);
            m_1068 = 0;
        } else {
            correct(4, y, m_1060);
            correct(5, x, m_1056);
        }
        m_reportedAngle = m_angle;
        m_684 = 0;
        m_688 = 0;
        m_676++;
        m_692 = 0;
        m_696 = 0;
        m_count690 = 0;
    }
}
