/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: __fpscr_values=0x09a61230 __assert=0x0804cd20 */
#include "CSensorWheel.h"

enum {
    TRACE_WARNING = 3,
    TRACE_ERROR = 5,
    MAX_MISSING = 100
};

enum {
    COUNT_WARNING = 5,
    COUNT_LIMIT = 9,
    FLAG_REVERSE = 0x8000
};

class CSensorCalibration {
public:
    void restart() __asm__("FUN_0937e498");
};

struct CSensorPhalanx {
    void trace(int level, const char *format, ...) __asm__("FUN_08ede47c");

    int m_0[315];
    int m_isReverse;
    int m_1264[46];
    CSensorCalibration m_calibration;
};

CSensorPhalanx *sensorPhalanx() __asm__("FUN_09374d28");

extern "C" void __assert(const char *expression, const char *file, unsigned line, const char *function);

extern const unsigned short sensorConfiguration __asm__("d_09a5f9f2");
extern const char textInvalidCount[] __asm__("s_09a1a7c4");
extern const char textResetCount[] __asm__("s_09a1a7e8");
extern const char textResetNull[] __asm__("s_09a1a818");
extern const char textSecondWheel[] __asm__("s_09a1a84c");
extern const char textMissingWheel[] __asm__("s_09a1a884");
extern const char textSecondAxis[] __asm__("s_09a1a8a0");
extern const char textMissingAxis[] __asm__("s_09a1a8d8");
extern const char textIndexCondition[] __asm__("s_09a1aacc");
extern const char fileName[] __asm__("s_09a1aae8");

inline int hasSecondWheel()
{
    return sensorConfiguration >> 1 & 1;
}

inline int hasSecondAxis()
{
    return sensorConfiguration >> 2 & 1;
}

void CSensorWheel::write(CSensorWheelTelegram &telegram) const
{
    telegram.m_time = m_lastTime;
    telegram.m_count1 = m_lastCount1;
    telegram.m_count2 = m_lastCount2;
    telegram.m_count3 = m_lastCount3;
    telegram.m_count4 = m_lastCount4;
    telegram.m_flags = sensorPhalanx()->m_isReverse ? FLAG_REVERSE : 0;
}

void CSensorWheel::initialize()
{
    m_count1 = 0;
    m_count2 = 0;
    m_count3 = 0;
    m_count4 = 0;
    m_hasData = 0;
    m_secondWheel = 0;
    m_secondAxis = 0;
    m_time = 0;
    m_delta1 = 0;
    m_delta2 = 0;
    m_delta3 = 0;
    m_delta4 = 0;
    m_lastCount1 = 0;
    m_lastCount2 = 0;
    m_lastCount3 = 0;
    m_lastCount4 = 0;
    m_lastTime = 0;
    m_oldCount1 = 0;
    m_oldCount2 = 0;
    m_oldCount3 = 0;
    m_oldCount4 = 0;
    m_oldTime = 0;
    m_52 = 0;
    m_updateCount = 0;
    m_period = 10.0f;
    m_invalidCount = 0;
    m_jitterCount = 0;
}

int CSensorWheel::checkCount(const CSensorWheelData &data)
{
    if (m_invalidCount == COUNT_WARNING) {
        sensorPhalanx()->trace(TRACE_WARNING, textInvalidCount, m_invalidCount);
        return 0;
    }
    if (static_cast<unsigned>(m_invalidCount) > COUNT_LIMIT) {
        sensorPhalanx()->trace(TRACE_ERROR, textResetCount, m_invalidCount);
        m_lastCount1 = 0;
        m_lastCount2 = 0;
        m_lastCount3 = 0;
        m_lastCount4 = 0;
        m_updateCount = 0;
        m_invalidCount = 0;
        sensorPhalanx()->m_calibration.restart();
        return 1;
    }
    if (m_updateCount != 0 && data.m_count1 == 0 && data.m_count2 == 0 && data.m_count3 == 0
        && data.m_count4 == 0
        && (m_lastCount1 != 0 || m_lastCount2 != 0 || m_lastCount3 != 0 || m_lastCount4 != 0)) {
        unsigned short delta = data.m_count1 - m_lastCount1;
        sensorPhalanx()->trace(TRACE_WARNING, textResetNull, delta);
        m_lastCount1 = 0;
        m_lastCount2 = 0;
        m_lastCount3 = 0;
        m_lastCount4 = 0;
        m_updateCount = 0;
        m_invalidCount = 0;
        return 1;
    }
    return 0;
}

int CSensorWheel::checkWheels()
{
    bool isFirstChanged = m_count1 != m_lastCount1;
    bool isSecondChanged = m_count2 != m_lastCount2;
    bool isAxisChanged = false;
    if (m_count3 != m_lastCount3 && m_count4 != m_lastCount4)
        isAxisChanged = true;
    if (m_hasData == 0 && isFirstChanged)
        m_hasData = 1;
    if (m_secondWheel < MAX_MISSING && isSecondChanged) {
        if (hasSecondWheel()) {
            m_secondWheel += 5;
        } else if (m_count2 == 0) {
            m_count2 = 0;
            m_lastCount2 = 0;
        } else {
            sensorPhalanx()->trace(TRACE_ERROR, textSecondWheel, m_count1, m_count2, m_count3, m_count4);
            return 0;
        }
    } else if (isFirstChanged && m_secondWheel > 0 && hasSecondWheel()) {
        if (--m_secondWheel == 0)
            sensorPhalanx()->trace(TRACE_WARNING, textMissingWheel);
    }
    if (m_secondAxis < MAX_MISSING && isAxisChanged) {
        if (hasSecondAxis()) {
            m_secondAxis += 5;
        } else if (*reinterpret_cast<const int *>(&m_count3) == 0) {
            m_count3 = 0;
            m_lastCount3 = 0;
            m_count4 = 0;
            m_lastCount4 = 0;
        } else {
            sensorPhalanx()->trace(TRACE_ERROR, textSecondAxis, m_count1, m_count2, m_count3, m_count4);
            return 0;
        }
    } else if (isFirstChanged && m_secondAxis > 0 && hasSecondAxis()) {
        if (--m_secondAxis == 0)
            sensorPhalanx()->trace(TRACE_WARNING, textMissingAxis);
    }
    return 1;
}

float CSensorWheel::distance() const
{
    float sum = m_delta1;
    float result = sum;
    if (m_secondWheel != 0) {
        sum += m_delta2;
        if (m_secondAxis == 0)
            result = 0.5f * sum;
        else
            result = 0.25f * (m_delta3 + sum + m_delta4);
    }
    return result;
}

int CSensorWheel::axisDifference() const
{
    int result = 0;
    if (m_secondWheel != 0) {
        if (m_secondAxis != 0)
            result = m_delta3 - m_delta4;
        else
            result = m_delta1 - m_delta2;
    }
    return result;
}

void CSensorWheel::restore(int isValid, const CSensorWheelMotion &)
{
    if (!isValid) {
        m_count1 = m_lastCount1;
        m_count2 = m_lastCount2;
        m_count3 = m_lastCount3;
        m_count4 = m_lastCount4;
        m_time = m_lastTime;
        m_lastCount1 = m_oldCount1;
        m_lastCount2 = m_oldCount2;
        m_lastCount3 = m_oldCount3;
        m_lastCount4 = m_oldCount4;
        m_lastTime = m_oldTime;
        m_invalidCount++;
    } else if (m_invalidCount != 0) {
        m_invalidCount--;
    }
    m_updateCount++;
}

unsigned short CSensorWheel::count(unsigned index) const
{
    if (index > 3)
        __assert(textIndexCondition, fileName, 795, 0);
    if (index == 0)
        return m_count1;
    if (index == 1)
        return m_count2;
    if (index == 2)
        return m_count3;
    if (index == 3)
        return m_count4;
    return 0;
}
