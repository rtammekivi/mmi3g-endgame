/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN13CNavRouteListD1Ev=0x0821e9f4 */
#pragma interface

class CNavRouteList {
public:
    ~CNavRouteList();
};

class CRouteCalculator {
public:
    void construct() __asm__("FUN_08287bc0");
    ~CRouteCalculator() {}

private:
    char m_state[1528];
    CNavRouteList m_routes;
};

extern CRouteCalculator routeCalculator __asm__("d_09cc65b4");

void staticInitRouteCalculator(int initialize, int priority) __asm__("FUN_082c1148");

void staticInitRouteCalculator(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        routeCalculator.construct();
    if (int now = priority == 0xffff && initialize == 0)
        routeCalculator.~CRouteCalculator();
}
