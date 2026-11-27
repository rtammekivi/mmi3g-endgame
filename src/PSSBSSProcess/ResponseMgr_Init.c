/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ResponseMgr {
    void *list;
    void *mutex;
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int StarRec_LL_init(void *list) __asm__("FUN_0804801c");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
int ResponseMgr_DeInit(struct ResponseMgr **pp) __asm__("FUN_0813ecf0");
int ResponseMgr_Init(struct ResponseMgr **pp) __asm__("FUN_0813ed8c");

int ResponseMgr_Init(struct ResponseMgr **pp)
{
    int err = 0;
    struct ResponseMgr *m = 0;

    if (pp == 0 || *pp != 0)
        err = 2;
    else if ((m = internStarRec_PAL_calloc(1, 8)) == 0)
        err = 1;
    else {
        m->mutex = 0;
        m->list = 0;
        if (StarRec_LL_init(m) != 0 || StarRec_PAL_MutexInit(&m->mutex) != 0)
            err = 1;
        else
            *pp = m;
        if (err != 0)
            ResponseMgr_DeInit(&m);
    }
    return err;
}
