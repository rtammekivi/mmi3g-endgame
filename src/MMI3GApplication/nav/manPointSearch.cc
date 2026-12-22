/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
extern "C" void *memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08049910");

struct SManeuverState;

struct SManPoint {
    int m_0[5];
};

struct SWordFlags {
    int value() const __asm__("FUN_08294516");
};

struct SDecidingPoint {
    SManPoint m_point;
    int m_20[4];
    SWordFlags m_flags;
    int m_index;
};

class CDecidingPoints {
public:
    void clear() __asm__("FUN_08294694");
    unsigned int count() __asm__("FUN_082946aa");
    SDecidingPoint *at(int index) __asm__("FUN_082946be");

    int m_0[112];
};

struct SManPointChoice {
    void clear() __asm__("FUN_08294454");

    int m_0[11];
};

class CManPointFinder {
public:
    void find(SManPoint *target) __asm__("FUN_082957f8");
    void setSide() __asm__("FUN_08294d58");
    int isActive() __asm__("FUN_082943b4");
    void collect() __asm__("FUN_082951c8");
    void check(SDecidingPoint *point) __asm__("FUN_08294b74");
    void chooseSecondBest(SManPoint *target) __asm__("FUN_08294a24");
    void chooseSteering(SManPoint *target) __asm__("FUN_08294970");
    void chooseDeciding(SManPoint *target) __asm__("FUN_08294890");
    void finish() __asm__("FUN_0829439c");

    int m_0;
    const SManeuverState *m_state;
    short m_heading;
    int m_side;
    CDecidingPoints m_points;
    SManPointChoice m_best;
    SManPointChoice m_second;
    int m_isFound;
};

short maneuverHeading(const SManeuverState *state) __asm__("FUN_0828b6b0");
const char *ruleFlagText(const SDecidingPoint *point) __asm__("FUN_08294f0c");
void traceManPoint(SManPoint *point, int index, const char *name) __asm__("FUN_08295c38");

void CManPointFinder::find(SManPoint *target)
{
    m_points.clear();
    m_best.clear();
    m_second.clear();
    m_side = 0;
    m_heading = maneuverHeading(m_state);
    setSide();
    if (isActive()) {
        collect();
        if (isActive()) {
            for (unsigned int i = 0; i < m_points.count(); i++) {
                check(m_points.at(i));
                if (m_points.at(i)->m_flags.value()) {
                    memcpy(target, m_points.at(i), sizeof(*target));
                    const char *text = ruleFlagText(m_points.at(i));
                    traceManPoint(target, m_points.at(i)->m_index, text);
                    m_isFound = 1;
                    break;
                }
            }
            chooseSecondBest(target);
            chooseSteering(target);
            chooseDeciding(target);
        }
    }
    finish();
}
