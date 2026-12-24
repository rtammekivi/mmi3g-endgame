/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 abs=0x0804cdac squareRoot=0x08049788 */
#include "CSensorPhalanx.h"

extern "C" float squareRoot(float value);
extern "C" int magnitude(int value) __asm__("abs");

extern const char textGpsDeviation[] __asm__("s_09a1bc58");
extern const char textIllegalDistance[] __asm__("s_09a1bc7c");
extern const char textTinyWheelScale[] __asm__("s_09a1bcc0");

static inline int sum(int a, int b)
{
    return a + b;
}

static inline int square(int value)
{
    return value * value;
}

static inline int isFartherThan(float squaredDistance, unsigned limit)
{
    return limit <= 46339 && squaredDistance > limit * limit;
}

void CGyroKalman::checkPosition(CSensorGps *gps, float *x, float *y)
{
    if (m_state != 2)
        return;
    int limit = positionVariance();
    int gpsVariance = square(gps->positionError() * 35 / 10);
    if (!m_isLoaded) {
        if (!(m_668 < 2500.0f)) {
            m_668 = 0;
            m_isLoaded = 1;
        }
    }
    if (m_1152 != 0.0f) {
        float longitude = gps->longitude() * 0.017453292f * 1e-5f + m_1152 * m_doubleCosine * 7.8524444e-8f;
        float latitude = gps->latitude() * 0.017453292f * 1e-5f + m_1152 * m_doubleSine * 7.8524444e-8f * m_inverseCosine;
        distanceTo(longitude, latitude, x, y);
    } else {
        distance(gps->longitude(), gps->latitude(), x, y);
    }
    float squaredDistance = (*x * *x + *y * *y) * 0.25f;
    m_gpsDistance = squaredDistance;
    int turn = (short)(m_heading * 57.2957763671875f);
    turn = (short)magnitude((short)(gps->heading() + 0.5f) - turn);
    if (turn > 180)
        turn = (short)(360 - turn);
    int difference = (short)turn;
    int tolerance = 0;
    m_680 = 0;
    limit = sum(gpsVariance, limit);
    float squaredLimit = limit;
    if (squaredDistance > squaredLimit) {
        if (m_1144 && m_wheelGap == 0.0f && m_travelled > 1000.0f)
            sensorPhalanx()->trace(3, textGpsDeviation, squareRoot(squaredDistance), (int)squareRoot(squaredLimit));
        if (m_wheelGap > 0.0f) {
            m_isLoaded = 1;
            tolerance = 0;
            m_1092 = 0.01f;
        } else {
            m_680 = 1;
            m_isLoaded = 0;
            tolerance = 500;
            if (squaredDistance > 5625.0f) {
                if (m_676 < 60 && m_travelled < 350.0f) {
                    m_isLoaded = 1;
                    tolerance = 0;
                    m_1092 = 0.01f;
                    if (sensorPhalanx()->m_quality.changeCount() < 10)
                        m_1092 = 0.005f;
                } else if (!gps->hasRecentJump()) {
                    float gap = squareRoot(squaredDistance - 5625.0f);
                    m_1092 = gap * 0.046153881f + 10.0f;
                    if (m_1092 > 25.0f)
                        m_1092 = 25.0f;
                }
            }
        }
    } else if (difference > 169 && gps->metresPerSecond() > 2 && sensorPhalanx()->speed() > 2.0f
               && gps->metresPerSecond() < 30) {
        float ratio = sensorPhalanx()->speed() / gps->metresPerSecond();
        if (!(ratio < 0.7f) && ratio < 1.4f) {
            if (m_invertedCount < 3)
                m_invertedCount++;
        }
    } else if (m_invertedCount > 0) {
        m_invertedCount--;
    }
    unsigned maximum;
    if (m_isLoaded || m_isStandstill) {
        if (m_isStandstill) {
            maximum = (short)(gps->positionError() / 10);
            if (maximum < 50)
                maximum = 50;
        } else {
            maximum = gps->positionError() * 5 + 100;
            if (m_travelled > 1000.0f)
                maximum += 200;
            if (gps->fix() == 2 && !gps->hasHeightJump())
                maximum += 500;
        }
        if (isFartherThan(squaredDistance, maximum) && !m_flags) {
            sensorPhalanx()->trace(3, textIllegalDistance, (int)squareRoot(squaredDistance));
            m_flags |= FLAG_RESTARTED;
            return;
        }
    }
    maximum = gps->positionError() * 5 + tolerance + 350;
    if (maximum <= 46339 && squaredDistance > maximum * maximum) {
        if (++m_672 > 9 && !m_flags) {
            m_672 = 0;
            sensorPhalanx()->trace(3, textIllegalDistance, (int)squareRoot(squaredDistance));
            m_flags |= FLAG_RESTARTED;
            return;
        }
    } else {
        m_672 = 0;
    }
    if (!(m_wheelScale > 0.0025f)) {
        sensorPhalanx()->trace(3, textTinyWheelScale, m_wheelScale);
        reset(0);
        return;
    }
    if (m_wheelGap != 0.0f)
        m_wheelGap = 0;
    if (m_1144)
        m_1144 = 0;
}
