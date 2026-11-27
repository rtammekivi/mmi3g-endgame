/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Psc {
    char pad0[0x1cc];
    char tasks[0x4cc - 0x1cc];
    char job[4];
};

int GPhoneTask_Trigger(void *l, void *job) __asm__("FUN_08163862");

void Psc_UrcColp(struct Psc *d, char **line, int *status) __asm__("FUN_08184930");

void Psc_UrcColp(struct Psc *d, char **line, int *status)
{
    if (**line == '(')
        return;
    if (**line == '"')
        GPhoneTask_Trigger(d->tasks, d->job);
}
