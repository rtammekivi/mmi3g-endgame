#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/mman.h>
#include <hw/pci.h>
#include "pcidma_priv.h"

typedef struct {
    pcidma_chan_t hdr;
    volatile uint32_t *regs;
    volatile int done;
    pcidma_next_t next;
    void *arg;
    const struct sigevent *event;
    uint32_t ccr;
    uint32_t pcioff;
    uint32_t wboff;
} chan_t;

typedef struct {
    uint8_t b[8];
    uint32_t id;
} fpga_version_t;

static pcidma_chan_t *alloc(unsigned chan, unsigned opts);
static void release(pcidma_chan_t *ch);
static int check(pcidma_chan_t *ch, int flags, int set);
static int start(pcidma_chan_t *ch, int flags, uint32_t src, uint32_t dst, uint32_t len, pcidma_next_t next,
                 void *arg, const struct sigevent *event);
static void reset(pcidma_chan_t *ch, int reinit);
static int status(pcidma_chan_t *ch);
static void dump(pcidma_chan_t *ch);
static const struct sigevent *isr(void *area, int id);
static int read_version(volatile uint32_t *reg);
static const fpga_version_t *find_version(const fpga_version_t *tab);

static const pcidma_ops_t ops;

static const fpga_version_t compat[] = {
    { { 0x00, 0x00, 0x01, 0x00, 0x06, 0x09, 0x3a } }, { { 0x00, 0x00, 0x01, 0x00, 0x06, 0x19, 0x3a } },
    { { 0x00, 0x00, 0x01, 0x00, 0x06, 0x22, 0x2a } }, { { 0x40, 0x01, 0x00, 0x00, 0x06, 0x35, 0x2a } },
    { { 0x40, 0x01, 0x00, 0x07, 0x07, 0x28, 0x5a } }, { { 0 } },
};

static volatile uint32_t *regs = NULL;

#define CHAN(n)                                                                                                      \
    {                                                                                                                \
        {                                                                                                            \
            0x100 + (n), -1, -1, &ops                                                                                \
        }                                                                                                            \
    }

static chan_t chans[16] = {
    CHAN(0), CHAN(1), CHAN(2),  CHAN(3),  CHAN(4),  CHAN(5),  CHAN(6),  CHAN(7),
    CHAN(8), CHAN(9), CHAN(10), CHAN(11), CHAN(12), CHAN(13), CHAN(14), CHAN(15),
};

static int pci_handle = -1;

static fpga_version_t version;

static char hwname[128];

static pcidma_hw_t hw = { hwname, 0, alloc, NULL };

static const pcidma_ops_t ops = { 1, release, check, start, reset, status, dump, isr, sizeof(chan_t) };

static __inline__ void program(chan_t *ch, uint32_t dst, uint32_t src, uint32_t len)
{
    volatile uint32_t *r = ch->regs;
    uint32_t ccr = ch->ccr | (len & 0xffffff);

    r[1] = dst + ch->wboff;
    r[2] = src + ch->pcioff;
    r[0] = ccr & ~0x44000000;
    r[0] = ccr | 0x4000000;
}

static void *map_bar(unsigned flags, int vendor, int device, unsigned bar, uint32_t offset, uint32_t len,
                     struct pci_dev_info *info)
{
    void *hdl;
    void *p;

    if (pci_handle < 0 && (pci_handle = pci_attach(0)) < 0) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] pci_attach failed: %s", strerror(errno));
        return NULL;
    }
    memset(info, 0, sizeof(*info));
    info->VendorId = vendor;
    info->DeviceId = device;
    hdl = pci_attach_device(NULL, flags | PCI_INIT_ALL | PCI_INIT_ROM, 0, info);
    if (hdl == NULL) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] could not attach PCI device %04X:%04X: %s", info->VendorId, info->DeviceId,
                   strerror(errno));
        return NULL;
    }
    if (bar > 5 || ((volatile struct pci_dev_info *)info)->BaseAddressSize[bar] == 0) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] bar #%d %s", bar, bar > 5 ? "invalid" : "unmapped");
        errno = EINVAL;
        return NULL;
    }
    p = mmap_device_memory(0, len, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0,
                           ((volatile struct pci_dev_info *)info)->CpuBaseAddress[bar] + offset);
    if (p == MAP_FAILED) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] mmap failed: %s", strerror(errno));
        pci_detach_device(hdl);
        return NULL;
    }
    return p;
}

static int init(int vendor, int device, int bar, uint32_t offset)
{
    char modver[80];
    struct pci_dev_info info;
    const char *s;
    uint32_t rst;
    int n;
    int i;

    if (regs != NULL)
        return EBUSY;
    regs = map_bar(PCI_MASTER_ENABLE | PCI_SEARCH_VENDEV | PCI_SHARE, vendor, device, bar, offset, 0x800, &info);
    if (regs == NULL)
        return errno;
    if (bar != 0 || info.BaseAddressSize[1] != 0) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] unsupported configuration/FPGA");
        return EINVAL;
    }
    if ((bar = read_version(&regs[3])) != 0) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] could not determine FPGA module version");
        return bar;
    }
    n = regs[2] & 31;
    snprintf(modver, sizeof(modver), "module version %02X%02X%02X [mod.%02X rev. %d.%d.%d]", version.b[4],
             version.b[5], version.b[6], version.b[0], version.b[1], version.b[2], version.b[3]);
    if (find_version(compat) == NULL) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] Unknown or incompatible FPGA %s", modver);
        if ((s = getenv("PCIDMA_TEST_MODVER")) == NULL || strtoul(s, NULL, 16) != version.id)
            return ENOTSUP;
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] continuing anyway (developer/test option)");
    }
    if (n == 0 || n > 16) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] unexpected #of channels (%d, FPGA %s)", n, modver);
        return ENOTSUP;
    }
    for (i = 0; i < n; i++) {
        chans[i].regs = regs + 0x100 + i * 0x10;
        chans[i].hdr.irq = chans[i].regs[8];
        chans[i].wboff = -info.CpuBaseAddress[0];
        chans[i].pcioff = -info.CpuBmstrTranslation;
    }
    hw.nchan = n;
    snprintf(hwname, sizeof(hwname), "H/B FPGA DMA Controller, %s", modver);
    rst = regs[0];
    if (rst & 1) {
        regs[0] = rst & ~1;
        if (regs[0] & 1) {
            PCIDMA_LOG(_SLOG_ERROR, "[pcidma] RESET bit stuck");
            return EIO;
        }
    }
    PCIDMA_LOG(_SLOG_NOTICE, "[pcidma] FPGA (%d channels, %s) initialized; reset was %#x", n, modver, rst);
    return 0;
}

static pcidma_chan_t *alloc(unsigned chan, unsigned opts)
{
    chan_t *ch = &chans[chan];

    if (opts != 0 || chan >= (regs[2] & 31)) {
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
    return 0;
}

static int start(pcidma_chan_t *c, int flags, uint32_t src, uint32_t dst, uint32_t len, pcidma_next_t next, void *arg,
                 const struct sigevent *event)
{
    chan_t *ch = (chan_t *)c;
    uint32_t ccr;
    int err;

    if ((err = check(c, flags, 1)) != 0) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] _start _check_flags: %x", flags);
        return err;
    }
    if (pciDma_status(c) == 0) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] _start pciDma_status: %x");
        dump(c);
        return EBUSY;
    }
    if (len == 0 && next != NULL)
        len = next(arg, &src, &dst);
    if (((src | dst | len) & 3) != 0) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] _start alignment la %x, pa %x, cnt %d", src, dst, len);
        return EINVAL;
    }
    if (len - 1 > 0xfffffe) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] _start count %d", len);
        return EINVAL;
    }
    ch->next = next;
    ch->arg = arg;
    ch->event = event;
    ccr = (flags & 0x10 ? 0x48000000 : 0x58000000) | (flags & 0x40 ? 0 : 0x20000000) | (flags & 1 ? 0 : 0x80000000);
    ch->regs[5] = next != NULL || event != NULL;
    ch->ccr = ccr;
    ch->done = 0;
    {
        volatile uint32_t *r = ch->regs;
        uint32_t c = ch->ccr | (len & 0xffffff);
        uint32_t d = dst + ch->wboff;
        uint32_t s = src;

        r[1] = d;
        r[2] = s + ch->pcioff;
        r[0] = c & ~0x44000000;
        r[0] = c | 0x4000000;
    }
    return 0;
}

static const struct sigevent *isr(void *area, int id)
{
    chan_t *ch = area;
    volatile uint32_t *r = ch->regs;
    const struct sigevent *event;
    uint32_t st = r[6];
    uint32_t ccr;
    volatile uint32_t src;
    volatile uint32_t dst;
    uint32_t len;
    int done;
    pcidma_next_t next;

    if (st == 0)
        return NULL;
    r[6] = st;
    ccr = r[0];
    if (ccr & 0x4000000)
        return NULL;
    if (ccr & 0x1ffffff)
        done = -1;
    else {
        if (ch->done == 0 && (next = ch->next) != NULL &&
            (len = next(ch->arg, (uint32_t *)&src, (uint32_t *)&dst)) != 0) {
            program(ch, dst, src, len);
            return NULL;
        }
        done = 1;
    }
    ch->done = done;
    ccr = ch->ccr & ~0x40000000;
    ch->ccr = ccr;
    r[0] = ccr;
    event = ch->event;
    ch->event = NULL;
    ch->next = NULL;
    return event;
}

static __inline__ int chan_off(uint32_t ccr)
{
    return !(ccr & 0x40000000);
}

static __inline__ int chan_idle(uint32_t ccr)
{
    return !(ccr & 0x4000000);
}

static int chan_status(chan_t *ch)
{
    int done = ch->done;
    uint32_t ccr = ch->regs[0];
    int n = 10000;

    if (done != 0)
        return done;
    if (ccr & 0x1000000)
        return -1;
    if ((ccr & 0xffffff) == 0) {
        while ((ccr & 0x4000000) && --n) {
            nanospin_ns(1000);
            ccr = ch->regs[0];
        }
        if (chan_idle(ccr))
            return 1;
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] status(): CCR_OWN stuck");
        dump(&ch->hdr);
    }
    if (chan_off(ccr))
        return -1;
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
    volatile uint32_t *r = ch->regs;
    uint32_t ccr;
    int n = 10000;

    ch->event = NULL;
    r[5] = 0;
    ccr = r[0] & ~0x44000000;
    r[0] = ccr;
    ch->ccr = ccr;
    while ((r[0] & 0x4000000) && --n) {
        nanospin_ns(1000);
        r[0] = ccr;
    }
    if (n == 0) {
        PCIDMA_LOG(_SLOG_ERROR, "[pcidma] abort failed: %x", r[0]);
        dump(c);
    }
    if (reinit)
        ch->done = 1;
}

static void dump(pcidma_chan_t *c)
{
    static const char ccr_bits[] = "\177\020b\037DIR_WB2PCI\0b\036ENABLE\0b\035WBA_INCR\0b\034PCA_INCR\0"
                                   "b\033LAST_DESC\0b\032OWN\0b\030ERROR\0f\000\030LEN\0";
    chan_t *ch = (chan_t *)c;
    volatile uint32_t *r = ch->regs;
    char ccrbuf[128];
    uint32_t ccr = r[0];
    uint32_t wba = r[1];
    uint32_t pca = r[2];
    uint32_t nda = r[3];
    uint32_t cda = r[4];
    uint32_t ie = r[5];
    uint32_t st = r[6];
    uint32_t mask = r[7];
    uint32_t irq = r[8];

    PCIDMA_LOG(_SLOG_ERROR, "         CCR=%s WBA=%x PCA=%x NDA=%x CDA=%x",
               _pcidma_format_bitfield(ccr, ccr_bits, ccrbuf, sizeof(ccrbuf)), wba, pca, nda, cda);
    PCIDMA_LOG(_SLOG_ERROR, "         INT #%d: %c%c%c", irq, ie ? 'E' : '-', st ? 'S' : '-', mask ? 'M' : '-');
}

const pcidma_hw_t *_pcidma_setup_fpga(int vendor, int device, int bar, uint32_t offset)
{
    int err;

    if ((err = init(vendor, device, bar, offset)) == 0)
        return &hw;
    errno = err;
    return NULL;
}

static int read_version(volatile uint32_t *reg)
{
    uint8_t *b = version.b;
    int i;

    for (i = 0; i < 8; i++) {
        *reg = i;
        b[i] = *reg;
    }
    version.id = (version.b[4] << 16) | (version.b[5] << 8) | version.b[6];
    if (version.b[6] != 0 && version.b[6] != 0xff)
        return 0;
    return ESRCH;
}

static const fpga_version_t *find_version(const fpga_version_t *tab)
{
    const fpga_version_t *v = &version;

    for (; tab->b[6] != 0; tab++) {
        if (v->b[0] == tab->b[0] &&
            (*(const uint32_t *)&v->b[4] & 0xffffff) == (*(const uint32_t *)&tab->b[4] & 0xffffff))
            return tab;
    }
    return v->b[1] == 1 ? v : NULL;
}
