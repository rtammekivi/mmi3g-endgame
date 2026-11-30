/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef void (*ObjectAccessCore_Cb)(void *arg);

struct OACore {
    int id;
    int open;
    int f8[4];
    void *cbs;
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int dsdk_ListAdd(void *list, void *data, void *free) __asm__("FUN_08090180");
int ObjectAccessCore_FreeCb(void *p) __asm__("FUN_08079c74");

int ObjectAccessCore_AddCallback(struct OACore *db, ObjectAccessCore_Cb fn, void *arg) __asm__("FUN_0807a2c0");

int ObjectAccessCore_AddCallback(struct OACore *db, ObjectAccessCore_Cb fn, void *arg)
{
    int ret = 1;
    void **e;

    if (db == 0)
        ret = 4;
    else if (fn == 0)
        ret = 4;
    else {
        e = internStarRec_PAL_calloc(1, 8);
        if (e == 0)
            ret = 6;
        else {
            e[0] = fn;
            e[1] = arg;
            if (dsdk_ListAdd(db->cbs, e, ObjectAccessCore_FreeCb) != 0)
                ret = 4;
            else if (db->open != 0)
                fn(arg);
        }
    }
    return ret;
}
