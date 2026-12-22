/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
int writeVarint(unsigned char *data, long long value) __asm__("FUN_0832254c");

int writeVarint(unsigned char *data, long long value)
{
    int i, j, n;
    unsigned char bytes[10];
    if (value & ((unsigned long long)0xff000000 << 32)) {
        data[8] = value;
        value >>= 8;
        for (i = 7; i >= 0; i--) {
            data[i] = (value & 0x7f) | 0x80;
            value >>= 7;
        }
        return 9;
    }
    n = 0;
    do {
        bytes[n++] = (value & 0x7f) | 0x80;
        value >>= 7;
    } while (value != 0);
    bytes[0] &= 0x7f;
    for (i = 0, j = n - 1; j >= 0; j--, i++)
        data[i] = bytes[j];
    return n;
}
