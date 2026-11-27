/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Psc {
    char pad0[0x1cc];
    char tasks[0x4cc - 0x1cc];
    char job[4];
};

int GPhoneTask_Trigger(void *l, void *job) __asm__("FUN_08163862");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");

void Psc_UrcCmut(struct Psc *d, char **line, int *status) __asm__("FUN_081848d8");

void Psc_UrcCmut(struct Psc *d, char **line, int *status)
{
    unsigned int v;

    *status = 1;
    if (**line == '(')
        return;
    GPhoneParse_UInt(line, status, &v, 0);
    if (*status == 1)
        GPhoneTask_Trigger(d->tasks, d->job);
}
