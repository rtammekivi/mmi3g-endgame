/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
int DataAccess_SmlCheckArgs(void *id, void *user) __asm__("FUN_080d7358");
int DataAccess_SmlNop(void) __asm__("FUN_080d7376");

int DataAccess_SmlCheckArgs(void *id, void *user)
{
    if ((id == 0) | (user == 0))
        return 1;
    return 0;
}

int DataAccess_SmlNop(void)
{
    return 0;
}
