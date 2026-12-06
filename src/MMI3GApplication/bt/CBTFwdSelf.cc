/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

int target08980834(char *self, int a, int b, int c) __asm__("FUN_089806f8");
int fwd08980834(int *self, int c) __asm__("FUN_08980834");
int fwd08980834(int *self, int c)
{
    return target08980834((char *)self, *self, 1, c);
}

int target089822c8(char *self, int a, int b, int c) __asm__("FUN_0898215c");
int fwd089822c8(int *self, int c) __asm__("FUN_089822c8");
int fwd089822c8(int *self, int c)
{
    return target089822c8((char *)self, *self, 1, c);
}

int target089827e4(char *self, int a, int b, int c) __asm__("FUN_089826ac");
int fwd089827e4(int *self, int c) __asm__("FUN_089827e4");
int fwd089827e4(int *self, int c)
{
    return target089827e4((char *)self, *self, 1, c);
}

int target08989fac(char *self, int a, int b, int c) __asm__("FUN_08989db0");
int fwd08989fac(int *self, int c) __asm__("FUN_08989fac");
int fwd08989fac(int *self, int c)
{
    return target08989fac((char *)self, *self, 1, c);
}
