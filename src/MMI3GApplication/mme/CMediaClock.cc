/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBClockScopeC1Ev=0x08c7c4a8 _ZN13CHBClockScopeD1Ev=0x08c7c572 */

class CHBClockScope {
public:
    CHBClockScope();
    ~CHBClockScope();

private:
    int m_0[2];
};

void sleepFor(unsigned long long interval, unsigned limit, int flags) __asm__("FUN_08c7c6b8");

class CMediaClock {
public:
    void wait(unsigned limit) __asm__("FUN_0876d158");

private:
    int m_0;
    unsigned m_4;
};

void CMediaClock::wait(unsigned limit)
{
    CHBClockScope scope;
    sleepFor(m_4 * 1000ULL, limit, 0);
}
