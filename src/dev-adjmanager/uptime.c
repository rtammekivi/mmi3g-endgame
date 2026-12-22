#include <sys/neutrino.h>
#include <sys/syspage.h>
#include "uptime.h"

extern _Uint64t startCycles __asm__("d_0804b610");
extern _Uint64t cyclesPerSec __asm__("d_0804b618");

void uptimeStart(void)
{
    cyclesPerSec = SYSPAGE_ENTRY(qtime)->cycles_per_sec;
    startCycles = ClockCycles();
}

_Uint64t uptimeMs(void)
{
    _Uint64t cycles = ClockCycles() - startCycles;

    return cycles / (cyclesPerSec / 1000);
}
