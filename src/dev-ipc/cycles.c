#include <sys/neutrino.h>
#include <sys/syspage.h>

#define CYCLES() (SYSPAGE_ENTRY(qtime)->cycles_per_sec >> CLOCKCYCLES_INCR_BIT)

unsigned cyclesToMs(unsigned cycles) __asm__("FUN_0804dc20");
unsigned cyclesToMs(unsigned cycles)
{
    unsigned rate = CYCLES() / 1000;

    if (rate == 0)
        return 0;
    return cycles / rate;
}

unsigned cyclesToUs(unsigned cycles) __asm__("FUN_0804dc80");
unsigned cyclesToUs(unsigned cycles)
{
    unsigned rate = CYCLES() / 1000000;

    if (rate == 0)
        return 0;
    return cycles / rate;
}

unsigned cyclesToNs(unsigned cycles) __asm__("FUN_0804dce0");
unsigned cyclesToNs(unsigned cycles)
{
    unsigned rate = CYCLES() / 1000000000;

    if (rate == 0)
        return 0;
    return cycles / rate;
}
