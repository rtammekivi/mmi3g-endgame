#include <errno.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include "pcidma_priv.h"

typedef struct {
    pcidma_chan_t hdr;
    volatile uint32_t *regs;
    volatile int done;
    pcidma_next_t next;
    void *arg;
    const struct sigevent *event;
    uint32_t chcr;
} chan_t;

static pcidma_chan_t *alloc(unsigned chan, unsigned opts);
static void release(pcidma_chan_t *ch);
static int check(pcidma_chan_t *ch, int flags, int set);
static int start(pcidma_chan_t *ch, int flags, uint32_t src, uint32_t dst, uint32_t len, pcidma_next_t next,
                 void *arg, const struct sigevent *event);
static void reset(pcidma_chan_t *ch, int reinit);
static int status(pcidma_chan_t *ch);
static const struct sigevent *isr(void *area, int id);

static const pcidma_ops_t ops;
static const pcidma_hw_t hw;

static chan_t chans[4] = {
    { { 0, 0x2034, -1, &ops } },
    { { 1, 0x2033, -1, &ops } },
    { { 2, 0x2032, -1, &ops } },
    { { 3, 0x2031, -1, &ops } },
};

static __inline__ void program(chan_t *ch, uint32_t src, uint32_t dst, uint32_t len)
{
    volatile uint32_t *regs = ch->regs;

    regs[0] = dst;
    regs[1] = src;
    regs[2] = len & 0x3ffffff;
    regs[3] = ch->chcr | 1;
}

static int map_regs(void)
{
    volatile uint32_t *regs;
    int i;

    regs = mmap_device_memory(0, 64, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, 0xfe200180ULL);
    if (regs == MAP_FAILED) {
        i = errno;
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] mmap failed: %s", strerror(i));
        return i;
    }
    for (i = 0; i < 4; i++)
        chans[i].regs = regs + i * 4;
    return 0;
}

static pcidma_chan_t *alloc(unsigned chan, unsigned opts)
{
    chan_t *ch = &chans[chan];

    if (opts != 0 || chan > 3) {
        errno = EINVAL;
        return NULL;
    }
    if (ch->hdr.refcount) {
        errno = EBUSY;
        return NULL;
    }
    ch->done = 1;
    return &ch->hdr;
}

static void release(pcidma_chan_t *ch)
{
}

static int check(pcidma_chan_t *ch, int flags, int set)
{
    if (flags & ~0x253) {
        if (set)
            PCIDMA_LOG(_SLOG_ERROR, "[pcidma] unsupported/invalid options 0x%x", flags);
        return EINVAL;
    }
    if (set && (flags & 0x40))
        PCIDMA_LOG(_SLOG_WARNING, "[pcidma] PAHOLD used");
    return 0;
}

static int start(pcidma_chan_t *c, int flags, uint32_t src, uint32_t dst, uint32_t len, pcidma_next_t next,
                 void *arg, const struct sigevent *event)
{
    chan_t *ch = (chan_t *)c;
    int err;

    if ((err = check(c, flags, 1)) != 0)
        return err;
    if (pciDma_status(c) == 0)
        return EBUSY;
    if (len == 0 && next != NULL)
        len = next(arg, &src, &dst);
    if (((src | dst | len) & 3) != 0)
        return EINVAL;
    if (len - 1 > 0x3ffffff)
        return EINVAL;
    ch->next = next;
    ch->arg = arg;
    ch->event = event;
    ch->chcr = (next != NULL || event != NULL ? 0xc0 : 0x40) | (flags & 0x10 ? 0x20 : 0) | (flags & 0x40 ? 0x10 : 0) |
               (flags & 0x01 ? 0x04 : 0) | (flags & 0x02 ? 0x08 : 0);
    ch->done = 0;
    program(ch, src, dst, len);
    return 0;
}

static const struct sigevent *isr(void *area, int id)
{
    chan_t *ch = area;
    volatile uint32_t *regs = ch->regs;
    const struct sigevent *event;
    uint32_t ctrl = regs[3];
    uint32_t src;
    uint32_t dst;
    uint32_t len;

    if ((ctrl & 0x41) != 0x40)
        return NULL;
    if (ctrl & 0x100)
        ch->done = -1;
    else {
        if (ch->done == 0 && ch->next != NULL && (len = ch->next(ch->arg, &src, &dst)) != 0) {
            volatile uint32_t *r = ch->regs;
            uint32_t s = src;

            r[0] = dst;
            r[1] = s;
            r[2] = len & 0x3ffffff;
            r[3] = ch->chcr | 1;
            return NULL;
        }
        ch->done = 1;
    }
    ctrl = (ch->chcr | 0x40) & ~0x80;
    ch->chcr = ctrl;
    regs[3] = ctrl;
    event = ch->event;
    ch->event = NULL;
    ch->next = NULL;
    return event;
}

static int chan_status(chan_t *ch)
{
    int done = ch->done;
    uint32_t ctrl = ch->regs[3];

    if (done != 0 || (ctrl & 0x80) != 0)
        return done;
    if (ctrl & 0x100)
        return -1;
    if (ctrl & 0x40)
        return 1;
    return 0;
}

static int status(pcidma_chan_t *c)
{
    chan_t *ch = (chan_t *)c;
    int done;

    if ((done = chan_status(ch)) != 0)
        ch->done = done;
    return done;
}

static void reset(pcidma_chan_t *c, int reinit)
{
    chan_t *ch = (chan_t *)c;

    ch->regs[3] = (ch->chcr & ~0x40) | 2;
    if (reinit)
        ch->done = 1;
}

const pcidma_hw_t *_pcidma_setup_7751(void)
{
    int err;

    if ((err = map_regs()) == 0)
        return &hw;
    errno = err;
    return NULL;
}

static const pcidma_hw_t hw = { "SH7751R PCI DMA Controller", 4, alloc, NULL };

static const pcidma_ops_t ops = { 0, release, check, start, reset, status, NULL, isr, sizeof(chan_t) };
