/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct TTYdev {
    void *owner;
    void *info;
    void *thread;
    void *devs;
    unsigned int count;
    int ioPriv;
};

struct TTYdevModems {
    char *modems;
    unsigned int count;
    struct TTYdev *t;
};

int ThreadCtl(int cmd, void *data) __asm__("FUN_080486c8");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");
int StarRec_PAL_ThreadCreate(void *thread, void (*func)(void *), void *arg) __asm__("FUN_08048984");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void sTTYdev_ResMgrThread(void *arg) __asm__("FUN_08160840");
unsigned char TTYdev_PhoneCtrlGetModemsResp(struct TTYdev *t, void *modems, unsigned int count) __asm__("FUN_08160bb8");

unsigned char TTYdev_PhoneCtrlGetModemsResp(struct TTYdev *t, void *modems, unsigned int count)
{
    struct TTYdevModems *m;

    if (t->ioPriv == 0) {
        if (ThreadCtl(1, 0) == -1)
            return 0;
        t->ioPriv = 1;
    }
    if (count == 0)
        return 0;
    m = internStarRec_PAL_malloc(count * 36 + 12);
    if (m == 0)
        return 0;
    m->modems = (char *)(m + 1);
    m->t = t;
    m->count = count;
    StarRec_PAL_memcpy(m->modems, modems, count * 36);
    if (StarRec_PAL_ThreadCreate(t->thread, sTTYdev_ResMgrThread, m) == 0)
        return 1;
    internStarRec_PAL_free(m);
    return 0;
}
