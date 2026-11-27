/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int io_nosys_write(void) __asm__("FUN_081d820c");

int io_nosys_write(void)
{
    return -1;
}
