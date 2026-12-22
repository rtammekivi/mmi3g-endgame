/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const char s_calculateFailed[] __asm__("s_094246ac");
extern const char s_noTrail[] __asm__("s_094246f0");

struct CTrailPart {
    CTrailPart(const CTrailPart &part);

    int m_values[230];
};

class CTrail {
public:
    CTrailPart getStart() __asm__("FUN_0820cd38");
    CTrailPart getEnd() __asm__("FUN_0820d23c");
};

class CTrailList {
public:
    CTrail *getTrail(unsigned short id) __asm__("FUN_0820ca98");
};

struct CTrailInput {
    int m_header[1047];
    int m_positions[17];
    unsigned short m_trail;
};

CTrailList *getTrailList() __asm__("FUN_0820c9d8");
void readPositions(int target, int *positions, const int &count) __asm__("FUN_08222240");

class CMRDCalcTrail {
public:
    bool calculateMapRouteDisplayInfo(CTrailInput *input, int way) __asm__("FUN_0822ebf8");
    CTrailPart calculate(CTrailInput *input, int way, const CTrailPart &start, const CTrailPart &end)
        __asm__("FUN_0822ea9c");
    int hasFailed(int state) __asm__("FUN_0822dc18");

private:
    int m_values[2];
    int m_state;
    int m_value;
    int m_target;
};

bool CMRDCalcTrail::calculateMapRouteDisplayInfo(CTrailInput *input, int way)
{
    CTrail *trail = getTrailList()->getTrail(input->m_trail);
    if (trail) {
        readPositions(m_target, input->m_positions, 0);
        m_state = 0;
        calculate(input, way, trail->getStart(), trail->getEnd());
        if (hasFailed(m_state)) {
            navTrace(wayErrorTrace, s_calculateFailed);
            return false;
        }
        return true;
    }
    navTrace(wayErrorTrace, s_noTrail, input->m_trail);
    return false;
}
