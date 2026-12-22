/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN14CNavCoordinateC1Ev=0x0820827c _ZN13CBlockMessageC1Eiiii=0x08ed6608 */
#include "CHRINode.h"
#include "CRouteHandle.h"
#include "navTrace.h"

extern const char s_noWay[] __asm__("s_0941ff00");

class CBlockMessage {
public:
    CBlockMessage(int number, int type, int usage, int option);
    int id() const __asm__("FUN_08ed6644");

private:
    int m_data[4];
};

void *routeWay(int number) __asm__("FUN_08ecfe04");
int hasFlag(int flags, int flag) __asm__("FUN_081fdbc4");
void blockSegments(void *way, int routeNumber, int start, int end) __asm__("FUN_08ecea20");
int setUsage(int number, int usage) __asm__("FUN_08ecc7f0");
int setOption(int number, int option) __asm__("FUN_08ecc9e0");
int startWay(void *way, int option, int id) __asm__("FUN_08ecbf70");
int traceLevel(int module) __asm__("FUN_08e854cc");

int CHRIBlockedRoute::blockSegmentsInKDV(int flags, const CRouteHandle &handle, int start, int end, int distance,
                                         const CNavCoordinate &position, int trip, int segment, int changeCount)
{
    int isBlocked = 1;
    void *way = routeWay(m_way.number());
    if (way) {
        if (isValid()) {
            sendRemoved();
            invalidate();
        }
        blockSegments(way, handle.number(), start, end);
        setUsage(m_way.number(), m_usage);
        int option = 0;
        if (hasFlag(flags, 8192))
            option = 1;
        setOption(m_way.number(), option);
        if (hasFlag(flags, 16384))
            setUnblockInfo(-1, *(const SNavPosition *)&CNavCoordinate(), -1, -1, -1);
        else
            setUnblockInfo(distance, *(const SNavPosition *)&position, trip, segment, changeCount);
        CBlockMessage message(m_way.number(), 2, m_usage, option);
        startWay(way, traceLevel(19) > 1, message.id());
    } else {
        navTrace(hriWarning, s_noWay, m_way.number(), 0);
        isBlocked = 0;
    }
    return isBlocked;
}
