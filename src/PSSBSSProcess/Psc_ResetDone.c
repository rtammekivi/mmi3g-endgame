/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscJob {
    void *list;
    const char *cmd;
    void *cb;
    const void *def;
};

struct Psc {
    char pad0[0x1040];
    int f1040;
    char pad1044[0x104d - 0x1044];
    char f104d;
    char f104e;
    char f104f;
    char f1050;
    char f1051;
    char f1052;
    char f1053;
    char f1054;
    char pad1055[0x10d2 - 0x1055];
    char f10d2;
    char pad10d3[0x10f0 - 0x10d3];
    struct PscJob job;
};

extern const char psc_job_4200[] __asm__("d_083b2c05+0x15fb");

void Psc_SetParam3(struct Psc *d, int v) __asm__("FUN_08180bd0");
void Psc_SetParam9(struct Psc *d, int v) __asm__("FUN_08180c00");
void Psc_ResetState(struct Psc *d, unsigned char sim) __asm__("FUN_08185c84");
unsigned short Psc_StartJob(struct Psc *d, struct PscJob *job, const void *def) __asm__("FUN_08181a64");

void Psc_ResetDone(struct Psc *d, unsigned int status) __asm__("FUN_08185d00");

void Psc_ResetDone(struct Psc *d, unsigned int status)
{
    if (status == 2) {
        Psc_SetParam3(d, 1);
        Psc_ResetState(d, 1);
        Psc_SetParam9(d, 0);
        d->f104d = 0;
        d->f104e = 0;
        d->f1050 = 0;
        d->f1051 = 0;
        d->f1052 = 0;
        d->f1053 = 0;
        d->f1054 = 0;
        d->f1040 = 8;
    }
    if (d->f10d2 == 1)
        Psc_StartJob(d, &d->job, psc_job_4200);
}
