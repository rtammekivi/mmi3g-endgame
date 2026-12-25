/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern int pathTables[4][257] __asm__("d_09d0b840");

void clearPathTables() __asm__("FUN_08d01950");

void clearPathTables()
{
    int *row = pathTables[0];
    int i = 3;
    for (;;) {
        if (i == -1)
            break;
        int *entry = row;
        int j = 256;
        for (;;) {
            if (j == -1)
                break;
            *entry = 0;
            j--;
            entry++;
        }
        row += 257;
        i--;
    }
}
