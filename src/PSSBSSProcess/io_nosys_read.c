/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int io_nosys_read(void) __asm__("FUN_081d821c");

int io_nosys_read(void)
{
    return -1;
}
