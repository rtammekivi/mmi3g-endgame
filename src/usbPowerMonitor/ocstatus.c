#include "usbPowerMonitor.h"

int overcurrent_status(void)
{
    uint32_t ohci1 = 0;
    uint32_t ohci2 = 0;
    uint32_t ehci = 0;
    int ret = 0;

    if (!registers_mapped)
        map_registers();
    switch (num_rootports) {
    case 1:
        ohci1 = in32(ohci1_port);
        ehci = in32(ehci_port);
        if ((ohci1 >> 8) & 1 || (ehci >> 12) & 1)
            ret = 1;
        break;
    case 2:
        ohci1 = in32(ohci1_port);
        ohci2 = in32(ohci2_port);
        ehci = in32(ehci_port);
        if ((ohci1 >> 8) & 1 || (ehci >> 12) & 1)
            ret = 1;
        break;
    }
    return ret;
}

void dbg_slogf(int code, int severity, unsigned level, const char *fmt, ...)
{
    int ret = 0;
    va_list ap;

    if (verbose >= level) {
        va_start(ap, fmt);
        ret = vslogf(code, severity, fmt, ap);
    }
}
