int encodeId(int *out, int id) __asm__("FUN_08081600");

int encodeId(int *out, int id)
{
    int v = id;

    if (id < 64) {
        *out = (v & 63) | 64;
        return 7;
    } else if (id <= 0x1fff) {
        *out = ((v & 63) << 7) | ((v >> 6) & 63) | 0x2000;
        return 14;
    }
    return 0;
}
