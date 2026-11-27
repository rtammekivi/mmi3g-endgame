/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AppleIphone {
    char pad0[0x98];
    int charset;
};

void AppleIphone_CscsDone(struct AppleIphone *h, unsigned int status) __asm__("FUN_0819c65c");

void AppleIphone_CscsDone(struct AppleIphone *h, unsigned int status)
{
    if (status != 0)
        h->charset = 0;
}
