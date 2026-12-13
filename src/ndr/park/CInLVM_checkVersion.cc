int CInLVM::checkVersion(const char *name, const char *version)
{
    int ok = 1;
    int force = 0;
    lock(id());
    CValue list(rootObject()->member(0x203b3)->value(-1));
    unlock();
    if (list.type() == 9) {
    for (unsigned i = 0; i < (unsigned)list.toInt(); i++) {
        CValue e = list.at(i);
        if (e.type() != 10) {
            debugErr("CInLVM::checkVersion(): required list element is not a buffer!\n");
            continue;
        }
        char *s = (char *)e.payload();
        if (strstr(s, name) == 0)
            continue;
        int len = strlen(s);
        char *eq = strchr(s, '=');
        if (eq == 0) {
            debugErr("CInLVM::checkVersion(): required list element is not a valid entry %s!\n", s);
            continue;
        }
        if (eq[-1] == '[' && s[len] == ']') {
            s[len] = 0;
            force = 1;
        }
        int neg = eq[-1] == '!';
        long a = 0;
        unsigned long b = 0;
        unsigned long c = 0;
        if (sscanf(eq + 1, "%ld.%ld.%ld", &a, &b, &c) != 3)
            continue;
        long x = 0;
        unsigned long y = 0;
        unsigned long z = 0;
        if (sscanf(version, "%ld.%ld.%ld", &x, &y, &z) != 3)
            continue;
        ok = 0;
        if ((x == a && b <= y && c <= z && neg == 0) || force != 0)
            ok = 1;
    }
    } else {
        debugErr("CInLVM::checkVersion(): required list is not an array!\n");
    }
    return ok;
}
