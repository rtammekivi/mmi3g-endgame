/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
int appendText(const void *entry, const char *text, char **target, int *left) __asm__("FUN_0938a890");

int appendText(const void *entry, const char *text, char **target, int *left)
{
    int amount = 0;
    while (*text && *left > 0) {
        *(*target)++ = *text++;
        (*left)--;
        amount++;
    }
    if (*left <= 0)
        return -1;
    return amount;
}
