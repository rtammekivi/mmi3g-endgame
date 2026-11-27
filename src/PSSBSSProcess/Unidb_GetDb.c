/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct sqlite3 sqlite3;

struct UnidbEntry {
    int id;
    sqlite3 *db;
};

int StarRec_LL_getFirst(void *list, void *item) __asm__("FUN_080480fc");
int StarRec_LL_getNext(void *list, void *item) __asm__("FUN_08047e5c");

extern void *unidb_list __asm__("d_0839fc10");

int Unidb_GetDb(int id, sqlite3 **db) __asm__("FUN_080b4570");

int Unidb_GetDb(int id, sqlite3 **db)
{
    int ret = 102;
    struct UnidbEntry *e = 0;
    unsigned char found = 0;

    if (db == 0 || unidb_list == 0 || StarRec_LL_getFirst(unidb_list, &e) != 0)
        ret = 1;
    else {
        while (e != 0 && found != 1) {
            if (e->id == id) {
                ret = 0;
                found = 1;
                *db = e->db;
            } else {
                e = 0;
                if (StarRec_LL_getNext(unidb_list, &e) != 0)
                    ret = 102;
            }
        }
    }
    return ret;
}
