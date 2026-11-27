/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrlInstData {
    int f00;
    char name[64];
    int f44;
    int f48;
    int f4c;
    int f50;
    char vendor[32];
    char model[32];
    char str94[32];
    int fb4;
    int fb8;
    int fbc;
    int fc0;
    int fc4;
    int fc8;
    int fcc;
    int fd0;
    int fd4;
    int fd8;
    int fdc;
    int fe0;
    int fe4;
    int fe8;
    int fec;
    int ff0;
    int ff4;
    int ff8;
    int ffc;
    int f100;
    int f104;
    int arr108[4];
    int arr118[4];
    int f128;
    int f12c;
    int f130;
    int f134;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int sPCtrl_InitInstData(struct PCtrlInstData *d, int keep) __asm__("FUN_0813f2cc");

int sPCtrl_InitInstData(struct PCtrlInstData *d, int keep)
{
    int err = 0;
    int i;

    if (d == 0)
        err = 1;
    else {
        StarRec_PAL_memset(d->name, 0, 64);
        d->f44 = 0;
        d->f48 = 0;
        d->f4c = 1;
        d->f50 = 0;
        if (keep == 0) {
            StarRec_PAL_memset(d->vendor, 0, 32);
            StarRec_PAL_memset(d->model, 0, 32);
            StarRec_PAL_memset(d->str94, 0, 32);
        }
        d->fb8 = 0;
        for (i = 0; i < 2; i++) {
            d->arr118[i] = 0;
            d->arr108[i] = -1;
        }
        d->f128 = -1;
        d->f104 = -1;
        d->f134 = 0;
        d->ff8 = 0;
        d->ffc = 0;
        d->fc0 = 0;
        d->fbc = 0;
        d->fc4 = 0;
        d->fcc = 0;
        d->fc8 = 0;
        d->fd0 = 0;
        d->fd4 = 0;
        d->fd8 = 0;
        d->fdc = 3;
        d->fe0 = 0;
        d->fe4 = 0;
        d->fe8 = 0;
        d->fec = 0;
        d->ff0 = 0;
        d->ff4 = 0;
    }
    return err;
}
