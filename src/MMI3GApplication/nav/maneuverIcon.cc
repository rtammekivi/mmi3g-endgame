/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CManeuverIconC1EP11SIconColorsP10SIconTableS3_=0x082e9ea0 _ZN13CManeuverIconD1Ev=0x082e9eb4 */
#include "rgTrace.h"

struct SIconColors {
    int m_0[173];
};

struct SIconTable {
    int m_0[3];
};

struct SIconCrossing {
    int m_0;
};

struct SManeuverInfo {
    int m_0;
    unsigned int m_kind;
    short m_number;
};

class IManeuver {
public:
    virtual void v0() = 0;
    virtual void v4() = 0;
    virtual void v8() = 0;
    virtual void v12() = 0;
    virtual SManeuverInfo *info() = 0;
    virtual void v20() = 0;
    virtual void v24() = 0;
    virtual void v28() = 0;
    virtual void v32() = 0;
    virtual void v36() = 0;
    virtual void v40() = 0;
    virtual void v44() = 0;
    virtual void v48() = 0;
    virtual int heading() = 0;
};

class CManeuverIcon {
public:
    CManeuverIcon(SIconColors *colors, SIconTable *table, SIconTable *defaultTable);
    ~CManeuverIcon();

    void showNone() __asm__("FUN_082ea220");
    void showArrival() __asm__("FUN_082ea25c");
    void showUnknown(int kind) __asm__("FUN_082ea274");
    void showHeading(int heading, int kind) __asm__("FUN_082ea2f0");
    void showTurn(int angle) __asm__("FUN_082ea37c");
    void showStraight(int angle) __asm__("FUN_082ea3e8");
    void showFerry() __asm__("FUN_082ea454");
    void showLane(int angle, int isDouble) __asm__("FUN_082ea4a8");
    void showExit(int angle, int number) __asm__("FUN_082ea620");
    void showKeep(int angle, int isDouble) __asm__("FUN_082ea6b0");
    void showCrossing(int angle, int turn, IManeuver *maneuver, SIconCrossing *crossing) __asm__("FUN_082ea8b4");
    void showRoundabout(IManeuver *maneuver, SIconCrossing *crossing) __asm__("FUN_082eaae4");
    void showFork(IManeuver *maneuver, SIconCrossing *crossing) __asm__("FUN_082eac1c");

    int m_0[3];
};

class CManeuverIconSource {
public:
    void show(IManeuver *maneuver) __asm__("FUN_082bdb44");

    int m_0;
    SIconColors m_colors;
    SIconTable m_table;
    SIconCrossing m_crossing;
};

extern STraceChannel traceManeuver __asm__("d_09a32f08");
extern const char s_error[] __asm__("s_09466d48");

void CManeuverIconSource::show(IManeuver *maneuver)
{
    if (!maneuver->info())
        return;
    SManeuverInfo *info = maneuver->info();
    CManeuverIcon icon(&m_colors, &m_table, &m_table);
    switch (info->m_kind) {
    case 0:
        icon.showNone();
        break;
    case 20:
        icon.showArrival();
        break;
    case 5:
        icon.showTurn(192);
        break;
    case 6:
        icon.showTurn(64);
        break;
    case 7:
        icon.showStraight(192);
        break;
    case 8:
        icon.showStraight(0);
        break;
    case 9:
        icon.showStraight(64);
        break;
    case 14:
        icon.showTurn(192);
        break;
    case 19:
        icon.showTurn(64);
        break;
    case 13:
        icon.showExit(192, info->m_number - 1);
        break;
    case 18:
        icon.showExit(64, info->m_number - 1);
        break;
    case 52:
        icon.showKeep(192, 0);
        break;
    case 53:
        icon.showKeep(64, 0);
        break;
    case 54:
        icon.showKeep(192, 1);
        break;
    case 55:
        icon.showKeep(64, 1);
        break;
    case 56:
        icon.showLane(192, 1);
        break;
    case 57:
        icon.showLane(64, 1);
        break;
    case 50:
        icon.showLane(192, 0);
        break;
    case 51:
        icon.showLane(64, 0);
        break;
    case 11:
        icon.showCrossing(192, 32, maneuver, &m_crossing);
        break;
    case 10:
        icon.showCrossing(192, 64, maneuver, &m_crossing);
        break;
    case 12:
        icon.showCrossing(192, 96, maneuver, &m_crossing);
        break;
    case 16:
        icon.showCrossing(64, 32, maneuver, &m_crossing);
        break;
    case 15:
        icon.showCrossing(64, 64, maneuver, &m_crossing);
        break;
    case 17:
        icon.showCrossing(64, 96, maneuver, &m_crossing);
        break;
    case 2:
        icon.showHeading(maneuver->heading(), 0);
        break;
    case 45:
        icon.showFork(maneuver, &m_crossing);
        break;
    case 3:
        icon.showRoundabout(maneuver, &m_crossing);
        break;
    case 31:
        icon.showFerry();
        break;
    case 41:
        icon.showUnknown(0);
        break;
    default:
        rgTrace(&traceManeuver, s_error, maneuver->info()->m_kind);
        icon.showUnknown(0);
        break;
    }
}
