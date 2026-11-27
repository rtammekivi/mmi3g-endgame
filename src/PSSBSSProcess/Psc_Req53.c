/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscJob {
    void *list;
    const char *cmd;
    void (*cb)(void *d, unsigned int status);
    const void *def;
};

struct Psc {
    char pad0[0x39c];
    struct PscJob job;
};

extern const char psc_job_3b48[] __asm__("d_083b2c05+0xf43");

unsigned short Psc_StartJob(struct Psc *d, struct PscJob *job, const void *def) __asm__("FUN_08181a64");

void Psc_Req53(struct Psc *d) __asm__("FUN_08183834");

void Psc_Req53(struct Psc *d)
{
    if (d->job.list == 0)
        Psc_StartJob(d, &d->job, psc_job_3b48);
}
