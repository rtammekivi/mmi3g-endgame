#include <errno.h>
#include <pthread.h>
#include <string.h>
#include <sys/mman.h>
#include "bcmu.h"
#include "hblog.h"
#include "sysregs.h"

bcmu_t bcmu;
static pthread_t thread;
static pthread_attr_t attr;

int bcmu_attach(uint32_t base, uint32_t offset, int irq, int ack, int retry, int prio)
{
    int ret = -1;
    void *regs;
    int err;

    if (pci_handle != NULL) {
        regs = mmap_device_memory(NULL, 0x800, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_SHARED | MAP_PHYS,
                                  (uint32_t)pci_info.dev.CpuBaseAddress[0] + offset);
        if (regs != MAP_FAILED) {
            bcmu.regs = (uintptr_t)regs;
            bcmu.irq = irq;
            bcmu.ack = ack;
            bcmu.retry = retry;
            bcmu.prio = prio;
            if (pthread_attr_init(&attr) == 0) {
                if (pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE) == 0) {
                    err = pthread_create(&thread, &attr, bcmu_thread, &bcmu);
                    if (err == 0) {
                        ret = 0;
                        if (verbose > 2)
                            hb_error("Interrupt thread for BCM attached");
                    } else
                        hb_error("Interrupt thread create failed %d <%s>", err, strerror(err));
                } else {
                    hb_error("Setdetachstate failed");
                }
            } else {
                hb_error("Attribute init failed");
            }
        }
    }
    return ret;
}
