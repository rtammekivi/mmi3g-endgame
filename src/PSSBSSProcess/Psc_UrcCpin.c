/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct PscAtJob {
    int state;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x4cc - 0x1cc];
    char job4cc[0x540 - 0x4cc];
    struct PscAtJob simJob;
    char pad54c[0x1052 - 0x54c];
    unsigned char simErr[3];
    char pad1055[0x108c - 0x1055];
    int simState;
};

extern const char s_ready[] __asm__("s_08357c50");
extern const char s_sim[] __asm__("s_08357c58");
extern const char s_pin[] __asm__("d_08357c5d+3");
extern const char s_puk[] __asm__("d_08357c5d+7");

int GPhoneParse_Literal(char **p, int *status, const char *s) __asm__("FUN_081639d8");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneTask_Trigger(void *l, void *job) __asm__("FUN_08163862");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int GPhoneSrv_SetParam27(struct GPhoneSrv *s, int v) __asm__("FUN_0815b0d0");

void Psc_UrcCpin(struct Psc *d, char **p, int *status) __asm__("FUN_08184fb8");

void Psc_UrcCpin(struct Psc *d, char **p, int *status)
{
    if (GPhoneParse_Literal(p, status, s_ready) != 0) {
        GPhoneSrv_SetParam7(d->srv, 2);
        GPhoneTask_Trigger(d->tasks, d->job4cc);
        if (d->simJob.state == 1)
            GPhoneTask_Trigger(d->tasks, &d->simJob);
    } else if (GPhoneParse_Literal(p, status, s_sim) != 0) {
        if (GPhoneParse_Literal(p, status, s_pin) != 0) {
            if (**p == '2')
                GPhoneSrv_SetParam7(d->srv, 4);
            else
                GPhoneSrv_SetParam7(d->srv, 3);
        } else if (GPhoneParse_Literal(p, status, s_puk) != 0) {
            if (**p == '2')
                GPhoneSrv_SetParam7(d->srv, 6);
            else
                GPhoneSrv_SetParam7(d->srv, 5);
        }
    } else
        GPhoneSrv_SetParam7(d->srv, 0);
    d->simState = GPhoneSrv_GetState(d->srv);
    switch (d->simState) {
    case 2:
        d->simErr[0] = 1;
        d->simErr[1] = 1;
        break;
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        d->simErr[0] = 1;
        d->simErr[1] = 0;
        d->simErr[2] = 0;
        break;
    default:
        d->simErr[0] = 0;
        d->simErr[1] = 0;
        d->simErr[2] = 0;
    }
    GPhoneSrv_SetParam27(d->srv, 1);
}
