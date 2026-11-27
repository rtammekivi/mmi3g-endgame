/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x4fc - 0x1cc];
    char copsJob[0x1054 - 0x4fc];
    unsigned char registered;
    char pad1055[0x1058 - 0x1055];
    int regState;
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_GetRegState(struct GPhoneSrv *d) __asm__("FUN_0815b3c4");
int GPhoneTask_Trigger(void *l, void *job) __asm__("FUN_08163862");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");

void Psc_UrcCreg(struct Psc *d, char **p, int *status) __asm__("FUN_081852ec");

void Psc_UrcCreg(struct Psc *d, char **p, int *status)
{
    unsigned int stat = 0;

    if (GPhoneParse_UInt(p, status, &stat, ',') != 0)
        GPhoneParse_UInt(p, status, &stat, 0);
    if (*status == 1) {
        if (GPhoneSrv_GetRegState(d->srv) != stat)
            GPhoneTask_Trigger(d->tasks, d->copsJob);
        if (stat <= 6)
            GPhoneSrv_SetRegState(d->srv, stat);
    }
    d->regState = GPhoneSrv_GetRegState(d->srv);
    switch (d->regState) {
    case 1:
    case 5:
        d->registered = 1;
        break;
    default:
        d->registered = 0;
    }
}
