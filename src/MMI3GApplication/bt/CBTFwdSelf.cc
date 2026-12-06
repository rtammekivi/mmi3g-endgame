/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

int target089822c8(char *self, int a, int b, int c) __asm__("FUN_0898215c");
int fwd089822c8(int *self, int c) __asm__("FUN_089822c8");
int fwd089822c8(int *self, int c)
{
    return target089822c8((char *)self, *self, 1, c);
}

