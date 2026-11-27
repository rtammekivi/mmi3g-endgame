/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int SmsPdu_HexDigit(char c) __asm__("FUN_08159b88");

int SmsPdu_HexDigit(char c)
{
    int ret = -1;

    if ((unsigned char)(c - '0') <= 9)
        ret = c - '0';
    else if ((unsigned char)(c - 'A') <= 5)
        ret = c - 'A' + 10;
    else if ((unsigned char)(c - 'a') <= 5)
        ret = c - 'a' + 10;
    return ret;
}
