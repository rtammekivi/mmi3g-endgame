/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12CSGTimeClockD1Ev=0x089c5e68 */

class CSGTimeClock {
public:
    ~CSGTimeClock();
    void construct() __asm__("FUN_089c6244");

private:
    int m_result;
};

extern CSGTimeClock timeClock __asm__("d_09d08c44");

void staticInitSGTimeClock(int initialize, int priority) __asm__("FUN_089c5dd4");

void staticInitSGTimeClock(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        timeClock.construct();
    if (int now = priority == 0xffff && initialize == 0)
        timeClock.~CSGTimeClock();
}
