#include <errno.h>
#include <sched.h>
#include <string.h>
#include <hw/inout.h>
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
