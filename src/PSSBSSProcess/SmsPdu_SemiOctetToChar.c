/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int SmsPdu_SemiOctetToChar(unsigned int octet) __asm__("FUN_0815a520");

int SmsPdu_SemiOctetToChar(unsigned int octet)
{
    unsigned int v = octet & 0x0f;
    int c = 0;

    if (v <= 9)
        c = v + '0';
    else if (v == 10)
        c = '*';
    else if (v == 11)
        c = '#';
    else if (v == 12)
        c = 'a';
    else if (v == 13)
        c = 'b';
    else if (v == 14)
        c = 'c';
    return c;
}
