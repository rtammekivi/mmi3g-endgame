/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern int DataBase_state __asm__("d_0839eec8");
extern void *DataBase_db __asm__("d_083b7c14");

int Unidb_Close(void *db) __asm__("FUN_080b4ba0");

int DataBase_Close(void) __asm__("FUN_080a6370");

int DataBase_Close(void)
{
    int ret = 0;

    if (DataBase_state == 1 && Unidb_Close(DataBase_db) == 0)
        DataBase_state = 0;
    else
        ret = 2;
    return ret;}
