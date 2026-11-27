/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscAtJob {
    void *list;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct Psc {
    unsigned int f0 : 1;
    unsigned int f1 : 1;
    unsigned int f2 : 1;
    unsigned int f3 : 1;
    unsigned int f4 : 1;
    unsigned int : 27;
    char pad4[0x1cc - 0x4];
    char tasks[0x39c - 0x1cc];
    struct PscAtJob job;
    char pad3a8[0x3ac - 0x3a8];
    char cmd[0x1108 - 0x3ac];
    int storage[3];
};

extern const char s_empty[] __asm__("d_083576b5+3");
extern const char s_sm[] __asm__("d_083578e6+2");
extern const char s_me[] __asm__("d_083578e6+6");
extern const char s_mt[] __asm__("d_083578e6+26");
extern const char s_bm[] __asm__("d_083578e6+30");
extern const char s_ta[] __asm__("d_083578e6+34");
extern const char s_sr[] __asm__("d_083578e6+38");
extern const char s_cpms_read[] __asm__("s_08357970");
extern const char s_cpms_write[] __asm__("s_08357980");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

static __inline__ const char *Psc_SmsStorageName(unsigned int storage)
{
    const char *name = s_empty;

    switch (storage) {
        case 0:
            name = s_sm;
            break;
        case 1:
            name = s_me;
            break;
        case 2:
            name = s_mt;
            break;
        case 3:
            name = s_bm;
            break;
        case 4:
            name = s_ta;
            break;
        case 5:
            name = s_sr;
            break;
    }
    return name;
}

int Psc_SmsSelectStorage(struct Psc *d, void (*cb)(void *d, unsigned int status), unsigned int storage, int which) __asm__("FUN_081818b8");

int Psc_SmsSelectStorage(struct Psc *d, void (*cb)(void *d, unsigned int status), unsigned int storage, int which)
{
    int ret = 0;
    const char *name = Psc_SmsStorageName(storage);

    if (name[0] == 0)
        ret = -1;
    else if (d->job.list == 0) {
        switch (which) {
        case 0:
            StarRec_PAL_sprintf(d->cmd, s_cpms_read, name);
            break;
        case 1:
            StarRec_PAL_sprintf(d->cmd, s_cpms_write, name);
            break;
        default:
            ret = -1;
            break;
        }
        if (ret == 0) {
            d->job.cb = cb;
            d->job.cmd = d->cmd;
            if (GPhoneTask_Add(d->tasks, &d->job, 10, 0, 5000) != 0)
                ret = -2;
            else {
                d->storage[0] = 6;
                d->storage[1] = 6;
                d->storage[2] = 6;
                d->f4 = 0;
                d->f2 = 0;
            }
        }
    }
    return ret;
}
