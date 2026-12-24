/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
#pragma interface

extern "C" void *memcpy(void *to, const void *from, unsigned int size);

struct CManeuverPosition {
    int isValid() const __asm__("FUN_0822076c");

    char m_values[16];
};

struct CManeuverTurn {
    int m_values[1];
};

class CManeuver {
public:
    virtual void init();
    int isLast() __asm__("FUN_0822088c");
    int isFirst() __asm__("FUN_0822089e");
    const CManeuverPosition *getPosition() __asm__("FUN_082208d6");

    CManeuverTurn m_turn;
};

struct CTripDefinition;
class CWay;

void copyTurn(int *to, const CManeuverTurn *from) __asm__("FUN_0822243c");

class CManeuverFlags {
public:
    void set(int flag) __asm__("FUN_0820236c");

private:
    int m_flags[8];
};

class CManeuverTarget {
public:
    void setManeuver(CManeuver *maneuver, const CTripDefinition *trip, CWay *way) __asm__("FUN_082220a8");
    void setSegment(CManeuver *maneuver, CWay *way) __asm__("FUN_08220a08");
    int isRequested(int flag) __asm__("FUN_08202600");
    void updateWay(CManeuver *maneuver, const CTripDefinition *trip, CWay *way) __asm__("FUN_082214d4");
    void updateEnds(CManeuver *maneuver, const CTripDefinition *trip, CWay *way) __asm__("FUN_08220f7c");
    void updatePosition(CManeuver *maneuver, const CTripDefinition *trip, CWay *way) __asm__("FUN_08221fc0");
    void updateLength(CManeuver *maneuver, const CTripDefinition *trip, CWay *way) __asm__("FUN_0822097c");

private:
    int m_values[14];
    int m_turn[1035];
    CManeuverPosition m_position;
    int m_values2[419];
    CManeuverFlags m_changes;
};

void CManeuverTarget::setManeuver(CManeuver *maneuver, const CTripDefinition *trip, CWay *way)
{
    copyTurn(m_turn, &maneuver->m_turn);
    setSegment(maneuver, way);
    int isDone = 0;
    if (isRequested(143) && !maneuver->isLast() && !maneuver->isFirst() && maneuver->getPosition()->isValid()) {
        m_position = *maneuver->getPosition();
        m_changes.set(143);
        isDone = 1;
    }
    if (!isDone) {
        updateWay(maneuver, trip, way);
        updateEnds(maneuver, trip, way);
        updatePosition(maneuver, trip, way);
        updateLength(maneuver, trip, way);
    }
}
