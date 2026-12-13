void CConfigLogger::close()
{
    if (logFile != 0)
        fclose(logFile);
}

char *CConfigLogger::getDir(const char *path, char *buf, int size)
{
    if (path == 0 || buf == 0)
        return 0;
    const char *s = strrchr(path, '/');
    const char *b = strrchr(path, '\\');
    int n = 0;
    int m = 0;
    if (s == 0 && b == 0) {
        debugErr("CConfigLogger::getDir(), could not detect any directory\n");
        return 0;
    }
    if (s != 0) {
        n = s - path;
        if (n + 1 > size) {
            debugErr("CConfigLogger::getDir(), directory size too large for buffer, need %d bytes\n", n + 1);
            return 0;
        }
    }
    if (b != 0) {
        m = b - path;
        if (m + 1 > size) {
            debugErr("CConfigLogger::getDir(), directory size too large for buffer, need %d bytes\n", m + 1);
            return 0;
        }
    }
    if (m > n)
        n = m;
    strncpy(buf, path, n);
    buf[n] = 0;
    return buf;
}

int CConfigLogger::open(const char *name)
{
    char dir[256];
    if (logOpened != 0)
        return 1;
    if (name == 0 || *name == 0)
        return 0;
    char *d = getDir(name, dir, sizeof(dir));
    if (d != 0 && spawnlp(P_WAIT, "mkdir", "mkdir", "-p", d, (char *)0) == 1)
        return 0;
    logFile = fopen(name, "w");
    if (logFile == 0)
        return 0;
    logOpened = 1;
    return 1;
}

int CConfigLogger::vprint(const char *fmt, va_list ap)
{
    char buf[512];
    unsigned n = vsnprintf(buf, 512, fmt, ap);
    if (n > 512)
        n = 512;
    else if (n == 0)
        return -1;
    if (logOpened != 1 && open(logName) != 1)
        return 0;
    fwrite(buf, 1, n, logFile);
    return 0;
}

int CConfigLogger::print(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    return vprint(fmt, ap);
}
