/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscJob {
    void *list;
    const char *cmd;
    void (*cb)(void *d, unsigned int status);
    const void *def;
};

struct PscSeq {
    char pad0[0x10];
    unsigned int idx;
    char pad14[0x20 - 0x14];
    struct PscJob job;
};

struct Psc {
    char pad0[0x37c];
    struct PscSeq seq;
};

extern const char psc_seq_3c08[] __asm__("d_083b2c05+0x1003");

unsigned short Psc_StartJob(struct Psc *d, struct PscJob *job, const void *def) __asm__("FUN_08181a64");

void Psc_Req4d(struct Psc *d) __asm__("FUN_08183604");

void Psc_Req4d(struct Psc *d)
{
    struct PscSeq *s = &d->seq;

    if (s->job.list == 0 && s->idx != 0xfe) {
        s->idx = 0;
        Psc_StartJob(d, &d->seq.job, psc_seq_3c08);
    }
}
