/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CSet_UTF8_Decode(const char **p, unsigned int *cp);

int StarRec_UTF8_strlen(const char *s)
{
    int n = 0;
    const char *p = s;
    unsigned int cp;
    register const char *q __asm__ ("r1") = s;

    if (s == 0)
        return 0;
    while (*q != '\0') {
        if (CSet_UTF8_Decode(&p, &cp) != 0)
            return 0;
        n++;
        q = p;
    }
    return n;
}
