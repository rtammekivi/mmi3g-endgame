/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Psc {
    char pad0[0x1cc];
    char tasks[0x4cc - 0x1cc];
    char job4cc[4];
};

int GPhoneTask_Trigger(void *l, void *job) __asm__("FUN_08163862");

void Psc_UrcCring(struct Psc *d, char **p, int *status) __asm__("FUN_08185ad4");

void Psc_UrcCring(struct Psc *d, char **p, int *status)
{
    GPhoneTask_Trigger(d->tasks, d->job4cc);
}
