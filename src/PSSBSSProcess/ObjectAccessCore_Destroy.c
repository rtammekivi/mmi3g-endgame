/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OACore {
    int id;
    int open;
    void *mutex;
    void *lock;
    void *f16;
    void *f20;
    void **cbs;
    int f28;
    int f32;
};

int Unidb_Close(int id) __asm__("FUN_080b4ba0");
int StarRec_PAL_MutexDeInit(void **m) __asm__("FUN_08046924");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int ObjectAccessCore_FiniF20(void **p) __asm__("FUN_080fc518");
int dsdk_FreeList(void ***pp) __asm__("FUN_08090444");

int ObjectAccessCore_Destroy(struct OACore **pp) __asm__("FUN_08079d80");

int ObjectAccessCore_Destroy(struct OACore **pp)
{
    int ret = 1;

    if (pp == 0)
        ret = 4;
    else if (*pp == 0)
        ret = 4;
    else {
        if ((*pp)->open != 0 && Unidb_Close((*pp)->id) != 0)
            ret = 7;
        if ((*pp)->lock != 0)
            StarRec_PAL_MutexDeInit(&(*pp)->lock);
        if ((*pp)->mutex != 0)
            StarRec_PAL_MutexDeInit(&(*pp)->mutex);
        if ((*pp)->f16 != 0)
            internStarRec_PAL_free((*pp)->f16);
        if ((*pp)->f20 != 0)
            ObjectAccessCore_FiniF20(&(*pp)->f20);
        if ((*pp)->cbs != 0)
            dsdk_FreeList(&(*pp)->cbs);
        internStarRec_PAL_free(*pp);
        *pp = 0;
    }
    return ret;
}
