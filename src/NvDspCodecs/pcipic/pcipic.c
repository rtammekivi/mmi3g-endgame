#include "dsp.h"
#include "pcipic.h"

#define LINE __attribute__((aligned(128)))
#define CHUNK 57600u
#define TIMEOUT_MS 20
#define MAX_AGE_MS 40
#define LUMA (PCIPIC_WIDTH * PCIPIC_HEIGHT)
#define CHROMA (LUMA / 2)

struct pcipic_ctl ctl LINE __attribute__((section(".ctl")));
struct pcipic_state state LINE __attribute__((section(".state"))) = { PCIPIC_MAGIC };

static struct pcipic_status status LINE;

static struct {
    unsigned plane[3];
    unsigned decoded_ms;
    unsigned started_ms;
    unsigned at;
    unsigned index;
    unsigned serial;
    unsigned segment_ms;
    unsigned segment_len;
    unsigned short loaded;
    unsigned short active;
} job LINE;

static struct {
    unsigned plane[3];
    unsigned decoded_ms;
    unsigned serial;
    unsigned set;
} next;

static struct {
    unsigned beat;
    unsigned ms;
    unsigned alive;
} lease;

static unsigned *sched;
static unsigned inside;

static int wanted(void)
{
    unsigned now = now_ms();

    cache_inv(&ctl, sizeof(ctl));
    if (*(volatile unsigned *)&ctl.magic != PCIPIC_MAGIC) {
        lease.alive = 0;
        return 0;
    }
    if (*(volatile unsigned *)&ctl.beat != lease.beat) {
        lease.beat = ctl.beat;
        lease.ms = now;
        lease.alive = 1;
    }
    if (now - lease.ms > PCIPIC_LEASE_MS)
        lease.alive = 0;
    return lease.alive;
}

static void publish(void)
{
    state.running = job.loaded;
    cache_wb(&state, sizeof(state));
}

static void load_next(void)
{
    if (job.loaded || !next.set)
        return;
    job.plane[0] = next.plane[0];
    job.plane[1] = next.plane[1];
    job.plane[2] = next.plane[2];
    job.decoded_ms = next.decoded_ms;
    job.serial = next.serial;
    job.started_ms = now_ms();
    job.at = 0;
    job.loaded = 1;
    next.set = 0;
}

static unsigned segment(unsigned *dsp, unsigned *pci)
{
    unsigned plane, off, size, left;

    if (job.at == PCIPIC_BYTES) {
        *dsp = (unsigned)(unsigned long)&status;
        *pci = ctl.status;
        return sizeof(status);
    }
    if (job.at < LUMA) {
        plane = 0;
        off = job.at;
        size = LUMA;
    } else if (job.at < LUMA + CHROMA) {
        plane = 1;
        off = job.at - LUMA;
        size = CHROMA;
    } else {
        plane = 2;
        off = job.at - LUMA - CHROMA;
        size = CHROMA;
    }
    *dsp = job.plane[plane] + off;
    *pci = ctl.buffer[job.index] + job.at;
    left = 0x1000000 - (*dsp & 0xffffff);
    if (size - off < left)
        left = size - off;
    return left < CHUNK ? left : CHUNK;
}

static void start(void)
{
    unsigned dsp, pci;

    if (inside || job.active || !sched || sched[SCHED_ACTIVE])
        return;
    load_next();
    if (!job.loaded)
        return;
    if (!wanted() || now_ms() - job.decoded_ms > MAX_AGE_MS) {
        job.loaded = 0;
        state.dropped++;
        publish();
        return;
    }
    if (job.at == PCIPIC_BYTES) {
        status.seq = state.sent + 1;
        status.index = job.index;
        status.decoded_ms = job.decoded_ms;
        status.started_ms = job.started_ms;
        status.skipped = state.skipped;
        status.serial = job.serial;
    }
    job.segment_len = segment(&dsp, &pci);
    job.segment_ms = now_ms();
    job.active = 1;
    timer_stop();
    pci_submit(dsp, pci, job.segment_len, 1);
    timer_start(TIMEOUT_MS);
    sched[SCHED_TIMER] = 1;
}

static void finish(void)
{
    unsigned ms;

    job.active = 0;
    if (!pci_complete()) {
        job.loaded = 0;
        state.failed++;
        publish();
        return;
    }
    if (job.at < PCIPIC_BYTES) {
        job.at += job.segment_len;
        return;
    }
    job.loaded = 0;
    job.index = job.index == PCIPIC_BUFFERS - 1 ? 0 : job.index + 1;
    state.sent++;
    ms = now_ms() - job.started_ms;
    if (ms > state.longest_ms)
        state.longest_ms = ms;
    publish();
}

int pcipic_sched(unsigned *s, unsigned in_interrupt)
{
    unsigned key = hwi_disable();
    int r;

    sched = s;
    if (job.active) {
        if ((pci_control() & 7) && now_ms() - job.segment_ms < TIMEOUT_MS) {
            timer_stop();
            timer_start(TIMEOUT_MS);
            s[SCHED_TIMER] = 1;
            hwi_restore(key);
            return 0;
        }
        finish();
    }
    if (!in_interrupt) {
        if (s[SCHED_ACTIVE]) {
            hwi_restore(key);
            return 0;
        }
        timer_stop();
    }
    inside++;
    hwi_restore(key);
    r = sched_run(s, in_interrupt);
    key = hwi_disable();
    inside--;
    start();
    hwi_restore(key);
    return r;
}

int pcipic_queue(void *codec, struct picture *pic)
{
    unsigned key = hwi_disable();

    if (wanted()) {
        state.pictures++;
        if (next.set)
            state.skipped++;
        next.plane[0] = pic->plane[0];
        next.plane[1] = pic->plane[1];
        next.plane[2] = pic->plane[2];
        next.decoded_ms = now_ms();
        next.serial = picture_serial() + 1;
        next.set = 1;
        start();
    }
    hwi_restore(key);
    return queue_picture(codec, pic);
}
