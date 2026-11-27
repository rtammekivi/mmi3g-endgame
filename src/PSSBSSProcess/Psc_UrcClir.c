/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
};

struct PscClir {
    unsigned int status;
    unsigned int mode;
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void **data, int len) __asm__("FUN_0815b2d0");

void Psc_UrcClir(struct Psc *d, char **p, int *status) __asm__("FUN_081840d8");

void Psc_UrcClir(struct Psc *d, char **p, int *status)
{
    unsigned int mode;
    unsigned int st;
    struct PscClir clir;
    void *ptr;

    if (**p == '(')
        return;
    GPhoneParse_UInt(p, status, &mode, ',');
    if (mode > 2)
        *status = 2;
    GPhoneParse_UInt(p, status, &st, 0);
    if (st > 4)
        *status = 2;
    if (*status == 1) {
        clir.mode = mode;
        clir.status = st;
        ptr = &clir;
        GPhoneSrv_SendData(d->srv, 5, &ptr, sizeof clir);
    }
}
