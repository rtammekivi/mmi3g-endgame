#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/mman.h>
#include <sys/neutrino.h>
#include <sys/syspage.h>
#include <hw/pci.h>
#include "gf.h"
#include "../NvDspCodecs/pcipic/pcipic.h"

typedef struct _gf_context *gf_context_t;
int gf_context_create(gf_context_t *pcontext);
void gf_context_free(gf_context_t context);
int gf_context_set_surface(gf_context_t context, gf_surface_t surface);
void gf_context_set_fgcolor_native(gf_context_t context, gf_color_t color);
int gf_draw_begin(gf_context_t context);
void gf_draw_end(gf_context_t context);
int gf_draw_finish(gf_context_t context);
int gf_draw_rect(gf_context_t context, int x1, int y1, int x2, int y2);

#define DM642_VENDOR 0x104c
#define DM642_DEVICE 0x9065
#define NV18_VENDOR 0x10de
#define NV18_DEVICE 0x0187

#define REG_RSTSRC 0x00
#define REG_PCIIS 0x08
#define REG_PCIIEN 0x0c
#define REG_DSPMA 0x10
#define REG_PCIMA 0x14
#define REG_PCIMC 0x18
#define REG_CCNT 0x24
#define IS_MASTER_DONE 0x46
#define START_WRITE 1
#define START_MASK 7

#define PCI_REGS 0x400000
#define HOST_REGS 0x41f000
#define HOST_HSR 0xff0
#define HOST_DSPP 0xff8
#define TRCTL_REGS 0x430000

#define SDRAM 0x80000000u
#define WINDOW 0x400000u
#define CODE_START 0x80008f00u
#define CHUNK 0xff00u
#define PICTURE (800 * 480 * 3 / 2)
#define DEST_SIZE 0xa0000u
#define TIMEOUT_US 50000

#define SCHED_OBJECT 0x80817788u
#define SCHED_LONGEST 8280
#define SCHED_LONGEST_FAILED 8284
#define SCHED_DEBUG_PTR 8416
#define FREE_START 0x809eac00u
#define FREE_END 0x80f00000u
#define ROOM_END 0x80020000u
#define PICTURE_WAIT_US 30e6
#define CHECK_STEP 4099
#define BEAT_US 20000
#define READ_BLOCK 4096

struct sched_channel {
    uint8_t valid;
    uint8_t bits;
    uint16_t pad;
    uint32_t transfers;
    uint32_t errors;
    uint32_t rest[9];
};

struct sched_debug {
    uint32_t magic[2];
    uint32_t last_run;
    uint32_t transfers;
    uint32_t errors;
    uint32_t watchdog;
    uint32_t pad[3];
    uint8_t active;
    uint8_t pad2[3];
    struct sched_channel channel[32];
};

static volatile uint32_t *regs;
static volatile uint32_t *host_regs;
static volatile uint32_t *trctl;
static volatile uint8_t *window;
static volatile struct sched_debug *sched;
static uint32_t vram_base, vram_size;
static double cycles_per_us;
static volatile sig_atomic_t stopped;
static int allow_open;
static uint32_t idle_count;

static void stop(int sig)
{
    stopped = sig;
}

static unsigned now(void)
{
    return ClockCycles() >> CLOCKCYCLES_INCR_BIT;
}

static double us_since(unsigned t0)
{
    return (int)(now() - t0) / cycles_per_us;
}

static void phase(const char *what)
{
    printf("%s\n", what);
    fflush(stdout);
    fsync(STDOUT_FILENO);
}

static uint32_t reg(unsigned off)
{
    return regs[off / 4];
}

static volatile void *map_phys(uint32_t phys, unsigned size)
{
    void *p = mmap_device_memory(NULL, size, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_SHARED, phys);

    return p == MAP_FAILED ? NULL : p;
}

static void list_devices(void)
{
    unsigned dev, fn;

    printf("bus:dev.fn  id         command status latency  bars\n");
    for (dev = 0; dev < 32; dev++) {
        for (fn = 0; fn < 8; fn++) {
            uint32_t c[16];
            unsigned i;

            if (pci_read_config_bus(0, dev << 3 | fn, 0, 16, 4, c) != PCI_SUCCESS || (c[0] & 0xffff) == 0xffff ||
                !(c[0] & 0xffff)) {
                if (!fn)
                    break;
                continue;
            }
            printf("0:%02u.%u  %04x:%04x  %04x    %04x   %3u     ", dev, fn, c[0] & 0xffff, c[0] >> 16, c[1] & 0xffff,
                   c[1] >> 16, c[3] >> 8 & 0xff);
            for (i = 4; i < 10; i++)
                if (c[i])
                    printf(" %08x", c[i]);
            printf("%s\n", c[1] & 0x00200000 ? "  66 MHz capable" : "");
            if (!fn && !(c[3] & 0x00800000))
                break;
        }
    }
}

static int read_bars(unsigned vendor, unsigned device, uint32_t *bar)
{
    unsigned bus, devfn;

    if (pci_find_device(device, vendor, 0, &bus, &devfn) != PCI_SUCCESS)
        return -1;
    return pci_read_config_bus(bus, devfn, 0x10, 6, 4, bar) == PCI_SUCCESS ? 0 : -1;
}

static int attach(void)
{
    uint32_t dsp[6], gpu[6];
    unsigned i;

    if (read_bars(DM642_VENDOR, DM642_DEVICE, dsp) || read_bars(NV18_VENDOR, NV18_DEVICE, gpu)) {
        printf("DSP or graphics chip not found on the PCI bus\n");
        return -1;
    }
    for (i = 0; i < 2; i++)
        dsp[i] &= ~15u, gpu[i] &= ~15u;
    vram_base = gpu[1];
    vram_size = 128u << 20;
    window = map_phys(dsp[0], WINDOW);
    regs = map_phys(dsp[1] + PCI_REGS, 0x1000);
    host_regs = map_phys(dsp[1] + HOST_REGS, 0x1000);
    trctl = map_phys(dsp[1] + TRCTL_REGS, 0x1000);
    if (!window || !regs || !host_regs || !trctl) {
        printf("mapping the DSP failed: %s\n", strerror(errno));
        return -1;
    }
    printf("DSP window %08x, registers %08x; graphics memory %08x\n", dsp[0], dsp[1], vram_base);
    return 0;
}

static int find_sched(void)
{
    volatile uint32_t *p = (volatile uint32_t *)window;
    unsigned i;

    if ((host_regs[HOST_DSPP / 4] & 0x3ff) != SDRAM >> 22) {
        printf("DSP page register is %x, not %x: the window shows other memory\n", host_regs[HOST_DSPP / 4], SDRAM >> 22);
        return -1;
    }
    for (i = 0; i < (WINDOW - sizeof(*sched)) / 4; i++) {
        if (p[i] == 0x53434844 && p[i + 1] == 0x4c524454) {
            sched = (volatile struct sched_debug *)(p + i);
            return 0;
        }
    }
    printf("DSP transfer scheduler not found: is the DSP running?\n");
    return -1;
}

static uint32_t sched_dsp_address(void)
{
    return SDRAM + ((volatile uint8_t *)sched - window);
}

static unsigned open_channels(void)
{
    unsigned i, n = 0;

    for (i = 0; i < 32; i++)
        n += sched->channel[i].valid != 0;
    return n;
}

static uint32_t channel_transfers(void)
{
    uint32_t n = 0;
    unsigned i;

    for (i = 0; i < 32; i++)
        n += sched->channel[i].transfers;
    return n;
}

static void report(void)
{
    unsigned i;

    printf("RSTSRC %08x PCIIS %08x PCIIEN %08x PCIMC %08x CCNT %08x TRCTL %08x\n", reg(REG_RSTSRC), reg(REG_PCIIS),
           reg(REG_PCIIEN), reg(REG_PCIMC), reg(REG_CCNT), trctl[0]);
    printf("HSR %08x DSPP %08x\n", host_regs[HOST_HSR / 4], host_regs[HOST_DSPP / 4]);
    printf("scheduler at %08x: %u ms, %u transfers, %u errors, %u watchdog, active %u\n", sched_dsp_address(),
           sched->last_run, sched->transfers, sched->errors, sched->watchdog, sched->active);
    for (i = 0; i < 32; i++)
        if (sched->channel[i].valid)
            printf("channel %u open: %s, %u transfers, %u errors\n", i,
                   sched->channel[i].bits & 4 ? "DSP to unit" : "unit to DSP", sched->channel[i].transfers, sched->channel[i].errors);
}

static int engine_free(void)
{
    if ((host_regs[HOST_DSPP / 4] & 0x3ff) != SDRAM >> 22) {
        printf("another program moved the DSP window, nothing started\n");
        return 0;
    }
    if (open_channels() && !allow_open) {
        printf("the DSP is in use (%u open channels): stop media and Android Auto first\n", open_channels());
        return 0;
    }
    if (channel_transfers() != idle_count) {
        printf("the DSP is transferring its own data, nothing started\n");
        return 0;
    }
    if (sched->active || reg(REG_PCIMC) & START_MASK) {
        printf("a transfer is running, nothing started\n");
        return 0;
    }
    return 1;
}

static void clear_done(void)
{
    uint32_t done = reg(REG_PCIIS) & IS_MASTER_DONE;

    if (done)
        regs[REG_PCIIS / 4] = done;
}

static double transfer(uint32_t dsp, uint32_t pci, unsigned len)
{
    unsigned t0, t;
    double us;

    if (stopped || !engine_free())
        return -1;
    clear_done();
    regs[REG_DSPMA / 4] = dsp;
    regs[REG_PCIMA / 4] = pci;
    t0 = now();
    regs[REG_PCIMC / 4] = len << 16 | START_WRITE;
    while (reg(REG_PCIMC) & START_MASK) {
        if (us_since(t0) > TIMEOUT_US) {
            printf("transfer %08x to %08x stuck: PCIMC %08x CCNT %08x PCIIS %08x, flushed\n", dsp, pci, reg(REG_PCIMC),
                   reg(REG_CCNT), reg(REG_PCIIS));
            regs[REG_PCIMC / 4] = 0;
            clear_done();
            return -1;
        }
        for (t = now(); us_since(t) < 10;)
            ;
    }
    us = us_since(t0);
    if (reg(REG_CCNT) & 0xffff) {
        printf("transfer %08x to %08x ended early: CCNT %08x PCIIS %08x\n", dsp, pci, reg(REG_CCNT), reg(REG_PCIIS));
        clear_done();
        return -1;
    }
    clear_done();
    return us;
}

static unsigned compare(volatile uint32_t *dest, unsigned len)
{
    volatile uint32_t *src = (volatile uint32_t *)(window + (CODE_START - SDRAM));
    unsigned i, bad = 0;

    for (i = 0; i < len / 4; i++)
        bad += dest[i] != src[i];
    return bad;
}

static int speed(const char *what, volatile uint8_t *dest, uint32_t pci, unsigned pictures)
{
    unsigned n, at, bad = 0, done = 0;
    double sum = 0, min = 1e9, max = 0, us;

    memset((void *)dest, 0xa5, PICTURE);
    if (transfer(CODE_START, pci, 256) < 0 || compare((volatile uint32_t *)dest, 256) ||
        *(volatile uint32_t *)(dest + 256) != 0xa5a5a5a5) {
        printf("%s: the 256-byte trial did not arrive, stopping\n", what);
        return -1;
    }
    for (n = 0; n < pictures; n++) {
        us = 0;
        for (at = 0; at < PICTURE; at += CHUNK) {
            unsigned len = PICTURE - at < CHUNK ? PICTURE - at : CHUNK;

            double t = transfer(CODE_START, pci + at, len);

            if (t < 0)
                return -1;
            us += t;
        }
        sum += us;
        min = us < min ? us : min;
        max = us > max ? us : max;
        done++;
        delay(20);
    }
    for (at = 0; at < PICTURE; at += CHUNK)
        bad += compare((volatile uint32_t *)(dest + at), PICTURE - at < CHUNK ? PICTURE - at : CHUNK);
    printf("%s: %u pictures of %u bytes, %.2f ms average, %.2f min, %.2f max, %.1f MB/s, %u wrong words\n", what, done,
           PICTURE, sum / done / 1000, min / 1000, max / 1000, PICTURE / (sum / done), bad);
    return bad ? -1 : 0;
}

static volatile uint8_t *host_buffer(unsigned size, uint32_t *phys)
{
    void *p = mmap(NULL, size, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_PHYS | MAP_ANON | MAP_SHARED, NOFD, 0);
    off64_t at;
    size_t contig;

    if (p == MAP_FAILED || mem_offset64(p, NOFD, size, &at, &contig) == -1 || contig < size || at >> 32) {
        printf("no contiguous buffer of %u bytes: %s\n", size, strerror(errno));
        return NULL;
    }
    *phys = (uint32_t)at;
    return p;
}

static int speed_host(unsigned pictures)
{
    uint32_t phys;
    volatile uint8_t *p = host_buffer(DEST_SIZE, &phys);

    if (!p)
        return -1;
    printf("main memory buffer at %08x\n", phys);
    return speed("main memory", p, phys, pictures);
}

static int drawn_at(gf_context_t ctx, volatile uint32_t *p, int w, int h, uint32_t color)
{
    int i, bad = 0, n = 0;

    if (gf_draw_begin(ctx) != GF_ERR_OK)
        return 0;
    gf_context_set_fgcolor_native(ctx, color);
    gf_draw_rect(ctx, 0, 0, w - 1, h - 1);
    gf_draw_finish(ctx);
    gf_draw_end(ctx);
    for (i = 0; i < w * h; i += CHECK_STEP, n++)
        bad += (p[i] ^ color) & 0xffffff ? 1 : 0;
    bad += (p[w * h - 1] ^ color) & 0xffffff ? 1 : 0;
    if (bad)
        printf("drew %06x, %d of %d pixels differ\n", color, bad, n + 1);
    return !bad;
}

static int with_vram(int width, int height, unsigned need, int (*use)(volatile uint8_t *, uint32_t, unsigned, const char *),
                     unsigned pictures, const char *path)
{
    gf_dev_t gdev;
    gf_dev_info_t dinfo;
    gf_surface_t surf;
    gf_surface_info_t info;
    gf_context_t ctx = NULL;
    volatile uint8_t *p;
    uint32_t pci;
    int r = -1;

    if (gf_dev_attach(&gdev, GF_DEVICE_INDEX(0), &dinfo) != GF_ERR_OK) {
        printf("gf_dev_attach failed\n");
        return -1;
    }
    if (gf_surface_create(&surf, gdev, width, height, GF_FORMAT_BGRA8888, NULL,
                          GF_SURFACE_CREATE_CPU_LINEAR_ACCESSIBLE | GF_SURFACE_CREATE_PHYS_CONTIG |
                          GF_SURFACE_CREATE_2D_ACCESSIBLE) != GF_ERR_OK) {
        printf("no graphics surface\n");
        gf_dev_detach(gdev);
        return -1;
    }
    memset(&info, 0, sizeof(info));
    gf_surface_get_info(surf, &info);
    printf("surface %dx%d stride %d paddr %08x%08x\n", info.w, info.h, info.stride,
           (unsigned)(info.paddr >> 32), (unsigned)info.paddr);
    pci = (uint32_t)info.paddr;
    if (pci < vram_size)
        pci += vram_base;
    if (info.paddr >> 32 || info.stride != info.w * 4 || info.stride * info.h < need || pci < vram_base ||
        pci - vram_base > vram_size - info.stride * info.h || pci & 3) {
        printf("surface is not where a transfer may go, skipped\n");
        goto out;
    }
    p = map_phys(pci, info.stride * info.h);
    if (!p)
        goto out;
    if (gf_context_create(&ctx) != GF_ERR_OK || gf_context_set_surface(ctx, surf) != GF_ERR_OK) {
        printf("no graphics context\n");
        goto out;
    }
    if (!drawn_at(ctx, (volatile uint32_t *)p, info.w, info.h, 0x5a3c96) ||
        !drawn_at(ctx, (volatile uint32_t *)p, info.w, info.h, 0xa5c369)) {
        printf("address %08x is not the surface, skipped\n", pci);
        goto out;
    }
    printf("graphics memory buffer at %08x\n", pci);
    phase("surface checked");
    r = use(p, pci, pictures, path);
out:
    if (ctx)
        gf_context_free(ctx);
    gf_surface_free(surf);
    gf_dev_detach(gdev);
    return r;
}

static int speed_vram(volatile uint8_t *p, uint32_t pci, unsigned pictures, const char *path)
{
    return speed("graphics memory", p, pci, pictures);
}

static volatile void *dsp_ptr(uint32_t addr)
{
    return window + (addr - SDRAM);
}

static int window_ok(void)
{
    if ((host_regs[HOST_DSPP / 4] & 0x3ff) == SDRAM >> 22)
        return 1;
    printf("another program moved the DSP window\n");
    return 0;
}

static uint32_t room_sum(unsigned *used)
{
    volatile uint32_t *p = dsp_ptr(PCIPIC_CTL);
    unsigned i, n = (ROOM_END - PCIPIC_CTL) / 4;
    uint32_t sum = 0;

    *used = 0;
    for (i = 0; i < n; i++) {
        uint32_t v = p[i];

        sum = (sum << 1 | sum >> 31) ^ v;
        *used += v != 0;
    }
    return sum;
}

static int save(volatile uint8_t *p, unsigned size, const char *path)
{
    unsigned at, len;
    char buf[4096];
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (fd < 0) {
        printf("%s: %s\n", path, strerror(errno));
        return -1;
    }
    for (at = 0; at < size; at += len) {
        len = size - at < sizeof(buf) ? size - at : sizeof(buf);
        memcpy(buf, (void *)(p + at), len);
        if (write(fd, buf, len) != (int)len) {
            printf("%s: %s\n", path, strerror(errno));
            close(fd);
            return -1;
        }
        delay(2);
    }
    close(fd);
    return 0;
}

static int room(const char *path)
{
    volatile struct pcipic_state *state = dsp_ptr(PCIPIC_STATE);
    unsigned used, again;
    uint32_t sum;

    if (!window_ok())
        return -1;
    if (state->magic == PCIPIC_MAGIC) {
        printf("pcipic: %u pictures, %u sent, %u skipped, %u dropped, %u failed, longest %u ms\n", state->pictures,
               state->sent, state->skipped, state->dropped, state->failed, state->longest_ms);
        return 0;
    }
    sum = room_sum(&used);
    delay(1000);
    printf("no pcipic in this DSP image; %08x-%08x: %u words not zero, sum %08x, %s within a second\n", PCIPIC_CTL,
           ROOM_END, used, sum, room_sum(&again) == sum ? "unchanged" : "CHANGED");
    return path ? save(dsp_ptr(PCIPIC_CTL), ROOM_END - PCIPIC_CTL, path) : 0;
}

static int receive(volatile uint8_t *p, uint32_t pci, unsigned pictures, const char *path)
{
    volatile struct pcipic_ctl *ctl = dsp_ptr(PCIPIC_CTL);
    volatile struct pcipic_state *state = dsp_ptr(PCIPIC_STATE);
    volatile struct pcipic_status *status = (volatile struct pcipic_status *)(p + PCIPIC_BUFFERS * PCIPIC_BYTES);
    unsigned i, got = 0, missed = 0, unwritten = 0, run = 0, seq = 0, index = 0, wait, wait_sum = 0, wait_max = 0;
    unsigned failed = state->failed, dropped = state->dropped, skipped = state->skipped, t_last, t_beat, first = 0;
    double gap, gap_max = 0, total = 0;
    int ok = 1;

    memset((void *)p, 0xa5, PCIPIC_BUFFERS * PCIPIC_BYTES);
    memset((void *)status, 0, sizeof(*status));
    if (!window_ok())
        return -1;
    phase("asking the DSP for pictures");
    ctl->magic = 0;
    for (i = 0; i < PCIPIC_BUFFERS; i++)
        ctl->buffer[i] = pci + i * PCIPIC_BYTES;
    ctl->status = pci + PCIPIC_BUFFERS * PCIPIC_BYTES;
    ctl->beat++;
    ctl->magic = PCIPIC_MAGIC;
    t_last = t_beat = now();
    while (!stopped && got < pictures) {
        uint32_t s;

        if (us_since(t_beat) >= BEAT_US) {
            t_beat = now();
            if (!(ok = window_ok()))
                break;
            ctl->beat++;
        }
        delay(1);
        gap = us_since(t_last);
        s = status->seq;
        if (s == seq) {
            if (gap > PICTURE_WAIT_US) {
                printf("no picture for %.0f s\n", PICTURE_WAIT_US / 1e6);
                break;
            }
            continue;
        }
        t_last = now();
        if (!got)
            phase("first picture arrived");
        index = status->index;
        wait = status->started_ms - status->decoded_ms;
        if (index >= PCIPIC_BUFFERS) {
            printf("picture %u names buffer %u\n", s, index);
            ok = 0;
            break;
        }
        if (got) {
            missed += s - seq - 1;
            total += gap;
            gap_max = gap > gap_max ? gap : gap_max;
        } else {
            first = s;
        }
        seq = s;
        wait_sum += wait;
        wait_max = wait > wait_max ? wait : wait_max;
        got++;
    }
    if (window_ok())
        ctl->magic = 0;
    else
        ok = 0;
    delay(300);
    phase("pictures stopped");
    if (got && ok) {
        volatile uint32_t *w;

        index = status->index < PCIPIC_BUFFERS ? status->index : index;
        w = (volatile uint32_t *)(p + index * PCIPIC_BYTES);
        for (i = 0; i < PCIPIC_BYTES / 4; i++) {
            run = w[i] == 0xa5a5a5a5 ? run + 1 : 0;
            unwritten += run == 16 ? 16 : run > 16;
            if (i % (READ_BLOCK / 4) == 0)
                delay(2);
        }
        printf("%u pictures from number %u, %u not seen, %.1f a second, longest gap %.1f ms\n", got, first, missed,
               got > 1 ? (got - 1) / (total / 1e6) : 0, gap_max / 1000);
        printf("decoded to start of transfer: %.1f ms average, %u longest; transfer: %u ms longest since the DSP started\n",
               (double)wait_sum / got, wait_max, state->longest_ms);
        printf("last picture in buffer %u, %u words never written\n", index, unwritten);
    }
    printf("skipped %u, dropped %u, failed %u\n", state->skipped - skipped, state->dropped - dropped,
           state->failed - failed);
    if (got && ok && path && save(p + index * PCIPIC_BYTES, PCIPIC_BYTES, path))
        ok = 0;
    return got && ok && !unwritten && state->failed == failed ? 0 : -1;
}

static int receive_vram(unsigned pictures, const char *path)
{
    volatile struct pcipic_ctl *ctl = dsp_ptr(PCIPIC_CTL);
    volatile struct pcipic_state *state = dsp_ptr(PCIPIC_STATE);
    uint32_t beat;

    if (!window_ok())
        return -1;
    if (state->magic != PCIPIC_MAGIC) {
        printf("this DSP image cannot send pictures\n");
        return -1;
    }
    beat = ctl->beat;
    delay(PCIPIC_LEASE_MS + 100);
    if (ctl->beat != beat) {
        printf("another program receives the pictures\n");
        return -1;
    }
    phase("checking the surface");
    return with_vram(1024, 564, PCIPIC_BUFFERS * PCIPIC_BYTES + sizeof(struct pcipic_status), receive, pictures, path);
}

static void print_range(uint32_t from, uint32_t to, int filled, uint32_t fill)
{
    if (filled)
        printf("%08x-%08x filled with %08x\n", from, to, fill);
    else
        printf("%08x-%08x in use\n", from, to);
}

static int dump(uint32_t from, uint32_t to, const char *path)
{
    uint32_t phys, at, start = from, fill = 0;
    int kind = -1;
    volatile uint8_t *p = host_buffer(0x10000, &phys);
    char *copy = malloc(0x8000);
    int fd = -1, r = -1;

    if (!p || !copy)
        return -1;
    if (path && (fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644)) < 0) {
        printf("%s: %s\n", path, strerror(errno));
        return -1;
    }
    for (at = from; at < to; at += 0x8000) {
        unsigned len = to - at < 0x8000 ? to - at : 0x8000, i, same = 0;
        uint32_t first;

        if (transfer(at, phys, len) < 0)
            goto out;
        memcpy(copy, (void *)p, len);
        first = *(uint32_t *)copy;
        for (i = 0; i < len / 4; i++)
            same += ((uint32_t *)copy)[i] == first;
        if (path && write(fd, copy, len) != (int)len) {
            printf("%s: %s\n", path, strerror(errno));
            goto out;
        }
        if (kind != (same == len / 4) || (kind && first != fill)) {
            if (kind >= 0)
                print_range(start, at, kind, fill);
            start = at;
            kind = same == len / 4;
            fill = first;
        }
    }
    print_range(start, to, kind, fill);
    r = 0;
out:
    if (fd >= 0)
        close(fd);
    free(copy);
    return r;
}

static int memory(const char *path)
{
    uint32_t phys;
    volatile uint8_t *p = host_buffer(0x10000, &phys);
    volatile uint32_t *o = (volatile uint32_t *)p;

    if (!p || transfer(SCHED_OBJECT, phys, 8420) < 0)
        return -1;
    if (o[SCHED_DEBUG_PTR / 4] == sched_dsp_address())
        printf("longest DSP transfer so far: %u ms, longest failed: %u ms\n", o[SCHED_LONGEST / 4],
               o[SCHED_LONGEST_FAILED / 4]);
    else
        printf("scheduler object not at %08x (debug pointer %08x)\n", SCHED_OBJECT, o[SCHED_DEBUG_PTR / 4]);
    return dump(FREE_START, FREE_END, path);
}

static void usage(void)
{
    printf("usage: pciprobe [-s] [-m] [-r] [-f] [-n pictures] [-o file]\n"
           "  no option  list the PCI devices and the DSP's transfer state, writes nothing to the DSP;\n"
           "             -o saves the memory pcipic would use\n"
           "  -s         time the DSP writing pictures to main memory, then to graphics memory\n"
           "  -m         read the DSP memory that looks unused, -o saves it\n"
           "  -r         receive decoded pictures from a DSP image with pcipic, -o saves the last one (4:2:2 planar)\n"
           "  -f         accept open DSP channels as long as they carry nothing\n"
           "  -n         pictures for -s and -r, 50 by default\n");
}

int main(int argc, char **argv)
{
    int c, do_speed = 0, do_memory = 0, do_receive = 0, pictures = 50, r = 0;
    const char *path = NULL;

    setvbuf(stdout, NULL, _IOLBF, 0);
    while ((c = getopt(argc, argv, "smrfn:o:")) != -1) {
        switch (c) {
        case 's':
            do_speed = 1;
            break;
        case 'm':
            do_memory = 1;
            break;
        case 'r':
            do_receive = 1;
            break;
        case 'f':
            allow_open = 1;
            break;
        case 'n':
            pictures = atoi(optarg);
            break;
        case 'o':
            path = optarg;
            break;
        default:
            usage();
            return 2;
        }
    }
    if (pictures < 1 || pictures > 5000 || optind != argc || (do_receive && (do_speed || do_memory))) {
        usage();
        return 2;
    }
    cycles_per_us = (int)(SYSPAGE_ENTRY(qtime)->cycles_per_sec >> CLOCKCYCLES_INCR_BIT) / 1e6;
    signal(SIGINT, stop);
    signal(SIGTERM, stop);
    signal(SIGHUP, stop);
    signal(SIGPIPE, stop);
    if (ThreadCtl(_NTO_TCTL_IO, 0) == -1 || pci_attach(0) == -1) {
        printf("no access to the PCI bus: %s\n", strerror(errno));
        return 1;
    }
    list_devices();
    if (attach() || find_sched())
        return 1;
    report();
    if (do_receive)
        r = receive_vram(pictures, path);
    else
        r = room(do_speed || do_memory ? NULL : path);
    if (do_memory || do_speed) {
        idle_count = channel_transfers();
        delay(1000);
    }
    if (do_memory)
        r |= memory(path);
    if (do_speed && !r)
        r |= speed_host(pictures);
    if (do_speed && !r)
        r |= with_vram(512, 320, PICTURE + 4, speed_vram, pictures, NULL);
    if (do_memory || do_speed || do_receive)
        report();
    return r ? 1 : 0;
}
