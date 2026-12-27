#include "../NvDspCodecs/pcipic/pcipic.h"

#define PROT_RW_NOCACHE 0xb00
#define MAP_SHARED 1

#define DSP_BASE 0x80000000u
#define DSP_WINDOW 0x400000u
#define DSP_PAGE 0x200u
#define DSPP_PAGE 0x41f000u
#define DSPP_OFFSET 0xff8u
#define LUMA (PCIPIC_WIDTH * PCIPIC_HEIGHT)
#define CHROMA (LUMA / 2)
#define STATUS_AT (PCIPIC_BUFFERS * PCIPIC_BYTES)
#define TEST_AT (STATUS_AT + 128)
#define PACK_AT (STATUS_AT + 256)
#define BEAT_MS 20
#define HOLD_MS 150
#define RETRY_MS 1000
#define PIECE_MS 40

struct nv_fifo {
    void *dev;
    int chid;
    void *ch;
    char padc[20 - 12];
    int put;
    int free;
    unsigned *buf;
};

struct nvma_sync_ops {
    void *pad0[2];
    void (*set_dst)(struct nv_fifo *f, void *s, int v);
    int (*release)(struct nv_fifo *f, void *s);
};

struct nvma_dev;
struct nvma_surf;
struct nvma_buf;

struct nvma_dev {
    char pad0[172];
    void (*blit)(struct nv_fifo *f, struct nvma_buf *b, unsigned short pitch, struct nvma_surf *s, unsigned short w,
                 unsigned short h, int interlaced);
    char padb0[0x2d8 - 176];
    char *base;
    char pad2dc[0x2fc - 0x2dc];
    struct nvma_sync_ops sync;
};

struct nvma_surf {
    char pad0[20];
    int state;
    char pad18[28 - 24];
    struct nvma_dev *dev;
    char pad20[36 - 32];
    unsigned short w;
    unsigned short h;
    char pad28[88 - 40];
    char sync[4];
};

struct nvma_vip {
    char pad0[32];
    struct nvma_dev *dev;
    unsigned short w;
    unsigned short h;
    char pad28[68 - 40];
    struct nv_fifo *fifo;
    unsigned short pitch;
};

struct nvma_buf {
    unsigned char used;
    char pad1[3];
    unsigned offset;
    unsigned x8;
    unsigned x12;
    unsigned x16;
    unsigned x20;
};

struct nvma_mem_ops {
    void *pad0[6];
    int (*alloc)(struct nvma_dev *dev, int type, unsigned size, struct nvma_buf *b);
    void *pad1c;
    int (*release)(struct nvma_dev *dev, struct nvma_buf *b);
};

struct nv_fifo_ops {
    void *pad0[4];
    int (*create_obj)(void *dev, int chid, int cls, int *handle);
};

struct nvdsp_dev {
    int refs;
    unsigned reg_phys;
    unsigned reg_size;
    int x0c;
    unsigned reg_base;
    unsigned fb_phys;
    unsigned fb_size;
};

struct nvdsp_client {
    int id;
    int sub;
    int fd;
    int fds[20];
    int opens;
    unsigned flags;
    void *maps;
    struct nvdsp_dev *dev;
    struct nvdsp_client *next;
};

extern struct nvma_mem_ops nvma_mem_ops_obj __asm__("d_082c53f8");
extern struct nv_fifo_ops nv_fifo_ops_obj __asm__("d_082c5438");
extern struct nvdsp_client *nvdsp_clients __asm__("d_08382160");

void nv_fifo_wait(struct nv_fifo *f, int n) __asm__("FUN_081518e0");
void nv_fifo_kick(struct nv_fifo *f) __asm__("FUN_081519a0");
unsigned long long nv_fifo_fence(struct nv_fifo *f) __asm__("FUN_0814b960");

int clock_gettime(int id, void *ts);
unsigned delay(unsigned ms);
int sprintf(char *s, const char *fmt, ...);
void *memset(void *d, int c, unsigned n);
void *mmap_device_memory(void *a, unsigned len, int prot, int flags, unsigned long long phys);
int munmap(void *a, unsigned len);
int mem_offset64(const void *a, int fd, unsigned len, long long *off, unsigned *contig);
void iom_dbg_line(const char *line, int len);

extern int aa_vpci;

int aa_pci_read(struct nvma_vip *v, struct nvma_surf *s, unsigned long long *ts, void *dst, unsigned len);
int aa_pci_holds(void);
void aa_pci_unbind(struct nvma_dev *dev);

static struct {
    volatile struct pcipic_ctl *ctl;
    volatile struct pcipic_state *state;
    volatile unsigned *dspp;
    volatile struct pcipic_status *status;
    struct nvma_dev *dev;
    struct nv_fifo *fifo;
    struct nvma_buf mem;
    struct nvma_buf pack;
    unsigned pitch;
    unsigned vram;
    unsigned bus;
    unsigned seq;
    unsigned beat_ms;
    unsigned retry_ms;
    unsigned last_ms;
    unsigned stat_ms;
    unsigned shown, missed, held, gap;
    int bad;
    int on;
    int armed;
} p;

static unsigned mono_ms(void)
{
    long ts[2];
    clock_gettime(2, ts);
    return (unsigned)ts[0] * 1000 + ts[1] / 1000000;
}

static void fail(const char *why)
{
    char line[96];
    iom_dbg_line(line, sprintf(line, "vpci off: %s\n", why));
    p.bad = 1;
}

static void method(struct nv_fifo *f, unsigned m, int n)
{
    if (f->free <= n)
        nv_fifo_wait(f, n);
    f->buf[f->put++] = n << 18 | 2 << 13 | m;
    f->free -= n + 1;
}

static void copy(struct nv_fifo *f, unsigned src, unsigned dst, int spitch, int dpitch, int len, int lines, int step)
{
    method(f, 0x30c, 8);
    f->buf[f->put++] = src;
    f->buf[f->put++] = dst;
    f->buf[f->put++] = spitch;
    f->buf[f->put++] = dpitch;
    f->buf[f->put++] = len;
    f->buf[f->put++] = lines;
    f->buf[f->put++] = step << 8 | 1;
    f->buf[f->put++] = 0;
}

static void finish(struct nv_fifo *f)
{
    unsigned fence = nv_fifo_fence(f);
    method(f, 0x50, 1);
    f->buf[f->put++] = fence;
    nv_fifo_kick(f);
}

static int map_dsp(void)
{
    struct nvdsp_client *c;
    for (c = nvdsp_clients; c; c = c->next) {
        struct nvdsp_dev *d = c->dev;
        char *w, *r;
        if (!d || d->fb_size != DSP_WINDOW || !d->fb_phys || d->reg_size < DSPP_PAGE + 0x1000)
            continue;
        r = mmap_device_memory(0, 0x1000, PROT_RW_NOCACHE, MAP_SHARED, d->reg_phys + DSPP_PAGE);
        if (r == (char *)-1)
            continue;
        w = mmap_device_memory(0, 0x1000, PROT_RW_NOCACHE, MAP_SHARED,
                               d->fb_phys + ((PCIPIC_CTL - DSP_BASE) & ~0xfffu));
        if (w == (char *)-1) {
            munmap(r, 0x1000);
            continue;
        }
        p.dspp = (volatile unsigned *)(r + DSPP_OFFSET);
        p.ctl = (volatile struct pcipic_ctl *)(w + (PCIPIC_CTL & 0xfff));
        p.state = (volatile struct pcipic_state *)(w + (PCIPIC_STATE & 0xfff));
        return 1;
    }
    return 0;
}

static int page_ok(void)
{
    return (*p.dspp & 0x3ff) == DSP_PAGE;
}

static int get_vram(struct nvma_dev *dev, unsigned pitch)
{
    unsigned size = PACK_AT + pitch * PCIPIC_HEIGHT;
    struct nvma_buf b;
    long long phys;
    unsigned contig;
    if (p.dev == dev && p.pitch == pitch)
        return 1;
    if (p.dev || pitch < PCIPIC_WIDTH * 2) {
        fail("the capture changed");
        return 0;
    }
    memset(&b, 0, sizeof b);
    if (!nvma_mem_ops_obj.alloc(dev, 7, size, &b)) {
        fail("no graphics memory");
        return 0;
    }
    if (mem_offset64(dev->base + b.offset, -1, size, &phys, &contig) == -1 || contig < size || phys >> 32 ||
        (((unsigned)phys - b.offset) & 0x7ffffff) || (b.offset & 255)) {
        fail("graphics memory has no bus address");
        return 0;
    }
    p.armed = 0;
    p.dev = dev;
    p.pitch = pitch;
    p.vram = b.offset;
    p.mem = b;
    p.pack = b;
    p.pack.offset = b.offset + PACK_AT;
    p.bus = phys;
    p.status = (volatile struct pcipic_status *)(dev->base + b.offset + STATUS_AT);
    memset((void *)p.status, 0, sizeof *p.status);
    return 1;
}

static int bind(struct nv_fifo *f)
{
    volatile unsigned char *t = (volatile unsigned char *)p.dev->base + p.vram + TEST_AT;
    int h, i, n, bad = 1;
    if (!nv_fifo_ops_obj.create_obj(f->dev, f->chid, 0x39, &h)) {
        fail("no copy object");
        return 0;
    }
    method(f, 0, 1);
    f->buf[f->put++] = h;
    method(f, 0x180, 3);
    f->buf[f->put++] = 1;
    f->buf[f->put++] = 1;
    f->buf[f->put++] = 1;
    for (i = 0; i < 16; i++)
        t[i] = i + 1;
    for (i = 32; i < 96; i++)
        t[i] = 0xa5;
    i = t[95];
    copy(f, p.vram + TEST_AT, p.vram + TEST_AT + 33, 8, 32, 8, 2, 2);
    copy(f, p.vram + TEST_AT + 8, p.vram + TEST_AT + 32, 4, 32, 3, 2, 4);
    finish(f);
    for (n = 0; n < 50 && bad; n++) {
        delay(1);
        bad = 0;
        for (i = 0; i < 16; i++) {
            bad += t[33 + i * 2 + (i & 8) * 2] != i + 1;
            bad += t[32 + i * 2 + (i & 8) * 2] !=
                   ((i & 1) || (i & 7) == 6 ? 0xa5 : (i & 7) / 2 + (i & 8) / 2 + 9);
        }
    }
    if (bad) {
        char line[96];
        iom_dbg_line(line, sprintf(line, "vpci copy test %02x%02x%02x%02x %02x%02x%02x%02x\n", t[32], t[33], t[34], t[35],
                                   t[64], t[65], t[66], t[67]));
        fail("the copy engine does not interleave");
        return 0;
    }
    p.fifo = f;
    return 1;
}

static int arm(struct nvma_vip *v, unsigned now)
{
    char line[96];
    int i;
    if (now - p.retry_ms < RETRY_MS && p.retry_ms)
        return 0;
    p.retry_ms = now;
    if (!p.ctl && !map_dsp()) {
        fail("DSP window not found");
        return 0;
    }
    if (!page_ok() || p.state->magic != PCIPIC_MAGIC)
        return 0;
    if (!get_vram(v->dev, v->pitch) || (p.fifo != v->fifo && !bind(v->fifo)))
        return 0;
    p.seq = p.status->seq;
    p.ctl->magic = 0;
    for (i = 0; i < PCIPIC_BUFFERS; i++)
        p.ctl->buffer[i] = p.bus + i * PCIPIC_BYTES;
    p.ctl->status = p.bus + STATUS_AT;
    p.ctl->beat++;
    p.ctl->magic = PCIPIC_MAGIC;
    p.beat_ms = now;
    p.stat_ms = now;
    p.on = 1;
    p.armed = 1;
    iom_dbg_line(line, sprintf(line, "vpci on: buffers at %08x, seq %u\n", p.bus, p.seq));
    return 1;
}

static void put_id(unsigned char *dst, unsigned serial)
{
    int i;
    for (i = 0; i < 20; i++) {
        unsigned n = i >= 8 && i < 16 ? serial >> ((i - 8) * 4) & 15 : 0;
        dst[i * 2] = 0x80;
        dst[i * 2 + 1] = n < 10 ? '0' + n : 'A' + n - 10;
    }
}

static void show(struct nvma_vip *v, struct nvma_surf *s, unsigned index)
{
    struct nv_fifo *f = v->fifo;
    unsigned src = p.vram + index * PCIPIC_BYTES;
    unsigned dst = p.pack.offset;
    unsigned swap = aa_vpci == 2 ? 2 : 0;
    int r;
    copy(f, src, dst + 1, PCIPIC_WIDTH, p.pitch, PCIPIC_WIDTH, PCIPIC_HEIGHT, 2);
    copy(f, src + LUMA, dst + swap, PCIPIC_WIDTH / 2, p.pitch, PCIPIC_WIDTH / 2, PCIPIC_HEIGHT, 4);
    copy(f, src + LUMA + CHROMA, dst + 2 - swap, PCIPIC_WIDTH / 2, p.pitch, PCIPIC_WIDTH / 2, PCIPIC_HEIGHT, 4);
    r = v->dev->sync.release(f, s->sync);
    v->dev->blit(f, &p.pack, p.pitch, s, PCIPIC_WIDTH, PCIPIC_HEIGHT, 0);
    v->dev->sync.set_dst(f, s->sync, r);
    finish(f);
    s->state = 5;
}

static void stats(unsigned now)
{
    char line[160];
    if (now - p.stat_ms < 5000)
        return;
    iom_dbg_line(line, sprintf(line, "vpci %ums shown %u missed %u held %u gap %u dsp sent %u skipped %u dropped %u "
                                     "failed %u longest %u\n",
                               now - p.stat_ms, p.shown, p.missed, p.held, p.gap, p.state->sent, p.state->skipped,
                               p.state->dropped, p.state->failed, p.state->longest_ms));
    p.stat_ms = now;
    p.shown = p.missed = p.held = p.gap = 0;
}

int aa_pci_holds(void)
{
    if (!p.on || !aa_vpci || !p.last_ms || mono_ms() - p.last_ms >= HOLD_MS)
        return 0;
    p.held++;
    return 1;
}

static void stop(void)
{
    if (page_ok()) {
        p.ctl->magic = 0;
        delay(PIECE_MS);
    } else {
        delay(PCIPIC_LEASE_MS + PIECE_MS);
    }
}

void aa_pci_unbind(struct nvma_dev *dev)
{
    if (p.dev && p.dev == dev) {
        char line[64];
        unsigned t0 = mono_ms();
        if (p.armed)
            stop();
        nvma_mem_ops_obj.release(dev, &p.mem);
        p.dev = 0;
        iom_dbg_line(line, sprintf(line, "vpci released, %u ms\n", mono_ms() - t0));
    }
    p.armed = 0;
    p.fifo = 0;
    p.on = 0;
    p.last_ms = 0;
    p.retry_ms = 0;
}

int aa_pci_read(struct nvma_vip *v, struct nvma_surf *s, unsigned long long *ts, void *dst, unsigned len)
{
    unsigned now, seq, index, serial;
    if (!aa_vpci) {
        if (p.on && page_ok())
            p.ctl->magic = 0;
        p.on = 0;
        return 0;
    }
    if (p.bad || v->w != PCIPIC_WIDTH || (p.dev && v->pitch != p.pitch) || s->w < PCIPIC_WIDTH || s->h < PCIPIC_HEIGHT)
        return 0;
    now = mono_ms();
    if (!p.on && !arm(v, now))
        return 0;
    if (now - p.beat_ms >= BEAT_MS) {
        if (!page_ok())
            return 0;
        if (p.ctl->magic != PCIPIC_MAGIC) {
            p.on = 0;
            return 0;
        }
        p.ctl->beat++;
        p.beat_ms = now;
        stats(now);
    }
    seq = p.status->seq;
    if (seq == p.seq || !dst || len > 40)
        return 0;
    index = p.status->index;
    serial = p.status->serial;
    if (index >= PCIPIC_BUFFERS)
        return 0;
    show(v, s, index);
    put_id(dst, serial);
    if (ts)
        *ts = 0;
    if (p.last_ms && now - p.last_ms > p.gap)
        p.gap = now - p.last_ms;
    p.missed += seq - p.seq - 1;
    p.shown++;
    p.seq = seq;
    p.last_ms = now;
    return 1;
}
