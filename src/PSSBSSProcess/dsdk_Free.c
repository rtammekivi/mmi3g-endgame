/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dsdk_thr {
    char pad[40];
    void *thread;
};

int StarRec_PAL_ThreadWait(void *thread, void **ret) __asm__("FUN_080472fc");
int StarRec_PAL_ThreadDeInit(void **t) __asm__("FUN_08046a58");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int dsdk_Free(struct dsdk_thr **pp) __asm__("FUN_080905a0");

int dsdk_Free(struct dsdk_thr **pp)
{
    if (!pp)
        return 2;
    if (!*pp)
        return 1;
    if ((*pp)->thread) {
        StarRec_PAL_ThreadWait((*pp)->thread, 0);
        StarRec_PAL_ThreadDeInit(&(*pp)->thread);
    }
    internStarRec_PAL_free(*pp);
    *pp = 0;
    return 1;
}
