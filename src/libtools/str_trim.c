extern int StarRec_PAL_strlen(const char *s);

void CS_Trim(unsigned char *s)
{
    int n = StarRec_PAL_strlen(s);
    int i = 0;
    int k = 0;

    while (n > 0 && s[n - 1] <= ' ') {
        n--;
        s[n] = 0;
    }
    while (i < n && s[i] <= ' ')
        i++;
    for (; k <= n - i; k++)
        s[k] = s[k + i];
}
