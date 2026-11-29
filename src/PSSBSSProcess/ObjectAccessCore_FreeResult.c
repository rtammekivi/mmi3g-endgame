/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void Unidb_Free(char *p) __asm__("FUN_080b455c");

void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

void ObjectAccessCore_FreeResult(char **res)
{
    if (res != 0 && *res != 0) {
        Unidb_Free(*res);
        *res = 0;
    }
}
