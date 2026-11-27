/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void sqlite3_free(char *p);

void Unidb_Free(char *p) __asm__("FUN_080b455c");

void Unidb_Free(char *p)
{
    sqlite3_free(p);
}
