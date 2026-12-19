/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
extern short tableReady __asm__("d_09a5bea4");
extern char *tableHead __asm__("d_09a5beb0");

int tableLimit(int w) __asm__("FUN_08eaf97c");
int tableLimit(int w)
{
    short r = -1;
    if (!tableReady)
        return -1;
    switch (w) {
    case 0:
        r = *(short *)(tableHead + 0x36b8);
        break;
    case 1:
        r = *(short *)(tableHead + 0x36ba);
        break;
    }
    return r;
}
