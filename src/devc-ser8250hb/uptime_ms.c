#include "ser8250hb.h"

uint64_t uptime_ms(void)
{
	return (ClockCycles() - start_cycles) / (cycles_per_sec / 1000);
}
