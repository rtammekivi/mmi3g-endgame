/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CISPos.h"

struct SHouseCorner {
    int m_x;
    int m_y;
    int m_level;

    void set(int x, int y) __asm__("FUN_0827c3b8");
};

class CHouseSearch {
public:
    int setArea(const SHouseCorner &minimum, const SHouseCorner &maximum) __asm__("FUN_0938bdb0");
    int setArea(int minimumX, int minimumY, int maximumX, int maximumY) __asm__("FUN_0938bde4");

private:
    int m_0[7];
    SHouseCorner m_minimum;
    SHouseCorner m_maximum;
};

int CHouseSearch::setArea(const SHouseCorner &minimum, const SHouseCorner &maximum)
{
    if (minimum.m_x > maximum.m_x || minimum.m_y > maximum.m_y)
        return 0;
    m_minimum = minimum;
    m_maximum = maximum;
    return 1;
}

int CHouseSearch::setArea(int minimumX, int minimumY, int maximumX, int maximumY)
{
    int isEmpty = minimumX > maximumX || minimumY > maximumY;
    if (isEmpty)
        return 0;
    m_minimum.set(minimumX, minimumY);
    m_maximum.set(maximumX, maximumY);
    return 1;
}
