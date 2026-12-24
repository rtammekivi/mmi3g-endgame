/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN7CKalmanILi6EE7correctEiff=0x0937d1e4 absolute=0x08049f68 _FSin=0x0804a10c */
#include "CSensorPhalanx.h"

extern "C" float absolute(float value);
extern "C" float _FSin(float value, unsigned quadrant);

extern const char textCorrection[] __asm__("s_09a1be14");
extern const char formatResetScale[] __asm__("s_09a1bd78");
extern const char formatClearInitial[] __asm__("s_09a1bdb4");

inline float cosine(float angle)
{
    return _FSin(angle, 1);
}

inline float sine(float angle)
{
    return _FSin(angle, 0);
}

int CGyroKalman::position(float &x, float &y) const
{
    if (m_state == 2) {
        x = m_longitude.value() * 57.2957763671875f;
        y = m_latitude.value() * 57.2957763671875f;
        return 1;
    }
    if (m_1008[0] && m_1008[1]) {
        x = m_1008[0] * 1e-5f;
        y = m_1008[1] * 1e-5f;
        return 1;
    }
    x = 0;
    y = 0;
    return 0;
}

void CGyroKalman::checkScale()
{
    if (absolute(m_gyroScale - m_initial.gyroScale()) > m_initial.gyroTolerance() && !(m_flags & FLAG_SCALE_RESET)) {
        if (m_initial.count() > 2) {
            m_flags |= FLAG_SCALE_RESET;
            sensorPhalanx()->trace(TRACE_WARNING, formatResetScale, m_gyroScale, m_initial.gyroScale(), m_initial.gyroTolerance());
        } else {
            sensorPhalanx()->trace(TRACE_WARNING, formatClearInitial, m_gyroScale, m_initial.gyroScale(), m_initial.gyroTolerance(), m_initial.count());
            m_initial.clear();
            m_bias.reset();
            m_isSwitchRequested = 1;
        }
    }
}

void CGyroKalman::updateTransition()
{
    m_transition[3][0] = m_1104[0];
    m_transition[3][1] = m_1104[1];
    m_transition[4][2] = m_1104[2];
    m_transition[4][5] = sine(m_1104[3]);
    m_transition[5][3] = m_1104[4];
    m_transition[5][4] = -m_transition[4][5];
    m_transition[4][4] = cosine(m_1104[3]);
    m_transition[5][5] = m_transition[4][4];
}

void CGyroKalman::applyCorrection(int row)
{
    m_gyroScale += m_correction[0];
    m_gyroOffset += m_correction[1];
    m_wheelScale += m_correction[2];
    m_heading += m_correction[3];
    checkHeading(textCorrection);
    if (m_1168 > 0) {
        checkScale();
        checkWheelScale();
    }
    if (row != 1) {
        m_sine = sine(m_heading);
        m_cosine = cosine(m_heading);
        if (m_state == 2) {
            float along = m_correction[4];
            float across = m_correction[5];
            switch (row) {
            case 4:
                m_latitude += m_cosine * along * 7.852444383615875e-08f;
                m_longitude += along * m_sine * 7.852444383615875e-08f * m_inverseCosine;
                break;
            case 5:
                m_latitude += -across * m_sine * 7.852444383615875e-08f;
                m_longitude += across * m_cosine * 7.852444383615875e-08f * m_inverseCosine;
                break;
            default:
                m_latitude += (m_cosine * along - m_sine * across) * 7.852444383615875e-08f;
                m_longitude += (along * m_sine + across * m_cosine) * 7.852444383615875e-08f * m_inverseCosine;
                break;
            }
        }
    }
}

void CGyroKalman::predictPending()
{
    if (m_1128) {
        predictStep(m_1128);
        for (int i = 0; i < Size; i++)
            m_1104[i] = 0;
        m_1128 = 0;
    }
}

void CGyroKalman::addOffset(float offset, float variance, int isForced)
{
    float difference = offset - m_gyroOffset;
    if (absolute(difference) < 0.0027925267349928617f || isForced) {
        predictPending();
        correct(1, difference, variance);
    } else {
        m_gyroOffset = offset;
    }
    m_isBiasUsed = 1;
}

int CGyroKalman::addPosition(int longitude, int latitude)
{
    if (m_state == 2) {
        predictPending();
        m_noise[2] = (m_noise[2] * 49.0f + m_1180) * 0.02f;
        float x;
        distance(longitude, latitude, &x, 0);
        correct(5, x, m_position.m_12 * m_1064);
        m_reportedAngle = m_angle;
        m_692 = 0;
        m_count690 = 0;
        m_latitudeCosine = cosine(m_latitude.value());
        if (m_latitudeCosine != 0)
            m_inverseCosine = 1 / m_latitudeCosine;
        return 1;
    }
    return 0;
}
