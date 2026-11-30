/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dsdk_entry {
    int type;
    void *data;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int StarRec_LL_addLast(void *list, void *item) __asm__("FUN_080481a4");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int dsdk_ListAdd(void **list, void *data, int type) __asm__("FUN_08090180");

int dsdk_ListAdd(void **list, void *data, int type)
{
    int ret = 0;
    struct dsdk_entry *e;

    if (list == 0)
        ret = 3;
    else if (data == 0)
        ret = 3;
    else {
        e = internStarRec_PAL_malloc(sizeof *e);
        if (e == 0)
            ret = 2;
        else {
            e->data = data;
            e->type = type;
            if (StarRec_LL_addLast(*list, e) != 0) {
                internStarRec_PAL_free(e);
                ret = 1;
            }
        }
    }
    return ret;
}
