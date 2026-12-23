/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
int compareFilename(const char *pattern, const char *name) __asm__("FUN_08e992c4");

struct SCdmDatabaseName {
    const char *m_pattern;
    int m_kind;
};

extern const SCdmDatabaseName databaseNames[4] __asm__("d_09879ab4");

int toUpperCase(int character) __asm__("FUN_08e855f8");
int isInNameList(const char *name, const char *const *patterns) __asm__("FUN_08e90364");
int isDatabaseName(const char *name) __asm__("FUN_08e903b8");
int getDatabaseNameKind(const char *name) __asm__("FUN_08e9041c");

static inline const char *skipDot(const char *name)
{
    return name + (*name == '.');
}

int isInNameList(const char *name, const char *const *patterns)
{
    if (!name)
        return 0;
    if (!patterns)
        return 0;
    name = skipDot(name);
    for (;;) {
        const char *pattern = *patterns++;
        if (!pattern)
            return 0;
        if (*pattern == '.')
            pattern++;
        if (compareFilename(pattern, name) == 0)
            return 1;
    }
}

int isDatabaseName(const char *name)
{
    if (!name)
        return 0;
    name = skipDot(name);
    for (unsigned int i = 0; i < 4; i++) {
        const char *pattern = databaseNames[i].m_pattern;
        if (!pattern)
            return 0;
        if (*pattern == '.')
            pattern++;
        if (compareFilename(pattern, name) == 0)
            return 1;
    }
    return 0;
}

int getDatabaseNameKind(const char *name)
{
    if (!name)
        return 0;
    if (*name == '.')
        name++;
    for (unsigned int i = 0; i < 4; i++) {
        const char *pattern = databaseNames[i].m_pattern;
        if (!pattern)
            return 0;
        if (*pattern == '.')
            pattern++;
        if (compareFilename(pattern, name) == 0)
            return databaseNames[i].m_kind;
    }
    return 0;
}
