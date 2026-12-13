int mcHash(int unused, const char *s, int n)
{
    int h = 0;
    int i;
    if (s == 0)
        return -1;
    for (i = 0; i < n; i++) {
        int c = *s++;
        h = c + (h << 6) + (h << 16) - h;
    }
    return h;
}

int mcCmdShowLevels()
{
    int n = 0;
    int i;
    for (i = 0; i < 256; i++) {
        if (mcLevels[i] != -1) {
            n++;
            multicoreLog(48, 2, "Console %c (%d) : set to %d", isprint(i) ? (char)i : '?', i, mcLevels[i]);
        }
    }
    if (n == 0)
        multicoreLog(48, 2, "All Consoles at default %d", mcDefaultLevel);
    return 0;
}
