#include <atomic.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
#include "fpga.h"

#define IRQ_VSYNC 0x1
#define IRQ_ENGINE 0x8
#define TRACE_CODE 0x100

const struct sigevent *fpga_isr(void *area, int id)
{
    fpga_t *fpga = area;
    volatile irq_regs_t *irq = fpga->regs.irq;
    unsigned pending = ~irq->mask & irq->status;

    if (pending & IRQ_VSYNC) {
        TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, TRACE_CODE, "vsync irq");
        irq->status = IRQ_VSYNC;
        atomic_add(fpga->adapter->vsyncCount, 1);
        return &fpga->vsyncEvent;
    }
    if (pending & IRQ_ENGINE) {
        TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, TRACE_CODE, "engine irq");
        irq->status = IRQ_ENGINE;
        return &fpga->engineEvent;
    }
    return NULL;
}
