/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CSegmentKindC1EPKi=0x082c2ecc */
struct SSegmentRef {
    int m_0[70];
};

struct SManeuver {
    int m_0[376];
    int m_kind;
    int m_5e4;
    int m_side;
    int m_turn;
    int m_lane;
    int m_5f4[3];
    SSegmentRef m_exit;
    SSegmentRef m_entry;
    int m_830[309];
    int m_segment;
};

struct SSegmentData {
    int m_0;
    int m_distance;
};

class CSegmentKind {
public:
    CSegmentKind(const int *attributes);

    const int *m_attributes;
};

extern const char s_one[] __asm__("s_09466ee8");
extern const char s_two[] __asm__("s_09466eec");
extern const char s_four[] __asm__("s_09466ef0");
extern const char s_five[] __asm__("s_09466ef4");
extern const char s_three[] __asm__("s_09466ef8");

extern "C" int abs(int value) __asm__("FUN_0804cdac");
const short *turnAngle(const SManeuver *maneuver) __asm__("FUN_0821e948");
int isActive(const SManeuver *maneuver) __asm__("FUN_0821e930");
int isSignpostAnnounced(const SManeuver *maneuver) __asm__("FUN_082a41c0");
const SSegmentData *segment(const SSegmentRef *segment) __asm__("FUN_0821e91c");
int isRamp(const CSegmentKind *kind) __asm__("FUN_082be33a");
void traceUnknown(const char *place, const SManeuver *maneuver, const SManeuver *next) __asm__("FUN_082be3a0");
int maneuverIconKind(const SManeuver *maneuver, const SManeuver *next, short *isNextHidden) __asm__("FUN_082be448");

int maneuverIconKind(const SManeuver *maneuver, const SManeuver *next, short *isNextHidden)
{
    short angle = abs(*turnAngle(maneuver));
    switch (maneuver->m_kind) {
    case 3:
        return 41;
    case 9:
    case 10:
        return 2;
    case 8:
    case 14:
    case 15:
    case 21:
        return 3;
    case 20:
        return 45;
    case 23:
        return 31;
    case 4:
        return 31;
    }
    switch (maneuver->m_side) {
    case 1:
        if (maneuver->m_turn == 1)
            return 11;
        if (maneuver->m_turn == 2)
            return 12;
        switch (maneuver->m_kind) {
        case 11:
        case 17:
            return 5;
        case 18:
            return 7;
        case 5:
        case 6:
            return angle > 69 && maneuver->m_turn != 1 ? 10 : 11;
        case 7:
            *isNextHidden = *isNextHidden > 0 ? *isNextHidden : 1;
            switch (maneuver->m_lane) {
            case 11:
                return 50;
            case 24:
                return 56;
            case 25:
                *isNextHidden = 1;
                return 13;
            case 26:
                *isNextHidden = 1;
                return 50;
            case 10:
                if (next && isActive(next)) {
                    switch (next->m_lane) {
                    case 21:
                        return 52;
                    case 22:
                        return 54;
                    case 23:
                        *isNextHidden = 1;
                        return 50;
                    case 26:
                        *isNextHidden = 1;
                        return 50;
                    case 11:
                        return 50;
                    case 24:
                        return 56;
                    default:
                        traceUnknown(s_one, maneuver, next);
                        return 13;
                    }
                }
                traceUnknown(s_two, maneuver, next);
                return 13;
            case 0:
                if (next && isSignpostAnnounced(next)) {
                    if (next->m_kind == 11 && next->m_side == 2
                        && segment(&maneuver->m_exit)->m_distance >= segment(&next->m_entry)->m_distance) {
                        CSegmentKind kind(&next->m_segment);
                        if (isRamp(&kind)) {
                            traceUnknown(s_four, maneuver, next);
                            return 56;
                        }
                    }
                    traceUnknown(s_five, maneuver, next);
                }
                return 13;
            default:
                traceUnknown(s_three, maneuver, next);
                return 13;
            }
        default:
            return 10;
        }
    case 2:
        if (maneuver->m_turn == 1)
            return 16;
        if (maneuver->m_turn == 2)
            return 17;
        switch (maneuver->m_kind) {
        case 11:
        case 17:
            return 6;
        case 18:
            return 9;
        case 5:
        case 6:
            return angle > 69 && maneuver->m_turn != 1 ? 15 : 16;
        case 7:
            *isNextHidden = *isNextHidden > 0 ? *isNextHidden : 1;
            switch (maneuver->m_lane) {
            case 11:
                return 51;
            case 24:
                return 57;
            case 25:
                *isNextHidden = 1;
                return 18;
            case 26:
                *isNextHidden = 1;
                return 51;
            case 10:
                if (next && isActive(next)) {
                    switch (next->m_lane) {
                    case 21:
                        return 53;
                    case 22:
                        return 55;
                    case 23:
                        *isNextHidden = 1;
                        return 51;
                    case 26:
                        *isNextHidden = 1;
                        return 51;
                    case 11:
                        return 51;
                    case 24:
                        return 57;
                    default:
                        traceUnknown(s_one, maneuver, next);
                        return 18;
                    }
                }
                traceUnknown(s_two, maneuver, next);
                return 18;
            case 0:
                if (next && isSignpostAnnounced(next)) {
                    if (next->m_kind == 11 && next->m_side == 1
                        && segment(&maneuver->m_exit)->m_distance >= segment(&next->m_entry)->m_distance) {
                        CSegmentKind kind(&next->m_segment);
                        if (isRamp(&kind)) {
                            traceUnknown(s_four, maneuver, next);
                            return 57;
                        }
                    }
                    traceUnknown(s_five, maneuver, next);
                }
                return 18;
            default:
                traceUnknown(s_three, maneuver, next);
                return 18;
            }
        default:
            return 15;
        }
    }
    return maneuver->m_kind == 18 ? 8 : 20;
}
