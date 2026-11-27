/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
};

struct PscCallWait {
    int mode;
    int cls;
};

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void **data, int len) __asm__("FUN_0815b2d0");

void Psc_UrcCcwa(struct Psc *d, char **p, int *status) __asm__("FUN_08183a7c");

void Psc_UrcCcwa(struct Psc *d, char **p, int *status)
{
    int mode;
    struct PscCallWait cw;
    void *ptr;

    if (**p == '(')
        return;
    if (**p == '"')
        return;
    if (GPhoneParse_UInt(p, status, &mode, ',') != 0) {
        GPhoneParse_UInt(p, status, &cw.cls, 0);
        if ((unsigned int)mode > 1)
            *status = 2;
        if (*status == 1) {
            ptr = &cw;
            cw.mode = mode;
            GPhoneSrv_SendData(d->srv, 3, &ptr, sizeof cw);
        }
    }
}
