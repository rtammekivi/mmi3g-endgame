/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern int DataBase_state __asm__("d_0839eec8");
extern void *DataBase_db __asm__("d_083b7c14");

void **DataBase_GetDb(void) __asm__("FUN_080a63b4");

void **DataBase_GetDb(void)
{
    void **db = 0;

    if (DataBase_state == 1)
        db = &DataBase_db;
    return db;
}
