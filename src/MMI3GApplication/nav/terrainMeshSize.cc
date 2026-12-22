/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */

unsigned greatestCommonDivisor(unsigned first, unsigned second) __asm__("FUN_08cf180c");
int terrainMeshSize(int patches, int strips, int fans, int skirts) __asm__("FUN_08cf186c");

int terrainMeshSize(int patches, int strips, int fans, int skirts)
{
    int size = patches * 144;
    size += strips * sizeof(short);
    size -= 3 * sizeof(short);
    size += fans * 24;
    size -= greatestCommonDivisor(2, 0);
    size += skirts * 52;
    size += 10;
    return size;
}
