/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CSegmentFlagsC1Ev=0x08295d98 */
#include "CRGRouteList.h"
#include "segmentPosition.h"

class CSegmentFlags {
public:
    CSegmentFlags();

    int isEmpty() const __asm__("FUN_0828c558");

    unsigned short m_bits;
};

struct SRouteSpan {
    CRGRouteList *m_list;
    int m_4[6];
    SSegmentPart m_from;
    int m_84[7];
    SSegmentPart m_to;
};

class CManeuverText {
public:
    void reset(int isValid) __asm__("FUN_082963a8");

    int m_0[68];
};

struct SManeuver {
    int m_0[376];
    int m_kind;
    int m_5e4[6];
    int m_warning;
    CManeuverText m_text;
    int m_hint;
    int m_side;
    int m_718[358];
    int m_first;
    int m_cb4[19];
    int m_last;
};

int collectFlags(const SRouteSpan *span, CSegmentFlags *flags) __asm__("FUN_08291bd0");
int warningSetting(int kind) __asm__("FUN_082b31e0");
int isLeftHand(CRGRouteList *list, int index) __asm__("FUN_08298cdc");
void setManeuverHints(const SRouteSpan *span, const int *mode, SManeuver *maneuver) __asm__("FUN_08291c50");

static inline int hasFlag(int flags, int flag)
{
    return flags & flag;
}

void setManeuverHints(const SRouteSpan *span, const int *mode, SManeuver *maneuver)
{
    if (!maneuver->m_hint) {
        CSegmentFlags flags;
        if (collectFlags(span, &flags) && !flags.isEmpty())
            maneuver->m_hint = 1;
    }
    const SSegmentPart *to = &span->m_to;
    if (hasFlag(to->m_restrictions, 0x2000000) && (maneuver->m_kind == 9 || maneuver->m_kind == 10) && !maneuver->m_hint)
        maneuver->m_hint = 1;
    if ((to->m_restrictions & 120) && !(span->m_from.m_restrictions & 120) && !maneuver->m_warning) {
        if (to->m_restrictions & 80)
            maneuver->m_warning = 8;
        else
            maneuver->m_warning = 9;
        maneuver->m_text.reset(1);
    }
    if (hasFlag(to->m_restrictions, 0x40000) && !hasFlag(span->m_from.m_restrictions, 0x40000) && !maneuver->m_hint)
        maneuver->m_hint = 2;
    if ((to->m_attributes & 7) == 7 && (span->m_from.m_attributes & 7) != 7 && !maneuver->m_hint)
        maneuver->m_hint = 3;
    if ((to->m_attributes & 7) == 6 && (span->m_from.m_attributes & 7) != 6 && !maneuver->m_hint)
        maneuver->m_hint = 3;
    if (hasFlag(to->m_restrictions, 0x20000) && !hasFlag(span->m_from.m_restrictions, 0x20000) && !maneuver->m_hint)
        maneuver->m_hint = 3;
    if (hasFlag(to->m_restrictions, 0x400) && !hasFlag(span->m_from.m_restrictions, 0x400) && !maneuver->m_warning) {
        maneuver->m_warning = 13;
        maneuver->m_text.reset(1);
        if (maneuver->m_hint == 1)
            maneuver->m_hint = 0;
    }
    if (hasFlag(to->m_restrictions, 0x200) && !hasFlag(span->m_from.m_restrictions, 0x200) && !maneuver->m_warning) {
        maneuver->m_warning = 14;
        maneuver->m_text.reset(1);
        if (maneuver->m_hint == 1)
            maneuver->m_hint = 0;
    }
    if (hasFlag(to->m_restrictions, 0x80000) && !hasFlag(span->m_from.m_restrictions, 0x80000) && !maneuver->m_warning) {
        maneuver->m_warning = 12;
        maneuver->m_text.reset(1);
    }
    if (hasFlag(to->m_restrictions, 0x8000000) && !hasFlag(span->m_from.m_restrictions, 0x8000000) && !maneuver->m_warning) {
        maneuver->m_warning = 1;
        maneuver->m_text.reset(1);
    }
    if (hasFlag(to->m_restrictions, 0x100) && !hasFlag(span->m_from.m_restrictions, 0x100) && !maneuver->m_warning
        && (warningSetting(3) == 32 || warningSetting(3) == 64)) {
        maneuver->m_warning = 18;
        maneuver->m_text.reset(1);
    }
    if (hasFlag(to->m_restrictions, 0x2000) && !hasFlag(span->m_from.m_restrictions, 0x2000) && !maneuver->m_warning) {
        maneuver->m_warning = 19;
        maneuver->m_text.reset(1);
    }
    if (*mode != 2 && *mode != 3 && !isLeftHand(span->m_list, maneuver->m_first) && isLeftHand(span->m_list, maneuver->m_last))
        maneuver->m_side = 3;
}
