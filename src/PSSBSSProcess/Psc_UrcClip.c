/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x4cc - 0x1cc];
    char job[4];
};

int GPhoneTask_Trigger(void *l, void *job) __asm__("FUN_08163862");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void *data, int len) __asm__("FUN_0815b2d0");

void Psc_UrcClip(struct Psc *d, char **line, int *status) __asm__("FUN_08184048");

void Psc_UrcClip(struct Psc *d, char **line, int *status)
{
    unsigned int n;
    unsigned int mode;
    unsigned int v;

    if (**line == '(')
        return;
    if (**line == '"') {
        GPhoneTask_Trigger(d->tasks, d->job);
        return;
    }
    GPhoneParse_UInt(line, status, &n, ',');
    GPhoneParse_UInt(line, status, &mode, 0);
    if (mode > 2)
        *status = 2;
    if (*status == 1) {
        v = mode;
        GPhoneSrv_SendData(d->srv, 4, &v, 0);
    }
}
