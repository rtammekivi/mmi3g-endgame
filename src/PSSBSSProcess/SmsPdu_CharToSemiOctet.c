/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int SmsPdu_CharToSemiOctet(char c) __asm__("FUN_0815a6cc");

int SmsPdu_CharToSemiOctet(char c)
{
    int v = 15;

    if ((unsigned char)(c - '0') <= 9)
        v = c - '0';
    return v;
}
