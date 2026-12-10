extern const int g_version[] __attribute__((visibility("hidden")));

void sseGetVersion(int *n, const int **v, const char **s, const char **p)
{
    if (n != 0)
        *n = 4;
    if (v != 0)
        *v = g_version;
    if (s != 0)
        *s = "SSE (float) 2.6.7.10004";
    if (p != 0)
        *p = "SSE (float) ";
}
