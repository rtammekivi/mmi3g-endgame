/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN16CManeuverSectionC1ERKS_=0x08213fd4 */
#include "CWayPosition.h"

extern const unsigned short crossingOffset __asm__("d_09424870");

class IGuidanceReceiver;
struct CWayName;

struct CManeuverRequest {
    int m_values[1040];
    int m_event;
    int m_values2[3];
    char m_level;
};

class CManeuverSection {
public:
    CManeuverSection(const CManeuverSection &section);
    int getLane() const __asm__("FUN_08214716");

private:
    int m_values[7];
};

class CManeuverIterator {
public:
    int getDistance() __asm__("FUN_0821bff4");
    int getExit() __asm__("FUN_0821c02c");
    int getLevel(unsigned short offset) __asm__("FUN_0821c04a");
};

struct CManeuverPosition {
    int m_values[3];
    int m_way;
    int m_values2[10];
    int m_exit;
    int m_level;
    short m_value;
    char m_isReverse;
};

class CManeuver {
public:
    virtual void v0();
    virtual void v1();
    virtual void setSection(CManeuverSection section);
    int isValid() __asm__("FUN_082229b0");
    int getRoad() __asm__("FUN_0821e95c");
    void setPreviousRoad(int road) __asm__("FUN_0821f4d4");
    void setFollowing(int hasFollowing) __asm__("FUN_0821bf8c");
    void clearLinks() __asm__("FUN_082226e0");
    void setTurn(int way, int distance, int exit, int level) __asm__("FUN_08222ba4");
    void init(char type, int way, int distance, int exit, int level, const CWayName *name, int lane)
        __asm__("FUN_082229dc");
};

class CManeuverQueue {
public:
    void advance() __asm__("FUN_0821f978");

private:
    int m_values[2018];
};

class CManeuverOutput {
public:
    void sendJunction(const CManeuverRequest *request, IGuidanceReceiver *receiver, CManeuverIterator *iterator, int way,
                      const CManeuverSection &section, int unused, const CWayName *name,
                      const CManeuverPosition &previous, const CManeuverPosition &next) __asm__("FUN_08224584");
    int send(IGuidanceReceiver *receiver, int way, int event, int isPrevious) __asm__("FUN_082241e8");
    CManeuver *getCurrent() __asm__("FUN_082240b4");
    CManeuver *getFollowing() __asm__("FUN_082240cc");

private:
    int m_values[2];
    CManeuverQueue m_queue;
};

void CManeuverOutput::sendJunction(const CManeuverRequest *request, IGuidanceReceiver *receiver,
                                   CManeuverIterator *iterator, int way, const CManeuverSection &section, int unused,
                                   const CWayName *name, const CManeuverPosition &previous,
                                   const CManeuverPosition &next)
{
    getCurrent()->setTurn(previous.m_way | (previous.m_isReverse == 1), iterator->getDistance() - 1,
                          iterator->getExit() + next.m_exit, iterator->getLevel(crossingOffset) + next.m_level);
    if (getFollowing()->isValid()) {
        int road = getCurrent()->getRoad();
        getFollowing()->setPreviousRoad(road);
        getFollowing()->setFollowing(1);
        send(receiver, way, request->m_event, 1);
        getFollowing()->clearLinks();
    }
    m_queue.advance();
    getCurrent()->setSection(section);
    getCurrent()->init(request->m_level, next.m_way | (next.m_isReverse == 1), iterator->getDistance(),
                       iterator->getExit() + next.m_exit, iterator->getLevel(crossingOffset) + next.m_level, name,
                       section.getLane());
}
