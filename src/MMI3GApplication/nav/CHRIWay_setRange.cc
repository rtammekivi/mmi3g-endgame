/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CHRINode.h"
#include "CRouteHandle.h"

int getRouteWay(int number) __asm__("FUN_08ecfe04");
void setVectorRange(int *range, int endOffset, int end, int startOffset) __asm__("FUN_08228410");
void setPreviousRange(int *range, int endOffset, int end, int startOffset) __asm__("FUN_08228424");
void setWayLength(CHRIWay *way, int length, int time) __asm__("FUN_08228510");
void setWayHandle(CHRIWay *way, CRouteHandle *handle) __asm__("FUN_08228540");

void CHRIWay::setRange(int number, int start, int startOffset, const int end, int endOffset)
{
    m_data[11] = start;
    int route = getRouteWay(number);
    if (route) {
        setVectorRange(&m_data[32], endOffset, end, startOffset);
        CRouteHandle handle;
        handle.open(route);
        int length = handle.length();
        setWayLength(this, length, handle.timeAt(63));
        setWayHandle(this, &handle);
    } else {
        setVectorRange(&m_data[32], endOffset, end, startOffset);
        setPreviousRange(&m_data[32], endOffset, end, startOffset);
        setWayLength(this, 1, 1);
    }
}
