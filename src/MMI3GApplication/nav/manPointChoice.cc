/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" int abs(int value) __asm__("FUN_0804cdac");

struct SManPoint {
    int count() __asm__("FUN_0829438c");

    int m_0[5];
};

struct SSteeringPoint {
    SManPoint m_point;
    int m_20;
    short m_turn;
    char m_26[14];
    int m_index;
    int m_isUsed;
};

struct SRouteCounts {
    char m_0[3248];
    int m_first;
    char m_3252[76];
    int m_last;
};

struct SGuidanceState {
    int m_0[8];
    int m_speedClass;
};

struct SDecidingPoint {
    SManPoint m_point;
    short m_headingOut;
    short m_headingIn;
    int m_24[4];
    int m_index;
};

struct SManPointBase {
    int quality() __asm__("FUN_082946aa");
    SDecidingPoint *at(int index) __asm__("FUN_082946be");

    char m_0[448];
};

class CManPointChoice {
public:
    int isActive() __asm__("FUN_082943b4");
    void chooseDeciding(SManPoint *target) __asm__("FUN_08294890");
    void chooseSteering(SManPoint *target) __asm__("FUN_08294970");
    void chooseSecondBest(SManPoint *target) __asm__("FUN_08294a24");

    int m_0;
    SRouteCounts *m_counts;
    short m_angle;
    char m_10[6];
    SManPointBase m_base;
    SManPoint m_second;
    short m_headingOut;
    short m_headingIn;
    short m_distance;
    char m_490[14];
    int m_secondIndex;
    SSteeringPoint m_steering;
};

extern SGuidanceState guidanceState __asm__("d_09a5b274");
extern const char s_deciding[] __asm__("s_0945c2d4");
extern const char s_steering[] __asm__("s_0945c2e8");
extern const char s_secondBest[] __asm__("s_0945c2fc");

int turnAngle(short from, short to) __asm__("FUN_08e80cf8");
void traceManPoint(SManPoint *point, int index, const char *name) __asm__("FUN_08295c38");

void CManPointChoice::chooseDeciding(SManPoint *target)
{
    if (guidanceState.m_speedClass > 1 && isActive()) {
        int quality = m_base.quality();
        if (quality == 1) {
            short turn = abs(turnAngle(m_base.at(0)->m_headingOut, m_base.at(0)->m_headingIn));
            short angle = abs(m_angle);
            if (turn > 160 & angle > 60) {
                memcpy(target, m_base.at(0), sizeof(*target));
                traceManPoint(target, m_base.at(0)->m_index, s_deciding);
                m_steering.m_isUsed = quality;
            }
        }
    }
}

void CManPointChoice::chooseSteering(SManPoint *target)
{
    int speedClass = guidanceState.m_speedClass;
    if (speedClass == 3 && isActive()) {
        SSteeringPoint *steering = &m_steering;
        if (steering->m_point.count() <= 0)
            return;
        int isUsed = 1;
        int lanes = m_counts->m_last - m_counts->m_first;
        if (lanes > 1) {
            if (lanes == 2) {
                if (abs(m_steering.m_turn) * speedClass > abs(m_angle))
                    return;
            }
        }
        memcpy(target, &steering->m_point, sizeof(*target));
        traceManPoint(target, steering->m_index, s_steering);
        steering->m_isUsed = isUsed;
    }
}

void CManPointChoice::chooseSecondBest(SManPoint *target)
{
    if (guidanceState.m_speedClass > 1 && isActive() && m_second.count() >= 0) {
        if (m_base.quality() == 1 || m_distance > 59) {
            short angle = abs(turnAngle(m_headingIn, m_headingOut));
            if (angle > 160) {
                memcpy(target, &m_second, sizeof(*target));
                traceManPoint(target, m_secondIndex, s_secondBest);
                m_steering.m_isUsed = 1;
            }
        }
    }
}
