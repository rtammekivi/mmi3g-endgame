#include <errno.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <sys/mman.h>
#include <sys/neutrino.h>
#include <sys/rsrcdbmgr.h>
#include <hw/inout.h>
#include "pcidma_priv.h"
#include "pcidma_cpu.h"

pcidma_conf_t _pcidma_conf = { 10000, 8, 4 };

const char _QNX_info_pcidma[256] = "";

static const pcidma_hw_t *pcidma_hw[2];

static pcidma_module_info_t moduleInfo = { 0x03000301 };

int pciDma_init(int opcode, unsigned flags)
{
    const pcidma_hw_t *hw;
    unsigned verbose = flags & 7;
    int r;

    if (pcidma_hw[0])
        return EBUSY;
    _pcidma_conf.opcode = opcode;
    _pcidma_conf.severity = flags & 8;
    _pcidma_conf.verbose = verbose >= 2 ? verbose : 2;
    if ((hw = _pcidma_setup_cpu()) == NULL)
        return errno;
    pcidma_hw[0] = hw;
    moduleInfo.hw[0] = hw;
    while ((r = nanospin_calibrate(0)) != 0 && r != EINTR)
        ;
    if (r)
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] nanospin_calibrate failed: %s", strerror(r));
    return 0;
}

int pciDma_init_fpga(int opcode, unsigned flags, int vendor, int device, int bar, uint32_t offset)
{
    const pcidma_hw_t *hw;
    unsigned verbose = flags & 7;
    int err;
    int intr;

    if (pcidma_hw[0])
        return EBUSY;
    _pcidma_conf.opcode = opcode;
    _pcidma_conf.severity = flags & 8;
    _pcidma_conf.verbose = verbose >= 2 ? verbose : 2;
    if ((hw = _pcidma_setup_fpga(vendor, device, bar, offset)) == NULL)
        return errno;
    pcidma_hw[1] = hw;
    moduleInfo.hw[1] = hw;
    if ((err = pciDma_init(opcode, flags)) != 0)
        pciDma_fini();
    return err;
}

void pciDma_fini(void)
{
    unsigned i;

    for (i = 0; i < 2; i++) {
        if (pcidma_hw[i] == NULL)
            continue;
        if (pcidma_hw[i]->fini)
            pcidma_hw[i]->fini();
        pcidma_hw[i] = NULL;
        moduleInfo.hw[i] = NULL;
    }
    PCIDMA_LOG(_SLOG_NOTICE, "[pcidma] finished.");
}

const pcidma_module_info_t *pciDma_moduleInfo(void)
{
    return &moduleInfo;
}

pcidma_chan_t *pciDma_alloc(unsigned chan)
{
    return pciDma_alloc_opts(chan, 0);
}

pcidma_chan_t *pciDma_alloc_opts(unsigned chan, unsigned opts)
{
    unsigned module = chan >> 8;
    unsigned idx = chan & 0xff;
    unsigned mode = opts & 0xf0000000;
    unsigned flags = opts & 0x0fffffff;
    rsrc_request_t req;
    pcidma_chan_t *ch;
    int err;
    int intr;

    if (module > 1 || pcidma_hw[module] == NULL || (mode != 0 && mode != PCIDMA_OPT_POLL)) {
        errno = EINVAL;
        return NULL;
    }
    memset(&req, 0, sizeof(req));
    req.length = 1;
    req.start = chan;
    req.end = chan;
    req.flags = RSRCDBMGR_DMA_CHANNEL | RSRCDBMGR_FLAG_RANGE;
    if (rsrcdbmgr_attach(&req, 1) < 0)
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] rsrcdbmgr_attach(%#x) failed: %s [IGNORED]", idx, strerror(errno));
    ch = pcidma_hw[module]->alloc(idx, flags);
    err = errno;
    if (ch) {
        intr = mode != PCIDMA_OPT_POLL;
        ch->refcount++;
        ch->iid = -1;
        if (!intr)
            return ch;
        ch->iid = InterruptAttach(ch->irq, ch->ops->isr, ch, ch->ops->isr_size, _NTO_INTR_FLAGS_TRK_MSK);
        err = errno;
        if (ch->iid >= 0)
            return ch;
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] InterruptAttach(%d) failed: %s", ch->irq, strerror(err));
        ch->refcount--;
        ch->ops->release(ch);
    }
    rsrcdbmgr_detach(&req, 1);
    errno = err;
    return NULL;
}

void pciDma_release(pcidma_chan_t *ch)
{
    rsrc_request_t req;

    if (pciDma_status(ch) && ch->refcount) {
        ch->ops->release(ch);
        if (ch->iid >= 0) {
            InterruptDetach(ch->iid);
            ch->iid = -1;
        }
        ch->refcount--;
        memset(&req, 0, sizeof(req));
        req.length = 1;
        req.start = ch->chan;
        req.end = ch->chan;
        req.flags = RSRCDBMGR_DMA_CHANNEL | RSRCDBMGR_FLAG_RANGE;
        rsrcdbmgr_detach(&req, 1);
    }
}

int pciDma_checkFlags(pcidma_chan_t *ch, int flags)
{
    return ch->ops->check(ch, flags, 0);
}

int pciDma_useCpuBaseAddr(pcidma_chan_t *ch)
{
    return ch->ops->useCpuBaseAddr;
}

int pciDma_start(pcidma_chan_t *ch, int flags, uint32_t src, uint32_t dst, uint32_t len, const struct sigevent *event)
{
    if (event && ch->iid < 0)
        return ENOTSUP;
    return ch->ops->start(ch, flags, src, dst, len, NULL, 0, event);
}

int pciDma_startChain(pcidma_chan_t *ch, int flags, pcidma_next_t next, void *arg, const struct sigevent *event)
{
    if (ch->iid < 0)
        return ENOTSUP;
    return ch->ops->start(ch, flags, 0, 0, 0, next, arg, event);
}

int pciDma_status(pcidma_chan_t *ch)
{
    return ch->ops->status(ch);
}

void pciDma_abort(pcidma_chan_t *ch)
{
    ch->ops->reset(ch, 0);
}

void pciDma_reinit(pcidma_chan_t *ch)
{
    ch->ops->reset(ch, 1);
}

int pciDma_await(pcidma_chan_t *ch, unsigned timeout)
{
    unsigned ns;
    unsigned n;

    for (ns = 8; ns < 500; ns += ns) {
        if (pciDma_status(ch))
            return 0;
        nanospin_ns(ns * 1000);
    }
    for (n = 0;;) {
        if (pciDma_status(ch))
            return 0;
        if (timeout && ++n > timeout)
            return ETIMEDOUT;
        delay(1);
    }
}

static int transfer(pcidma_chan_t *ch, int flags, uint32_t src, uint32_t dst, uint32_t len, pcidma_next_t next,
                    void *arg)
{
    static const struct sigevent intrEvent = { SIGEV_INTR };
    int err;
    int intr;

    if (ch->iid < 0)
        return ENOTSUP;
    if ((err = ch->ops->start(ch, flags, src, dst, len, next, arg, &intrEvent)) != 0)
        return err;
    while ((err = InterruptWait_r(0, NULL)) == 0 && pciDma_status(ch) == 0)
        ;
    return err;
}

int pciDma_transfer(pcidma_chan_t *ch, int flags, uint32_t src, uint32_t dst, uint32_t len)
{
    return transfer(ch, flags, src, dst, len, NULL, 0);
}

int pciDma_transferChain(pcidma_chan_t *ch, int flags, pcidma_next_t next, void *arg)
{
    return transfer(ch, flags, 0, 0, 0, next, arg);
}

void pciDma_dumpState(pcidma_chan_t *ch, const char *tag)
{
    void (*dump)(pcidma_chan_t *) = ch->ops->dump;

    PCIDMA_LOG(_SLOG_ERROR, "[pcidma-%s] ch.#%02x: irq=%d iid=%d", tag ? tag : "DBG", ch->chan, ch->irq, ch->iid);
    if (dump)
        dump(ch);
}
