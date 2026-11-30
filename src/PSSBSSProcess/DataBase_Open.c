/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern int DataBase_state __asm__("d_0839eec8");
extern int DataBase_db __asm__("d_083b7c14");

int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_GetAsInteger(void *a, int idx, int *v) __asm__("FUN_08046df4");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int Unidb_Open(const char *file, int *id) __asm__("FUN_080b4a88");
int Unidb_Close(int db) __asm__("FUN_080b4ba0");
int StarRec_PAL_remove(const char *path) __asm__("FUN_08048888");

extern const char s_memory[] __asm__("s_082c5be8");

int DataBase_Open(void *args) __asm__("FUN_080a6284");

int DataBase_Open(void *args)
{
    unsigned int n = 0;
    int value = 0;
    int ret = 0;
    char *path = 0;
    int mode;

    if (args == 0)
        ret = 1;
    else if (GCFStrArray_GetNumOfItems(args, &n) != 0)
        ret = 1;
    else if (n == 0)
        ret = 1;
    else if (DataBase_state == 1)
        ret = 2;
    else if (GCFStrArray_GetAsInteger(args, 0, &value) != 0)
        ret = 1;
    else if ((mode = value) == 1) {
        if (n != 2)
            ret = 1;
        else if (GCFStrArray_Get(args, 1, &path) != 0)
            ret = 1;
        else if (Unidb_Open(path, &DataBase_db) != 0) {
            Unidb_Close(DataBase_db);
            if (StarRec_PAL_remove(path) != 0 || Unidb_Open(path, &DataBase_db) != 0)
                ret = 2;
            else
                DataBase_state = mode;
        } else
            DataBase_state = mode;
    } else if (mode == 0) {
        if (Unidb_Open(s_memory, &DataBase_db) == 0)
            DataBase_state = 1;
        else
            ret = 2;
    } else
        ret = 1;
    return ret;
}
