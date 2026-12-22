/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

void IntTable_InitOnce(int *table, int *initialized) __asm__("FUN_080fe2e0");

void IntTable_InitOnce(int *table, int *initialized)
{
    int i;

    if (*initialized == 0) {
        *initialized = 1;
        for (i = 0; i < 64; i++)
            table[i] = 0;
    }
}
