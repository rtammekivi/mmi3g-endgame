/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
int readDatabaseKind(int database, int *kind) __asm__("FUN_08279f2c");
int readDatabaseText(int database, char *text) __asm__("FUN_08279de8");
int parseDatabaseText(const char *text, int *result) __asm__("FUN_08e7e2c4");

unsigned getDatabaseVersion(const int *kind, const int *database) __asm__("FUN_0938bce8");

unsigned getDatabaseVersion(const int *kind, const int *database)
{
    enum { AnyKind = -1, Unknown = 0x7fffffff, OtherKind = 0x1000000, KindMissing = 0x2000000, TextSize = 224 };

    char text[TextSize];
    int foundKind;
    unsigned version = Unknown;
    unsigned flags = 0;
    if (*kind != AnyKind) {
        if (readDatabaseKind(*database, &foundKind))
            flags = KindMissing;
        if (foundKind != *kind)
            flags = OtherKind;
    }
    if (!readDatabaseText(*database, text)) {
        int result = 0;
        version = 2;
        if (parseDatabaseText(text, &result) >= 0) {
            version = 1;
            const char *position = text;
            while (*position > 0)
                position++;
            if (*position < 0)
                version = 0;
        }
    }
    if (version != Unknown)
        version += flags;
    return version;
}
