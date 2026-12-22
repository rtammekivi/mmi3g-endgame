#include <errno.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include "pcidma_priv.h"

typedef struct {
    pcidma_chan_t hdr;
    volatile uint32_t *regs;
    volatile uint16_t *dmaor;
    volatile int done;
    int swap;
    int ts;
    pcidma_next_t next;
    void *arg;
    const struct sigevent *event;
    uint32_t mode;
    uint32_t chcr;
} chan_t;

static pcidma_chan_t *alloc(unsigned chan, unsigned opts);
static void release(pcidma_chan_t *ch);
static int check(pcidma_chan_t *ch, int flags, int set);
static int start(pcidma_chan_t *ch, int flags, uint32_t src, uint32_t dst, uint32_t len, pcidma_next_t next,
                 void *arg, const struct sigevent *event);
static void reset(pcidma_chan_t *ch, int reinit);
static int status(pcidma_chan_t *ch);
static void dump(pcidma_chan_t *ch);
static const struct sigevent *isr(void *area, int id);

static const pcidma_ops_t ops;
static const pcidma_hw_t hw;

static chan_t chans[12] = { DMAC_CHANS };

static int warned = 0;

static __inline__ void program(chan_t *ch, uint32_t src, uint32_t dst, uint32_t len, int ts)
{
    volatile uint32_t *regs = ch->regs;

    regs[0] = dst;
    regs[1] = src;
    regs[2] = (len & 0x3ffffff) >> ts;
    regs[3] = ch->chcr;
    regs[3] = ch->chcr | 1;
}

static __inline__ void swap(volatile uint32_t *a, volatile uint32_t *b)
{
    uint32_t t = *a;

    *a = *b;
    *b = t;
}

static __inline__ int chan_off(uint32_t chcr)
{
    return !(chcr & 1);
}

static __inline__ int dmac_off(uint16_t dmaor)
{
    return !(dmaor & 1);
}

static int map_regs(void)
{
    int prot = PROT_READ | PROT_WRITE | PROT_NOCACHE;
    void *p;
    uintptr_t off;
    int i;

    p = mmap_device_memory(0, DMAC_SIZE, prot, 0, 0xfc808000ULL);
    off = (uintptr_t)p - 0xfc808000;
    if (p == MAP_FAILED) {
        i = errno;
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] mmap failed: %s", strerror(i));
        return i;
    }
    for (i = 0; i < 12; i++) {
        chans[i].regs = (volatile uint32_t *)((uintptr_t)chans[i].regs + off);
        chans[i].dmaor = (volatile uint16_t *)((uintptr_t)chans[i].dmaor + off);
    }
    return 0;
}

static pcidma_chan_t *alloc(unsigned chan, unsigned opts)
{
    chan_t *ch = &chans[chan];
    uint32_t mode;
    uint16_t dmaor;

    if (chan > 11) {
        errno = EINVAL;
        return NULL;
    }
    if (ch->hdr.refcount) {
        errno = EBUSY;
        return NULL;
    }
    mode = opts & 0xffffff;
    switch (opts >> 24) {
    case 0:
        if (mode != 0)
            goto inval;
        mode = 0x400;
        break;
    case 1:
        if (chan > 3 || (mode & 0xff3cff3f))
            goto inval;
        break;
    case 2:
    default:
    inval:
        errno = EINVAL;
        return NULL;
    }
    mode |= 0x40000000;
    ch->regs[3] = mode;
    ch->mode = mode;
    dmaor = *ch->dmaor;
    if (dmac_off(dmaor))
        *ch->dmaor = dmaor | 1;
    ch->done = 1;
    return &ch->hdr;
}

static void release(pcidma_chan_t *ch)
{
}

static int check(pcidma_chan_t *ch, int flags, int set)
{
    int bit = 1 << ((flags >> 8) & 7);

    if ((flags & ~0x7f3) != 0 || !(bit & 0x35)) {
        if (set)
            PCIDMA_LOG(_SLOG_ERROR, "[pcidma] unsupported/invalid options 0x%x", flags);
        return EINVAL;
    }
    return 0;
}

static const char chcr_bits[] = "\177\020b\036LCKN\0f\031\003RPT\0b\027DO\0b\026RL\0b\024TS2\0b\023HE\0"
                                "b\022HIE\0b\021AM\0b\020AL\0f\016\002DM\0f\014\002SM\0f\010\004RS\0"
                                "b\007DL\0b\006DS\0b\005TB\0f\003\002TS\0b\002IE\0b\001TE\0b\000DE\0";
static const char dmaor_bits[] = "\177\020f\014\002CMS\0f\010\002PR\0b\002AE\0b\001NMIF\0b\000DME\0";

static int start(pcidma_chan_t *c, int flags, uint32_t src, uint32_t dst, uint32_t len, pcidma_next_t next,
                 void *arg, const struct sigevent *event)
{
    static const uint32_t ts_bits[] = { 0, 0, 0x10, 0, 0x18, 0x100000 };
    chan_t *ch = (chan_t *)c;
    int swap = flags & 1;
    int ts = (flags >> 8) & 7;
    uint32_t chcr;
    uint32_t tmp;
    int err;

    if ((err = check(c, flags, 1)) != 0)
        return err;
    if (pciDma_status(c) == 0)
        return EBUSY;
    if (len == 0 && next != NULL)
        len = next(arg, &src, &dst);
    if (ts == 0) {
        uint32_t tmp = src | dst | len;

        if ((tmp & 31) == 0)
            ts = 5;
        else if ((tmp & 15) == 0)
            ts = 4;
        else if ((tmp & 3) == 0)
            ts = 2;
        else
            return EINVAL;
    }
    if (((src | dst | len) & ~(-1 << ts)) != 0)
        return EINVAL;
    if (len - 1 > 0x3ffffff)
        return EINVAL;
    ch->next = next;
    ch->arg = arg;
    ch->event = event;
    chcr = ch->mode | ts_bits[ts];
    if (next != NULL || event != NULL)
        chcr |= 4;
    if (swap) {
        if (!(flags & 0x80)) {
            if (!(flags & 0x40))
                chcr |= 0x4000;
        } else
            chcr |= 0x8000;
        if (!(flags & 0x20)) {
            if (!(flags & 0x10))
                chcr |= 0x1000;
        } else
            chcr |= 0x2000;
    } else {
        if (!(flags & 0x80)) {
            if (!(flags & 0x40))
                chcr |= 0x1000;
        } else
            chcr |= 0x2000;
        if (!(flags & 0x20)) {
            if (!(flags & 0x10))
                chcr |= 0x4000;
        } else
            chcr |= 0x8000;
    }
    ch->chcr = chcr;
    ch->done = 0;
    ch->swap = swap;
    ch->ts = ts;
    if (swap) {
        tmp = dst;
        dst = src;
        src = tmp;
    }
    program(ch, src, dst, len, ts);
    return 0;
}

static const struct sigevent *isr(void *area, int id)
{
    chan_t *ch = area;
    volatile uint32_t *regs = ch->regs;
    const struct sigevent *event;
    pcidma_next_t next;
    uint32_t src;
    uint32_t dst;
    uint32_t len;

    if (!(regs[3] & 2))
        return NULL;
    if (ch->done == 0 && (next = ch->next) != NULL && (len = next(ch->arg, &src, &dst)) != 0) {
        if (ch->swap)
            swap(&dst, &src);
        program(ch, src, dst, len, ch->ts);
        return NULL;
    }
    ch->done = 1;
    regs[3] = ch->chcr & ~2;
    event = ch->event;
    ch->event = NULL;
    ch->next = NULL;
    return event;
}

static int status(pcidma_chan_t *c)
{
    chan_t *ch = (chan_t *)c;
    uint32_t chcr = ch->regs[3];
    uint16_t dmaor = *ch->dmaor;
    int done = ch->done;
    int st;

    if (done != 0 || (chcr & 4))
        st = done;
    else if (dmaor & 6)
        st = -1;
    else if (chcr & 2)
        st = 1;
    else if (chan_off(chcr) || dmac_off(dmaor))
        st = -1;
    else
        st = 0;
    if ((dmaor & 7) != 1 && !warned) {
        PCIDMA_LOG(_SLOG_CRITICAL, "[pcidma] unexpected DMAOR value 0x%x", dmaor);
        pciDma_dumpState(c, NULL);
        warned = 1;
    }
    if (st)
        ch->done = st;
    return st;
}

static void reset(pcidma_chan_t *c, int reinit)
{
    chan_t *ch = (chan_t *)c;

    ch->regs[3] = ch->chcr & ~1;
    if (reinit)
        ch->done = 1;
}

static void dump(pcidma_chan_t *c)
{
    chan_t *ch = (chan_t *)c;
    volatile uint32_t *regs = ch->regs;
    char chcrbuf[128];
    char dmaorbuf[128];
    uint32_t sar = regs[0];
    uint32_t dar = regs[1];
    uint32_t tcr = regs[2];
    uint32_t chcr = regs[3];
    uint16_t dmaor = *ch->dmaor;

    PCIDMA_LOG(_SLOG_ERROR, "         CHCR=%s TCR=%x SAR=%x DAR=%x; DMAOR=%s",
               _pcidma_format_bitfield(chcr, chcr_bits, chcrbuf, sizeof(chcrbuf)), tcr, sar, dar,
               _pcidma_format_bitfield(dmaor, dmaor_bits, dmaorbuf, sizeof(dmaorbuf)));
}

const pcidma_hw_t *DMAC_SETUP(void)
{
    int err;

    if ((err = map_regs()) == 0)
        return &hw;
    errno = err;
    return NULL;
}

static const pcidma_hw_t hw = { DMAC_NAME, 12, alloc, NULL };

static const pcidma_ops_t ops = { 1, release, check, start, reset, status, dump, isr, sizeof(chan_t) };
