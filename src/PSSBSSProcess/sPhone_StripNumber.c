/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void sPhone_StripNumber(unsigned char *s) __asm__("FUN_08121c18");

void sPhone_StripNumber(unsigned char *s)
{
    int i = 0;
    int j = 0;

    if (s != 0) {
        do {
            if ((s[i] < '0' || s[i] > '9') && s[i] != '+' && s[i] != '*' && s[i] != '#' && s[i] != 'p'
                && s[i] != 'P' && s[i] != 'w' && s[i] != 'W' && s[i] != 0)
                ;
            else
                s[j++] = s[i];
        } while (s[i++] != 0);
    }
}
