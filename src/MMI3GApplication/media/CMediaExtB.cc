/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
int sub085d05c8(char *a, char *b) __asm__("FUN_0806d7e8");
int f085d05c8(char *a, char *b) __asm__("FUN_085d05c8");

int f085d05c8(char *a, char *b)
{
    int result = 0;
    if (sub085d05c8(a + 8, b + 8)) {
        if (*(int *)(a + 4) == *(int *)(b + 4) && *(int *)a == *(int *)b)
            result = 1;
    }
    return result;
}
