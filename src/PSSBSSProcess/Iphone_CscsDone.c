/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Iphone {
    char pad0[0x98];
    int charset;
};

void Iphone_CscsDone(struct Iphone *h, unsigned int status) __asm__("FUN_08199f78");

void Iphone_CscsDone(struct Iphone *h, unsigned int status)
{
    if (status != 0)
        h->charset = 0;
}
