/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
extern "C" int abs(int value) __asm__("FUN_0804cdac");

struct SManeuverState {
    char m_0[1504];
    int m_kind;
};

class CWordFlags {
public:
    void clear() __asm__("FUN_08294b4c");
    void add(int flag) __asm__("FUN_08294b5e");
    int value() const __asm__("FUN_08294516");

    unsigned short m_flags;
};

struct SDecidingPoint {
    int m_0[5];
    short m_headingOut;
    short m_headingIn;
    short m_turn;
    short m_26;
    int m_isBranch;
    int m_32;
    CWordFlags m_flags;
};

class CDecidingPoints {
public:
    int count() __asm__("FUN_082946aa");

    int m_0;
};

struct SCountrySettings {
    int m_0[8];
    int m_maneuverMode;
};

class CManPointFinder {
public:
    void check(SDecidingPoint *point) __asm__("FUN_08294b74");

    int m_0;
    const SManeuverState *m_state;
    short m_heading;
    int m_side;
    CDecidingPoints m_points;
};

extern SCountrySettings countrySettings __asm__("d_09a5b274");

int isTargetKind(const SManeuverState *state) __asm__("FUN_0828b558");
int angleBetween(short first, short second) __asm__("FUN_08e80d30");

static inline int areBoth(int first, int second)
{
    return first & second;
}

void CManPointFinder::check(SDecidingPoint *point)
{
    short out = abs(point->m_headingOut);
    short in = abs(point->m_headingIn);
    short own = abs(m_heading);
    point->m_flags.clear();
    if (!point->m_flags.value() && areBoth(own > 45, in > 45) && !point->m_isBranch) {
        if ((m_heading > 0 && point->m_headingIn < 0) || (m_heading < 0 && point->m_headingIn > 0))
            return;
    }
    if (m_state->m_kind == 2) {
        if (own > 70 && abs(point->m_turn) <= 10)
            return;
        if (own > 44 && abs(own - out) <= 4)
            return;
    }
    if (isTargetKind(m_state) && out > 39)
        point->m_flags.add(8);
    if (abs(own - out) <= 29)
        point->m_flags.add(1);
    if (out > 45 && (in <= 29 || point->m_isBranch))
        point->m_flags.add(2);
    if (out > 35 && (in <= 14 || point->m_isBranch))
        point->m_flags.add(4);
    if (countrySettings.m_maneuverMode == 3) {
        if (m_points.count() == 1 && areBoth(in <= 19, out <= 29))
            point->m_flags.add(32);
        if (m_points.count() == 1 && in <= 19 && angleBetween(point->m_headingOut, point->m_headingIn) <= 29)
            point->m_flags.add(16);
    }
}
