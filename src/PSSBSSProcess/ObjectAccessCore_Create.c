/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OACore {
    int id;
    int open;
    void *mutex;
    void *lock;
    int f16;
    void *f20;
    void **cbs;
    int f28;
    int f32;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_MutexInit(void **m) __asm__("FUN_08048380");
int ObjectAccessCore_InitF20(void **p) __asm__("FUN_080fc438");
int dsdk_NewList(void ***pp) __asm__("FUN_080904a0");
int ObjectAccessCore_Destroy(struct OACore **pp) __asm__("FUN_08079d80");

int ObjectAccessCore_Create(struct OACore **pp) __asm__("FUN_08079e20");

int ObjectAccessCore_Create(struct OACore **pp)
{
    int ret = 1;

    if (pp == 0)
        ret = 4;
    else if (*pp != 0)
        ret = 4;
    else {
        *pp = internStarRec_PAL_malloc(sizeof(struct OACore));
        if (*pp == 0)
            ret = 6;
        else {
            StarRec_PAL_memset(*pp, 0, sizeof(struct OACore));
            (*pp)->id = 0;
            (*pp)->open = 0;
            if (StarRec_PAL_MutexInit(&(*pp)->mutex) != 0 || StarRec_PAL_MutexInit(&(*pp)->lock) != 0
                || ObjectAccessCore_InitF20(&(*pp)->f20) != 0 || dsdk_NewList(&(*pp)->cbs) != 0)
                ret = 7;
            if (ret != 1)
                ObjectAccessCore_Destroy(pp);
        }
    }
    return ret;
}
