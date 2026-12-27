#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <string.h>
#include <hw/inout.h>
#include <sys/mman.h>
#include <sys/neutrino.h>
#include <sys/siginfo.h>
#include "bcmu.h"
#include "hblog.h"
#include "sysregs.h"

#define BCMU_ENABLE 0x00
#define BCMU_MODE 0x04
#define BCMU_STATUS 0x08
#define BCMU_MASK 0x0c
#define BCMU_VERSION 0x10
#define BCMU_ADDRESS 0x14
#define BCMU_MASTER 0x18

static struct sigevent event;
static pthread_t thread;
static pthread_attr_t attr;

int bcmu_attach(uint32_t base, uint32_t offset, int irq, int ack, int retry, int prio)
{
    int ret = -1;
    void *regs;
    uint64_t phys;
    int err;

    if (pci_handle != NULL) {
        phys = pci_info.dev.CpuBaseAddress[0];
        phys += offset;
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

void *bcmu_thread(void *arg)
{
    bcmu_t *bcm = arg;
    int id;
    uint32_t enable;
    uint32_t status;
    uint32_t pending;
    uint32_t address;
    uint32_t master;
    uint8_t major;
    uint8_t minor;
    uint8_t patch;
    int run = 1;

    if (bcm != NULL) {
        enable = 0;
        if (bcm->ack) {
            enable = 1;
            if (verbose > 2)
                hb_error("Enabling BCMU ACK error");
        }
        if (bcm->retry) {
            enable |= 2;
            if (verbose > 2)
                hb_error("Enabling BCMU RTY error");
        }
        out32(bcm->regs + BCMU_ENABLE, enable);
        out32(bcm->regs + BCMU_MODE, 3);
        out32(bcm->regs + BCMU_STATUS, 0xffffffff);
        out32(bcm->regs + BCMU_MASK, 0xfffffffc);
        memset(&event, 0, sizeof(event));
        event.sigev_notify = SIGEV_INTR;
        if (verbose > 2)
            hb_error("Attaching BCMU Interrupt %d", bcm->irq);
        id = InterruptAttachEvent(bcm->irq, &event, _NTO_INTR_FLAGS_TRK_MSK);
        if (id == -1) {
            hb_error("InterruptAttachEvent failed <%s>", strerror(errno));
        } else {
            if (verbose > 2)
                hb_error("BCMU InterruptThread running");
            if (setprio(0, bcmu.prio) == -1)
                hb_error("Setting priority to 63 failed <%s>, staying at prio %d", strerror(errno), -1);
            while (run) {
                if (InterruptWait(0, NULL) != -1) {
                    status = in32(bcm->regs + BCMU_STATUS);
                    address = in32(bcm->regs + BCMU_ADDRESS);
                    master = in32(bcm->regs + BCMU_MASTER);
                    out32(bcm->regs + BCMU_VERSION, 1);
                    major = in8(bcm->regs + BCMU_VERSION);
                    out32(bcm->regs + BCMU_VERSION, 2);
                    minor = in8(bcm->regs + BCMU_VERSION);
                    out32(bcm->regs + BCMU_VERSION, 3);
                    patch = in8(bcm->regs + BCMU_VERSION);
                    if (status) {
                        pending = status;
                        if (status & 1) {
                            pending &= ~1;
                            hb_error("WB Acknowledge error interrupt received");
                            if (major != 1 || patch <= 3 || (address == 0 && master == 0)) {
                                hb_error("WB no BCMU diagnosis feature available");
                                hb_error("WB please upgrade FPGA version");
                            } else {
                                hb_error("WB found BCMU Version :  %02d.%02d.%02d  ", major, minor, patch);
                                hb_error("WB Acknowledge unsupported adress access at <0x%08lX> ", address);
                                hb_error("WB Acknowledge error caused by Master ID  <0x%08lX> ", master);
                            }
                        }
                        if (status & 2) {
                            pending &= ~2;
                            hb_error("WB Retry error interrupt received");
                        }
                        if (pending)
                            hb_error("WB Unknown error interrupt <0x%08lX> received", pending);
                        out32(bcm->regs + BCMU_STATUS, status);
                    }
                    if (InterruptUnmask(bcm->irq, id) == -1) {
                        hb_error("InterruptUnmask failed <%s>", strerror(errno));
                        break;
                    }
                } else {
                    hb_error("InterruptWait failed <%s>", strerror(errno));
                    run = 0;
                }
            }
        }
        if (verbose > 2)
            hb_error("InterruptThread terminated");
    } else {
        hb_error("Internal error, Interruptthread cannot be started");
    }
    return NULL;
}
