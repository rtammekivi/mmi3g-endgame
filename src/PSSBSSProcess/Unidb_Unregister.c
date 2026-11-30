/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct sqlite3 sqlite3;

struct UnidbEntry {
    int id;
    sqlite3 *db;
};

int StarRec_LL_getFirst(void *list, void *item) __asm__("FUN_080480fc");
int StarRec_LL_getNext(void *list, void *item) __asm__("FUN_08047e5c");
int StarRec_LL_remove(void *list, void *item) __asm__("FUN_08046710");
int StarRec_LL_size(void *list, unsigned int *n) __asm__("FUN_080489bc");
int StarRec_LL_deInit(void *list) __asm__("FUN_08046be0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

extern void *unidb_list __asm__("d_0839fc10");

int Unidb_Unregister(int id) __asm__("FUN_080b4ae0");

int Unidb_Unregister(int id)
{
    struct UnidbEntry *e = 0;
    int ret = 0;
    unsigned int n = 0;

    if (unidb_list == 0 || StarRec_LL_getFirst(unidb_list, &e) != 0)
        ret = 1;
    else {
        while (e != 0) {
            if (e->id == id) {
                if (StarRec_LL_remove(unidb_list, e) != 0 || StarRec_LL_size(unidb_list, &n) != 0)
                    ret = 1;
                else if (n == 0) {
                    StarRec_LL_deInit(&unidb_list);
                    unidb_list = 0;
                }
                internStarRec_PAL_free(e);
                e = 0;
            } else {
                e = 0;
                if (StarRec_LL_getNext(unidb_list, &e) != 0)
                    ret = 1;
            }
        }
    }
    return ret;
}
