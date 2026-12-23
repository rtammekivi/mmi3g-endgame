extern int complex_mac_conj(void *a, void *b, char *c, int d);

int call_30dc0(void *a, void *b, char *c, int d, int e)
{
    return complex_mac_conj(a, b, c + d * 8, e);
}
